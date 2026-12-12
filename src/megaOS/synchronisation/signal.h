#ifndef _SIGNAL_H_
#define _SIGNAL_H_

#include <asf.h>
#include "processlist.h"

typedef struct
{
  ProcessList blockedProcesses;
}Signal;

void signal_initialize(Signal* signal);
void signal_wait(Signal* signal);
void signal_single(Signal* signal);
void signal_broadcast(Signal* signal);

#endif
