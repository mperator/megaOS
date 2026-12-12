/*
 * Error codes / error handling (see README, "System architecture").
 * Syscalls return GLOB_NO_ERROR if the operation succeeded.
 */

#ifndef _ERRORCODES_H_
#define _ERRORCODES_H_

#define GLOB_NO_ERROR       0x00
#define GLOB_ERROR_INIT       0x01
#define GLOB_ERROR_OUT_OF_MEMORY  0x02
#define GLOB_ERROR_BLOCK_LOCKED   0x03
#define GLOB_ERROR_CREATE_PROCESS 0x03
#define GLOB_ERROR_NULLPOINTER    0x23

#endif
