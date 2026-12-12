/*
 * Memory management: "Malloc" (see README, "System architecture").
 */

#ifndef _MALLOC_H_
#define _MALLOC_H_

#include "defines.h"
#include "process.h"

/*  Allocates memory for a process and places the process structure
 *  at the lowest address of the allocated area.
 */
uint8_t malloc_process(_out_ Process** process, uint8_t stackBlocks);

#endif
