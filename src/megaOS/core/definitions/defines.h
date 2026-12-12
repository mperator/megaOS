#ifndef DEFINES_H_
#define DEFINES_H_

#define _out_  // Marks an output parameter

#define nullptr 0x0000

#define MEGAOS_PROCESS_COUNT 32

// Memory management: the stack is divided into blocks (8 KByte / 128 bytes = 64 blocks).
// Block 0 is located at the highest address (RAMEND).
#define STACK_BLOCK_SIZE 128
#define STACK_BLOCK_COUNT 64

#define STACK_BLOCK_FREE 0
#define STACK_BLOCK_USED 1

// Reserved areas (see README, "Memory management")
#define KERNEL_BLOCK_START 0  // 2 blocks = 256-byte kernel stack at the highest address
#define KERNEL_BLOCK_COUNT 2
#define HEAP_BLOCK_START 56  // 8 blocks = 1 KByte global heap starting at 0x2000
#define HEAP_BLOCK_COUNT 8

#include "errorcodes.h"

#endif /* DEFINES_H_ */
