#ifndef _PROCESSLIST_H_
#define _PROCESSLIST_H_

#include "defines.h"
#include "process.h"

typedef struct {
  Process* data[MEGAOS_PROCESS_COUNT];
  uint32_t count;
}ProcessList;

void processList_initialize(ProcessList* list);

Process* processList_get(ProcessList* list, uint32_t index);

void processList_add(ProcessList* list, Process* process);

void processList_insert(ProcessList* list, uint32_t index, Process* process);

uint32_t processList_indexOf(ProcessList* list, Process* process);

void processList_remove(ProcessList* list, Process* process);

Process* processList_removeAt(ProcessList* list, uint32_t index);

void processList_sort(ProcessList* list);

void __processList_simpleSort(ProcessList* list, uint32_t prio_lowest, uint32_t prio_highest);

void __processList_qsort(ProcessList* list, uint32_t low, uint32_t high);

#endif
