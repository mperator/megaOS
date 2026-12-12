#include "scheduler.h"

Process* rr_scheduler(void)
{
  // Return the first list entry, even if it is null.
  return processList_removeAt(&processManager.ready, 0);
}

Process* rr_prio_scheduler(void)
{
  if(processManager.ready.count > 2)
  {
    processList_sort(&processManager.ready);
  }

  return processList_removeAt(&processManager.ready, 0);
}
