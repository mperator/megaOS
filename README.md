# megaOS

A small preemptive multitasking operating system for the **Atmel ATxmega128A1**
(8-bit AVR XMEGA), written in C and AVR assembly. Development and testing used the
Atmel **XMEGA-A1 Xplain** evaluation board.

megaOS was written in 2013 as a student project for the course *Angewandte
Systemprogrammierung* (Applied Systems Programming) at HTWG Konstanz.

## Features

- Preemptive multitasking, driven by a 1 ms timer interrupt
- Up to 32 processes, created and removed at runtime
- Dynamic process management: allocation, PID management, release
- Dynamic stack management: block-based memory organization (first fit)
- Two schedulers: round robin, and round robin with priorities
- Synchronization: critical sections, signal/wait, locks
- Separation of user space and kernel space with a syscall API
- Idle process that is known only to the dispatcher and cannot be killed

## System architecture

![megaOS system architecture](docs/images/architecture.png)

User processes run in **user space**. They are created and controlled through syscalls.

The **kernel** is organized in layers. Each layer only accesses the layers below it:

| Layer | Contents |
|---|---|
| Kernel processes | The init process. It starts the kernel, creates the first user process and then hands control to user space. |
| Services | The layer below the syscalls (`processService`). Kernel processes can use it as well, for example to create processes. |
| Process management | Process manager, PID manager, dispatcher and scheduler. |
| Memory management | Stack/block manager, `malloc_process` and the runtime kernel data. |
| Base | Assembly code, definitions, drivers, data structures (containers) and synchronization primitives. |

### Source layout

```
src/
├─ main.c                        entry point (board init, start megaOS with userspace)
├─ asf.h, ASF/, config/          Atmel Software Framework (board support, GPIO, LEDs)
├─ megaOS/
│  ├─ core/
│  │  ├─ assembly/               taskStack_initialize.s - initial process stack
│  │  ├─ definitions/            defines.h - process count, block sizes, reserved areas
│  │  ├─ dispatcher/             dispatcher (timer ISR, context switch), schedulers
│  │  ├─ driver/                 XMEGA Timer/Counter driver (Atmel AVR1306, unused)
│  │  ├─ memory_management/      block-based stack manager, malloc_process
│  │  ├─ process_management/      process manager, PID manager
│  │  ├─ runtime_environment/    kernel data (kernel stack pointer, state, error)
│  │  ├─ services/               process service (create a process)
│  │  ├─ structures/             Process structure
│  │  ├─ system_container/       ProcessList, ProcessWaitList
│  │  └─ megaOS.c/.h             init_megaOS, run_megaOS
│  ├─ error_handling/            error codes
│  ├─ synchronisation/           critical section, lock, signal
│  └─ syscalls.c/.h              user space API
└─ userspace/                    demo application (LED blinking on the Xplain board)
```

## Boot sequence

1. `main()` initializes the board and calls `init_megaOS()`. This function:
   - switches the CPU clock from 2 MHz to 32 MHz
   - initializes the stack manager and reserves the kernel stack and the global heap
   - initializes the process manager
   - initializes the dispatcher with the priority round robin scheduler; this also creates the idle process
2. `run_megaOS(startup)` creates the first user process with the entry point `startup`
   and switches to the idle process.
3. The idle process starts the 1 ms timer (`dispatcher_start()`) and then loops forever.
   From now on the dispatcher switches between processes.

## Syscall API

All syscalls return an error code. `GLOB_NO_ERROR` (0) means success. User code must not
access kernel memory, so output values are written to addresses in user space (on the
process stack).

```c
typedef void (*megaOSProcess_handler)(void);

uint8_t megaOS_createProcess(uint8_t* out_pid, megaOSProcess_handler handler,
                             uint8_t stackBlocks, process_priority priority);
uint8_t megaOS_killProcess(uint8_t pid);
uint8_t megaOS_yield(void);           // release the CPU and invoke the dispatcher
uint8_t megaOS_wait(uint32_t time);   // sleep for `time` milliseconds
```

