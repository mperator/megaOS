#ifndef _DISPATCHER_H_
#define _DISPATCHER_H_

#include <asf.h>

#include "process.h"
#include "processmanager.h"

typedef Process* (*MegaOSScheduler)(void);

// Was the dispatcher invoked by the timer (hardware) or by yield (software)?
typedef enum { HARDWARE_INTERRUPT = 0, SOFTWARE_INTERRUPT = 1 } dispatcher_state;

typedef struct
{
  MegaOSScheduler schedule;
  dispatcher_state state;
  Process* idle;
}Dispatcher;

Dispatcher dispatcher;

void dispatcher_initialize(MegaOSScheduler scheduler);

void dispatcher_change(MegaOSScheduler scheduler);

void dispatcher_start(void);

void dispatcher_yield(void);

void idle(void);

#endif
