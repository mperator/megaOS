/*
 * Syscall API. Returns error codes (GLOB_NO_ERROR on success).
 */


#ifndef _SYSCALLS_H_
#define _SYSCALLS_H_

#include <asf.h>

#include "defines.h"
#include "process.h"
#include "lock.h"
#include "signal.h"

typedef void (*megaOSProcess_handler) (void);

uint8_t megaOS_createProcess(_out_ uint8_t* out_pid, megaOSProcess_handler handler, uint8_t stackBlocks, process_priority priority);

uint8_t megaOS_killProcess(uint8_t pid);

uint8_t megaOS_yield(void); // Releases the CPU and triggers the dispatcher.

uint8_t megaOS_wait(uint32_t time); // Puts the calling process to sleep for the given time (ms).

#endif
