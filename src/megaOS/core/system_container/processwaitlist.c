#include "processwaitlist.h"

void processWaitList_initialize(ProcessWaitList* list)
{
  uint8_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    list->data[i] = nullptr;
    list->time[i] = 0;
  }
}

void processWaitList_push(ProcessWaitList* list, Process* process, uint32_t time)
{
  uint8_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(list->data[i] == nullptr)
    {
      list->data[i] = process;
      list->time[i] = time;

      break;
    }
  }
}

void processWaitList_decrement(ProcessWaitList* waiting, ProcessList* ready)
{
  uint8_t i;
  for(i = 0; i < MEGAOS_PROCESS_COUNT; i++)
  {
    if(waiting->data[i] != nullptr)
    {
      waiting->time[i]--;

      if(waiting->time[i] == 0)
      {
        if(waiting->data[i]->state != REMOVE)
        {
          waiting->data[i]->state = READY;
        }

        processList_add(ready, waiting->data[i]);
        waiting->data[i] = nullptr;
      }
    }
  }
}
