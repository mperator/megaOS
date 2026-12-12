/*
 * Runtime environment (kernel data), see README, "System architecture".
 */

#ifndef _KERNELDATA_H_
#define _KERNELDATA_H_

#include <asf.h>

typedef enum { SYSTEM_OK = 0, SYSTEM_ERROR = 1 } system_state;

typedef struct
{
  uint32_t kernelStackPointer;  // Kernel stack pointer, loaded when switching into the kernel
  system_state state;           // System state
  uint8_t error;                // Last error code
}KernelData;

KernelData kernelData;

#endif
