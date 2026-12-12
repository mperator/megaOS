#ifndef _STACKMANAGER_H_
#define _STACKMANAGER_H_

#include <asf.h>
#include "defines.h"

#include "kerneldata.h"

typedef struct
{
  uint8_t blocks[STACK_BLOCK_COUNT];  // Usage state of each stack block
}StackManager;

StackManager stackManager;

void stackManager_initialize(void);

/*  Searches for blockCount consecutive free blocks (first fit) and returns
 *  the highest address of the area.
 */
uint32_t stackManager_allocate(_out_ uint8_t* error, uint8_t blockCount);

void stackManager_free(uint32_t stackAddr_h, uint8_t blockCount);

/*  Reserves blocks (kernel, global heap). */
uint8_t stackManager_lock(uint8_t startBlock, uint8_t blockCount);

#endif
