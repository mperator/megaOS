/*
 * Service layer (see README): sits below the syscalls and can also be used by
 * kernel processes, e.g. to create new processes.
 */

#include "processservice.h"

#include "stackmanager.h"
#include "malloc.h"

uint8_t processService_createProcess(_out_ Process** process, Process_handler handler, uint8_t stackBlocks, process_priority priority)
{
  uint8_t error;
  Process* p;

  error = malloc_process(process, stackBlocks);

  if(error == GLOB_NO_ERROR)
  {
    p = *process;

    p->handler = handler;
    p->state = READY;
    p->priority = priority;

    //#Store kernel stack pointer
    kernelData.kernelStackPointer = (uint32_t)SP;

    //#Set stackPointer to process stack
    SPL = p->stackPointer;
    SPH = p->stackPointer >> 8;

    //#Init process stack
    taskStack_initialize(p->handler, processManager_removeProcess);

    //#Save process stack pointer
    p->stackPointer = (uint32_t)SP;

    //#Restore kernel stack
    SPL = kernelData.kernelStackPointer;
    SPH = kernelData.kernelStackPointer >> 8;

    processManager_addProcess(p);
  }

  return error;
}
