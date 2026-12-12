#ifndef _SCHEDULER_H_
#define _SCHEDULER_H_

#include "process.h"
#include "dispatcher.h"

Process* rr_scheduler(void);

Process* rr_prio_scheduler(void);

#endif
