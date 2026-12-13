/*
 * Demo applications for the XPLAIN board. Select one with MEGAOS_DEMO in userspace.h
 * or at runtime with the buttons SW4-SW6.
 */

#ifndef _DEMOS_H_
#define _DEMOS_H_

#include "syscalls.h"

// Scheduler: three busy tasks show their share of CPU time on the LEDs.
void demo_scheduler_startup(void);

// Fireworks: processes are created at runtime and terminate by returning.
void demo_fireworks_startup(void);

#endif
