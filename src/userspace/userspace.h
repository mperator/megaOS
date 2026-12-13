/*
 * User processes of the test application on the XPLAIN board.
 */

#ifndef _USERSPACE_H_
#define _USERSPACE_H_

#include "syscalls.h"
#include "demos.h"

/* Application that startup() launches after power-on. At runtime the buttons
 * SW4-SW6 select demo 0-2 (software reset, see userspace.c).
 *   0 = original test application (LED toggling with a shared lock)
 *   1 = scheduler   (round robin, priorities) - see demo_scheduler.c
 *   2 = fireworks   (dynamic processes)       - see demo_fireworks.c
 */
#ifndef MEGAOS_DEMO
#define MEGAOS_DEMO 0
#endif

Lock testlock;
Signal testsignal;

uint8_t pid1;
uint8_t pid2;

void process1(void);
void process2(void);

// User space entry point
void startup(void);

#endif
