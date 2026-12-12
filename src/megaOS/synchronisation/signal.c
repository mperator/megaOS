#include "signal.h"

#include "processmanager.h"
#include "dispatcher.h"

void signal_initialize(Signal* signal)
{
  processList_initialize(&signal->blockedProcesses);
}

void signal_wait(Signal* signal)
{
  processList_add(&signal->blockedProcesses, processManager.running);
  processManager.running->state = BLOCKED;
  dispatcher_yield();
}

void signal_single(Signal* signal)
{
  Process* tmp;

  if(signal->blockedProcesses.count > 0)
  {
    tmp = processList_removeAt(&signal->blockedProcesses, 0);
    tmp->state = READY;
    processList_add(&processManager.ready, tmp);
  }
}

void signal_broadcast(Signal* signal)
{
  Process* tmp;

  if(signal->blockedProcesses.count > 0)
  {
    do
    {
      tmp = processList_removeAt(&signal->blockedProcesses, 0);
      tmp->state = READY;
      processList_add(&processManager.ready, tmp);
    }
    while(signal->blockedProcesses.count > 0);
  }
}
