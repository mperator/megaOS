#ifndef _PROCESSMANAGER_H_
#define _PROCESSMANAGER_H_

#include "defines.h"

#include "process.h"
#include "processlist.h"
#include "processwaitlist.h"
#include "pidmanager.h"

typedef struct {
  Process* running;
  ProcessList ready;
  ProcessWaitList waiting;
  PidManager pidManager;
}ProcessManager;

ProcessManager processManager;

void processManager_initialize(void);

void processManager_addProcess(Process* process);

void processManager_removeProcess(void);

// Must be called with interrupts disabled (surrounded by cli/sei).
void processManager_wait(uint32_t time);


#endif
