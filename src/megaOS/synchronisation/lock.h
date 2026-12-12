#ifndef _LOCK_H_
#define _LOCK_H_

#include <asf.h>
#include "processlist.h"

typedef struct
{
  Process* owner;
  ProcessList blockedProcesses;
}Lock;

void lock_initialize(Lock* lock);
void lock_acquire(Lock* lock);
void lock_release(Lock* lock);

#define LOCK(x) cli();            \
                asm("NOP");       \
                lock_acquire(x);  \
                asm("NOP");       \
                sei();

#define UNLOCK(x) cli();            \
                  asm("NOP");       \
                  lock_release(x);  \
                  asm("NOP");       \
                  sei();

#endif
