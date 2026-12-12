/*
 * Service layer (see README, "System architecture").
 */

#ifndef _PROCESSSERVICE_H_
#define _PROCESSSERVICE_H_

#include "defines.h"
#include "process.h"
#include "processmanager.h"

/*  Creates a process: allocates memory, initializes the process stack and
 *  registers the process with the process manager.
 */
uint8_t processService_createProcess(_out_ Process** process, Process_handler handler, uint8_t stackBlocks, process_priority priority);

#endif
