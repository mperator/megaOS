#include "pidmanager.h"

void pidManager_initialize(PidManager* pidManager)
{
  uint8_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    pidManager->processes[i] = nullptr;
  }

  pidManager->count = 0;
}

// PID 0 is never assigned.
uint8_t pidManager_createPID(PidManager* pidManager, Process* process)
{
  uint8_t i;

  if(process == nullptr)
    return GLOB_ERROR_NULLPOINTER;

  for(i = 1; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(pidManager->processes[i] == nullptr)
    {
      process->pid = i;
      pidManager->processes[i] = process;
      pidManager->count++;

      return i;
    }
  }

  // Note: no return statement if no PID is free (return value undefined).
}

Process* pidManager_getProcess(PidManager* pidManager, uint8_t pid)
{
  if(pid < MEGAOS_PROCESS_COUNT)
    return pidManager->processes[pid];

  return nullptr;
}

void pidManager_delete(PidManager* pidManager, Process* process)
{
  if(process == nullptr)
    return;

  pidManager->processes[process->pid] = nullptr;
  process->pid = 0;
  pidManager->count--;
}
