/*
 * User processes of the test application on the XPLAIN board.
 */

#ifndef _USERSPACE_H_
#define _USERSPACE_H_

#include "syscalls.h"

Lock testlock;
Signal testsignal;

uint8_t pid1;
uint8_t pid2;

void process1(void);
void process2(void);

// User space entry point
void startup(void);

#endif