Priorities are `BASE`, `MEDIUM` and `GRAND`. `stackBlocks` is the stack size in blocks of
128 bytes. The kernel adds one more block for the process structure and the context.

Example (from `src/userspace/userspace.c`):

```c
Lock testlock;
uint8_t pid1, pid2;

void process2(void)
{
    while (1)
    {
        megaOS_wait(500);

        LOCK(&testlock);
        LED_Toggle(LED1);
        UNLOCK(&testlock);
    }
}

void startup(void)   // user space entry point
{
    lock_initialize(&testlock);
    megaOS_createProcess(&pid2, process2, 3, BASE);
}
```

## Process management

The **process manager** knows the running process, all ready processes and all waiting
processes:

```c
typedef struct {
    Process* running;
    ProcessList ready;
    ProcessWaitList waiting;
    PidManager pidManager;
} ProcessManager;
```

| Function | Description |
|---|---|
| `processManager_addProcess(p)` | Registers the process with the PID manager to get a PID, then adds it to the ready list. |
| `processManager_removeProcess()` | Sets the state of the running process to `REMOVE` and invokes the dispatcher. This function is also the exit handler of every process. |
| `processManager_wait(time)` | Moves the running process to the wait list, sets its state to `WAITING` and invokes the dispatcher. |

The **PID manager** keeps a table of all processes in the system and their count.
PID 0 is never assigned. `pidManager_createPID`, `pidManager_getProcess` and
`pidManager_delete` assign, look up and release PIDs. A PID is only released after
the process memory has been freed.

### Process structure

Each process is described by a `Process` structure. The structure is stored at the
**lowest address** of the memory area that belongs to the process:

```c
typedef struct
{
    uint8_t pid;                // Process ID
    process_state state;        // Process state
    process_priority priority;  // Priority
    uint32_t stackAddr_h;       // Highest address of the process stack
    uint8_t nbrOfBlocks;        // Number of allocated blocks (stack size)
    uint32_t stackPointer;      // Stack pointer
    Process_handler handler;    // Function pointer to the process entry point
} Process;
```

![Process memory layout](docs/images/process-stack.png)

When a process is created, the kernel computes the number of blocks it needs, looks
for enough consecutive free blocks and places the process structure at the lowest
address. The assembly routine `taskStack_initialize` then pushes three things onto the
new stack: the address of the exit handler, the address of the entry function and an
empty register context.

To start the process, the dispatcher only has to restore the registers and return. The
CPU then jumps into the entry function. When the entry function returns, the CPU jumps
into the exit handler, which removes the process from the system.

A process that overflows its stack first overwrites its own heap area, so it destroys
only its own data.

Process states: `RUNNING`, `READY`, `WAITING`, `BLOCKED`, `REMOVE`.

## Dispatcher and scheduler

The **dispatcher** is the interrupt service routine of the Timer/Counter C0 overflow. The
interrupt fires every millisecond (32 MHz / 256 / 125). `dispatcher_yield()` invokes the
same routine from software.

1. Save the context of the running process (32 registers + SREG = 33 bytes, plus the
   return address) and its stack pointer, then switch to the kernel stack.
2. On a hardware interrupt, decrement the wait times in the wait list. Processes whose
   time has expired are moved to the ready list.
3. Handle the state of the interrupted process:
   - `RUNNING`: the process was preempted and goes back into the ready list.
   - `WAITING` or `BLOCKED`: the process gave up the CPU on its own and is not added to the ready list.
   - `REMOVE`: the process has finished. Its memory blocks are freed and its PID is released.
4. Call the scheduler until it returns a process that is not marked `REMOVE`, or until the
   ready list is empty. A process can be marked `REMOVE` while it is in the ready list,
   for example when it was killed.
5. If no process was selected, run the idle process. The idle process is a "ghost"
   process: only the dispatcher knows it, so it never slows down the scheduler and
   cannot be killed.
6. Set the new process to `RUNNING`, load its stack pointer, restore its context and
   return from the interrupt.

