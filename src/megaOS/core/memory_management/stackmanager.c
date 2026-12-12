#include "stackmanager.h"

void stackManager_initialize(void)
{
  uint8_t i;
  for(i = 0; i < STACK_BLOCK_COUNT; i++)
  {
    stackManager.blocks[i] = STACK_BLOCK_FREE;
  }
}

uint32_t stackManager_allocate(_out_ uint8_t* error, uint8_t blockCount)
{
  uint8_t freeBlocks = 0;
  int i, j;

  for(i = 0; i < STACK_BLOCK_COUNT; i++)
  {
    if(stackManager.blocks[i] == STACK_BLOCK_FREE)
    {
      freeBlocks++;

      if(freeBlocks == blockCount)
      {
        for(j = 0; j < freeBlocks; j++)
        {
          stackManager.blocks[i - j] = STACK_BLOCK_USED;
        }

        *error = GLOB_NO_ERROR;

        return RAMEND - (i - freeBlocks + 1) * STACK_BLOCK_SIZE;
      }
    }
    else
    {
      freeBlocks = 0;
    }
  }

  *error = GLOB_ERROR_OUT_OF_MEMORY;
  return 0;
}

void stackManager_free(uint32_t stackAddr_h, uint8_t blockCount)
{
  uint8_t startBlock = (RAMEND - stackAddr_h) / STACK_BLOCK_SIZE;
  int i;

  for(i = 0; i < blockCount; i++)
  {
    stackManager.blocks[startBlock + i] = STACK_BLOCK_FREE;
  }
}

uint8_t stackManager_lock(uint8_t startBlock, uint8_t blockCount)
{
  uint8_t i;
  uint8_t error = GLOB_NO_ERROR;

  for(i = 0; i < blockCount; i++)
  {
    if(stackManager.blocks[startBlock + i] == STACK_BLOCK_USED)
    {
      error = GLOB_ERROR_BLOCK_LOCKED;
    }

    stackManager.blocks[startBlock + i] = STACK_BLOCK_USED;
  }

  return error;
}
