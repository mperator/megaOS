#include "malloc.h"
#include "stackmanager.h"

/*  One block for the process structure and the context switch data is added
 *  to the requested stack size. The process structure is placed at the lowest address.
 */
uint8_t malloc_process(Process** process, uint8_t stackBlocks)
{
  uint8_t error;
  // + 1 block for the process structure (16 bytes) and context switch data (39 bytes)
  uint32_t nbrOfBlocks = (uint32_t)stackBlocks + 1;
  uint32_t stackAddr_h;
  Process* p;

  stackAddr_h = stackManager_allocate(&error, nbrOfBlocks);

  if(error == GLOB_NO_ERROR)
  {
    p = (Process*)(stackAddr_h - nbrOfBlocks * STACK_BLOCK_SIZE + 1);

    p->stackPointer = stackAddr_h;
    p->nbrOfBlocks = nbrOfBlocks;
    p->stackAddr_h = stackAddr_h;

    *process = p;
  }

  return error;
}
