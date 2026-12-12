#include "lock.h"

#include "processmanager.h"
#include "dispatcher.h"

void lock_initialize(Lock* lock)
{
  processList_initialize(&lock->blockedProcesses);
  lock->owner = nullptr;
}

void lock_acquire(Lock* lock)
{
  if(lock != nullptr)
  {
    while(lock->owner != nullptr)
    {
      // Add the currently running process to the blocked list
      processList_add(&lock->blockedProcesses, processManager.running);
      processManager.running->state = BLOCKED;

      // Yield to switch to another process
      dispatcher_yield();

      cli();
    }

    lock->owner = processManager.running;
  }

  sei();
}

void lock_release(Lock* lock)
{
  Process* tmp;

  cli();

  if(lock != nullptr)
  {
    if(lock->owner == processManager.running && lock->blockedProcesses.count > 0)
    {
      do
      {
        tmp = processList_removeAt(&lock->blockedProcesses, 0);

        // Note: compares the handler field instead of state with REMOVE.
        if((uint16_t)tmp->handler != REMOVE)
        {
          tmp->state = READY;
        }

        processList_add(&processManager.ready, tmp);
      }
      while(lock->blockedProcesses.count > 0);
    }

    lock->owner = nullptr;
  }

  sei();
}
