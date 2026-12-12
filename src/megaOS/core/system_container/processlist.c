#include "processlist.h"

void processList_initialize(ProcessList* list)
{
  uint32_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    list->data[i] = nullptr;
  }

  list->count = 0;
}

Process* processList_get(ProcessList* list, uint32_t index)
{
  if(list->count == 0)
  return nullptr;

  if(index >= 0 && index < MEGAOS_PROCESS_COUNT-1)
  {
    return list->data[index];
  }

  return nullptr;
}

void processList_add(ProcessList* list, Process* process)
{
  uint32_t i;
  if(list->count == MEGAOS_PROCESS_COUNT)
  return;

  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(list->data[i] == nullptr)
    {
      list->data[i] = process;
      list->count++;
      break;
    }
  }
}

void processList_insert(ProcessList* list, uint32_t index, Process* process)
{
  uint32_t i;

  if(process == nullptr)
  return;

  if(list->count == MEGAOS_PROCESS_COUNT)
  return;

  if(index > list->count)
  index = list->count;

  for(i = MEGAOS_PROCESS_COUNT - 2; i >= 0; i--)
  {
    list->data[i+1] = list->data[i];

    if(index == i)
    {
      list->data[i] = process;
      list->count++;
      break;
    }
  }
}

uint32_t processList_indexOf(ProcessList* list, Process* process)
{
  uint32_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(list->data[i] == process)
    {
      return i;
    }
  }

  // Returns the array size if the process is not found.
  return i;
}

void processList_remove(ProcessList* list, Process* process)
{
  uint32_t i;
  uint32_t j;

  if(process == nullptr)
  return;

  if(list->count == 0)
  return;

  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(list->data[i] == process)
    {
      list->data[i] = nullptr;
      list->count--;

      for(j = i; j < MEGAOS_PROCESS_COUNT-1; j++)
      {
        list->data[j] = list->data[j+1];
      }

      break;
    }
  }
}

Process* processList_removeAt(ProcessList* list, uint32_t index)
{
  uint32_t j;
  Process* tmp = nullptr;

  if(list->count == 0)
  return nullptr;

  if(index >= 0 && index < MEGAOS_PROCESS_COUNT-1)
  {
    if(list->data[index] != nullptr)
    {
      tmp = list->data[index];
      list->data[index] = nullptr;
      list->count--;

      for(j = index; j < MEGAOS_PROCESS_COUNT-1; j++)
      {
        list->data[j] = list->data[j+1];
      }
    }
  }

  return tmp;
}

/*  Sorts by descending priority; processes with equal priority keep their order.
 *  For each priority from lowest to highest, the list is scanned from back to front;
 *  matching processes are moved to the front and the search range shrinks.
 */
void __processList_simpleSort(ProcessList* list, uint32_t prio_lowest, uint32_t prio_highest)
{
  uint32_t prio;
  uint32_t i;
  uint16_t sorted;

  for(prio = prio_lowest; prio <= prio_highest; prio++)
  {
    sorted = 0;

    for(i = list->count - 1; sorted < i; i--)
    {
      if(list->data[i]->priority == prio)
      {
        processList_insert(list, 0, processList_removeAt(list, i));
        i++;
        sorted++;
      }
    }
  }
}

void __processList_qsort(ProcessList* list, uint32_t low, uint32_t high)
{
  uint32_t l=low, h=high;
  process_priority priority = list->data[(l+h)/2]->priority;

  while(l <= h)
  {
    while (list->data[l]->priority < priority) l++;
    while (list->data[h]->priority > priority) h--;
    if(l <= h)
    {
      Process* tmp;
      tmp = list->data[l];
      list->data[l] = list->data[h];
      list->data[h] = tmp;
      l++; h--;
    }
  }

  if(low < h) __processList_qsort(list, low, h);
  if(l < high) __processList_qsort(list, l, high);
}

void processList_sort(ProcessList* list)
{
  __processList_simpleSort(list, BASE, GRAND);
}