`dispatcher_change(scheduler)` replaces the scheduler at runtime.

**Schedulers**

- `rr_scheduler()`: round robin. Returns the first process in the ready list.
- `rr_prio_scheduler()`: round robin with priorities (the default). Sorts the ready list by
  descending priority and returns the first process.

## Containers

**ProcessList** is a fixed-size array of process pointers (`MEGAOS_PROCESS_COUNT` = 32)
plus a counter. It provides `initialize`, `get`, `add`, `insert`, `indexOf`, `remove`,
`removeAt` and `sort`. When an entry is removed, the entries after it move up by one.

`processList_sort` uses `__processList_simpleSort`, a stable sort that uses only list
operations. For each priority from lowest to highest, it scans the list from back to
front and moves matching processes to the front. Each pass shortens the range that
still has to be scanned. A quicksort implementation (`__processList_qsort`) also exists,
but the simple sort is used because RAM is scarce.

**ProcessWaitList** holds the waiting processes and their remaining wait time in
milliseconds. `processWaitList_decrement` is called on every timer tick. It walks the
whole list, decrements every wait time and moves processes whose time has reached 0
into the ready list. Walking the whole list was preferred over keeping it sorted.

## Synchronization

- **Critical section**: `criticalSection_enter()` disables interrupts and returns the
  previous status. `criticalSection_leave(status)` re-enables interrupts only if they
  were enabled before, so critical sections can be nested.
- **Signal/wait**: `signal_wait` blocks the calling process until another process calls
  `signal_single` (wakes the first blocked process) or `signal_broadcast` (wakes all
  blocked processes).
- **Lock**: a lock consists of an owner and a list of blocked processes.
  - `lock_acquire` blocks the caller while the lock is held. The check runs in a loop, so
    a process that was woken up has to check the lock again before it enters.
  - `lock_release` releases the lock and moves all blocked processes into the ready list.
  - The macros `LOCK(x)` and `UNLOCK(x)` wrap both calls with `cli`/`sei`.

## Memory management

The 8 KByte of SRAM is divided into 64 blocks of 128 bytes. A table records whether
each block is free or used. A process is allocated with a first-fit search for enough
consecutive free blocks; when it is freed, its blocks are marked free again.

Two areas are reserved at startup:

| Area | Blocks | Size | Location |
|---|---|---|---|
| Kernel stack | 0-1 | 256 bytes | highest addresses (RAMEND) |
| Global heap | 56-63 | 1 KByte | from 0x2000 upwards (global variables) |

This leaves 54 blocks for user processes. Any leftover space in a process's allocation
can be used as additional stack.

## Building

The project was created with **Atmel Studio 6.1** and the **AVR 8-bit GNU Toolchain
3.4.2.1002 (avr-gcc 4.7.2)**.

- **Atmel Studio / Microchip Studio:** open `megaOS.atsln` and build.
- **Command line:** compile all `.c`/`.s` files listed in `megaOS.cproj` with:

  ```
  -mmcu=atxmega128a1 -DBOARD=XPLAIN -DIOPORT_XMEGA_COMPAT -std=gnu99 -Os
  -fdata-sections -ffunction-sections -fno-strict-aliasing -mrelax
  ```

  Pass all include directories listed in `megaOS.cproj`. Link with:

  ```
  -mmcu=atxmega128a1 -Wl,--gc-sections -Wl,--relax -Wl,--section-start=.BOOT=0x20000
  ```

The firmware uses 4,976 bytes of flash and 544 bytes of RAM (`.bss`).

## Authors

- mperator
- whiteshark

Course *Angewandte Systemprogrammierung*, HTWG Konstanz, 2013.

## License

The megaOS source code is released under the [MIT License](LICENSE).

The files in `src/ASF/`, `src/asf.h` and `src/megaOS/core/driver/` are part of the Atmel
Software Framework and Atmel application note AVR1306. They are © Atmel Corporation and
are distributed under the license terms in their file headers. Among other conditions,
the ASF license allows use only with Atmel microcontroller products.
