#ifndef _PROCESSWAITLIST_H_
#define _PROCESSWAITLIST_H_

#include "defines.h"

#include "process.h"
#include "processlist.h"

typedef struct {
  Process* data[MEGAOS_PROCESS_COUNT];
  uint32_t time[MEGAOS_PROCESS_COUNT];
}ProcessWaitList;

void processWaitList_initialize(ProcessWaitList* list);

void processWaitList_push(ProcessWaitList* list, Process* process, uint32_t time);

void processWaitList_decrement(ProcessWaitList* waiting, ProcessList* ready);

#endif
