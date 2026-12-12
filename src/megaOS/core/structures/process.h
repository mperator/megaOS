#ifndef _PROCESS_H_
#define _PROCESS_H_

#include <asf.h>
#include "defines.h"

typedef enum { RUNNING = 0, READY = 1, WAITING = 2, BLOCKED = 3, REMOVE = 4 } process_state;
typedef enum { BASE = 0, MEDIUM = 1, GRAND = 2 } process_priority;

typedef void (*Process_handler) (void);

typedef struct
{
  uint8_t pid;                // Process ID
  process_state state;        // Process state
  process_priority priority;  // Priority
  uint32_t stackAddr_h;       // Highest address of the process stack
  uint8_t nbrOfBlocks;        // Number of allocated blocks (stack size)
  uint32_t stackPointer;      // Stack pointer
  Process_handler handler;    // Function pointer to the process entry point
}Process;

/*  Initializes the process stack (assembly).
 *  Pushes the exit handler, the entry function and the register context.
 */
extern void taskStack_initialize(Process_handler handler, Process_handler exit_handler);

#endif
