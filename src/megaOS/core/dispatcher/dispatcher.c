#include "dispatcher.h"
#include "stackmanager.h"
#include "malloc.h"

void dispatcher_initialize(MegaOSScheduler scheduler)
{
  Process* idleProcess;

  dispatcher.schedule = scheduler;

  malloc_process(&idleProcess, 1);

  idleProcess->handler = idle;
  idleProcess->state = RUNNING;
  idleProcess->priority = BASE;

  //#Store kernel stack pointer
  kernelData.kernelStackPointer = (uint32_t)SP;

  //#Set stackPointer to process stack
  SPL = idleProcess->stackPointer;
  SPH = idleProcess->stackPointer >> 8;

  //#Init process stack
  taskStack_initialize(idleProcess->handler, processManager_removeProcess);

  //#Save process stack pointer
  idleProcess->stackPointer = (uint32_t)SP;

  //#Restore kernel stack
  SPL = kernelData.kernelStackPointer;
  SPH = kernelData.kernelStackPointer >> 8;

  dispatcher.idle = idleProcess;
  processManager.running = idleProcess;
}

void dispatcher_change(MegaOSScheduler scheduler)
{
  cli();
  dispatcher.schedule = scheduler;
  sei();
}

void dispatcher_start(void)
{
  cli();

  // Timer overflow every millisecond (32 MHz / 256 / 125)
  TCC0.CTRLA = TC_CLKSEL_DIV256_gc;
  TCC0.CTRLB = 0;
  TCC0.PER = 125;
  TCC0.CNT = 0;
  TCC0.INTCTRLA = TC_OVFINTLVL_HI_gc;

  PMIC.CTRL |= PMIC_HILVLEN_bm | PMIC_MEDLVLEN_bm | PMIC_LOLVLEN_bm;

  sei();
}

void idle(void)
{
  dispatcher_start();

  while(1)
  {
    asm("INC R16");
  }
}

void TCC0_OVF_vect() __attribute__ ( ( signal, naked ) );
ISR(TCC0_OVF_vect)
{
  Process* next;

  cli(); //Disable interrupts

  asm("PUSH R0");
  asm("PUSH R1");
  asm("PUSH R2");
  asm("PUSH R3");
  asm("PUSH R4");
  asm("PUSH R5");
  asm("PUSH R6");
  asm("PUSH R7");
  asm("PUSH R8");
  asm("PUSH R9");
  asm("PUSH R10");
  asm("PUSH R11");
  asm("PUSH R12");
  asm("PUSH R13");
  asm("PUSH R14");
  asm("PUSH R15");
  asm("PUSH R16");
  asm("PUSH R17");
  asm("PUSH R18");
  asm("PUSH R19");
  asm("PUSH R20");
  asm("PUSH R21");
  asm("PUSH R22");
  asm("PUSH R23");
  asm("PUSH R24");
  asm("PUSH R25");
  asm("PUSH R26");
  asm("PUSH R27");
  asm("PUSH R28");
  asm("PUSH R29");
  asm("PUSH R30");
  asm("PUSH R31");

  // Save SREG to stack
  asm("IN R0, __SREG__");
  asm("PUSH R0");

  asm("CLR R1"); // GCC expects R1 to be zero

  // save the process stack pointer
  processManager.running->stackPointer = (uint32_t)SP;

  // switch to kernel stack
  SPL = kernelData.kernelStackPointer;
  SPH = kernelData.kernelStackPointer >> 8;

  // Hardware interrupt: decrement the wait list
  if(dispatcher.state == HARDWARE_INTERRUPT)
  {
    processWaitList_decrement(&processManager.waiting, &processManager.ready);
  }

  if(processManager.running->state == RUNNING)
  {
    if(processManager.running == dispatcher.idle)
    {
      processManager.running = nullptr;
    }
    else
    {
      processList_add(&processManager.ready, processManager.running);
      processManager.running = nullptr;
    }
  }
  else
  {
    if(processManager.running->state == REMOVE)
    {
      stackManager_free(processManager.running->stackAddr_h, processManager.running->nbrOfBlocks);
      pidManager_delete(&processManager.pidManager, processManager.running);
    }

    processManager.running = nullptr;
  }

  do
  {
    next = dispatcher.schedule();

    if(next->state == REMOVE)
    {
      stackManager_free(next->stackAddr_h, next->nbrOfBlocks);
      pidManager_delete(&processManager.pidManager, next);
      next = nullptr;
    }
  }
  while(next == nullptr && processManager.ready.count > 0);

  processManager.running = next;

  if(processManager.running == nullptr)
  {
    processManager.running = dispatcher.idle;
  }

  processManager.running->state = RUNNING;
  dispatcher.state = HARDWARE_INTERRUPT;

  SPL = processManager.running->stackPointer;
  SPH = processManager.running->stackPointer >> 8;

  // Load SREG from stack
  asm("POP R0");
  asm("OUT __SREG__, R0");

  asm("POP R31");
  asm("POP R30");
  asm("POP R29");
  asm("POP R28");
  asm("POP R27");
  asm("POP R26");
  asm("POP R25");
  asm("POP R24");
  asm("POP R23");
  asm("POP R22");
  asm("POP R21");
  asm("POP R20");
  asm("POP R19");
  asm("POP R18");
  asm("POP R17");
  asm("POP R16");
  asm("POP R15");
  asm("POP R14");
  asm("POP R13");
  asm("POP R12");
  asm("POP R11");
  asm("POP R10");
  asm("POP R9");
  asm("POP R8");
  asm("POP R7");
  asm("POP R6");
  asm("POP R5");
  asm("POP R4");
  asm("POP R3");
  asm("POP R2");
  asm("POP R1");
  asm("POP R0");

  sei();
  reti();
}

void dispatcher_yield(void)
{
  cli();

  dispatcher.state = SOFTWARE_INTERRUPT;
  TCC0_OVF_vect();

  sei();
}
