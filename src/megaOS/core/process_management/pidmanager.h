#ifndef _PIDMANAGER_H_
#define _PIDMANAGER_H_

#include "defines.h"
#include "process.h"

typedef struct
{
  Process* processes[MEGAOS_PROCESS_COUNT];
  uint8_t count;
}PidManager;

void pidManager_initialize(PidManager* pidManager);

uint8_t pidManager_createPID(PidManager* pidManager, Process* process);

Process* pidManager_getProcess(PidManager* pidManager, uint8_t pid);

void pidManager_delete(PidManager* pidManager, Process* process);

#endif
