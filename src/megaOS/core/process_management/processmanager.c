#include "processmanager.h"

#include "dispatcher.h"
#include "stackmanager.h"

void processManager_initialize(void)
{
  pidManager_initialize(&processManager.pidManager);
  processList_initialize(&processManager.ready);
  processWaitList_initialize(&processManager.waiting);
}

void processManager_addProcess(Process* process)
{
  if(pidManager_createPID(&processManager.pidManager, process) != MEGAOS_PROCESS_COUNT)
  {
    processList_add(&processManager.ready, process);
  }
}

// Also pushed onto each process stack as its exit handler.
void processManager_removeProcess(void)
{
  cli();

  processManager.running->state = REMOVE;
  dispatcher_yield();

  sei();
}

// Must be called with interrupts disabled (surrounded by cli/sei).
void processManager_wait(uint32_t time)
{
  processList_remove(&processManager.ready, processManager.running);
  processWaitList_push(&processManager.waiting, processManager.running, time);

  processManager.running->state = WAITING;

  dispatcher_yield();
}
