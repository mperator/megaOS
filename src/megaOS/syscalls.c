#include "syscalls.h"

#include "megaOS.h"
#include "processmanager.h"
#include "processservice.h"
#include "dispatcher.h"
#include "stackmanager.h"

uint8_t megaOS_createProcess(_out_ uint8_t* out_pid, megaOSProcess_handler handler, uint8_t stackBlocks, process_priority priority)
{
  uint8_t error;
  Process* process;

  cli();

  // Save the user context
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

  asm("IN R0, __SREG__");
  asm("PUSH R0");

  asm("CLR R1");

  // Switch into the kernel
  processManager.running->stackPointer = (uint32_t)SP;

  SPL = kernelData.kernelStackPointer;
  SPH = kernelData.kernelStackPointer >> 8;

  process = nullptr;
  error = processService_createProcess(&process, handler, stackBlocks, priority);

  // Write the PID back to user space
  *out_pid = (process != nullptr) ? process->pid : 0;

  if(error == GLOB_NO_ERROR)
    kernelData.error = GLOB_NO_ERROR;
  else
    kernelData.error = GLOB_ERROR_CREATE_PROCESS;

  // Return to user space
  SPL = processManager.running->stackPointer;
  SPH = processManager.running->stackPointer >> 8;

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

  error = kernelData.error;

  sei();

  return error;
}

uint8_t megaOS_killProcess(uint8_t pid)
{
  Process* process;

  cli();
  process = pidManager_getProcess(&processManager.pidManager, pid);

  if(process == nullptr)
  {
    sei();
    return GLOB_ERROR_NULLPOINTER;
  }

  process->state = REMOVE;
  sei();

  return GLOB_NO_ERROR;
}

uint8_t megaOS_yield(void)
{
  dispatcher_yield();
  return GLOB_NO_ERROR;
}

uint8_t megaOS_wait(uint32_t time)
{
  cli();
  processManager_wait(time);
  sei();

  return GLOB_NO_ERROR;
}
