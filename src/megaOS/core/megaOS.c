#include "megaOS.h"
#include "stackmanager.h"
#include "processmanager.h"
#include "processservice.h"
#include "dispatcher.h"
#include "scheduler.h"

void init_megaOS(void)
{
  // Switch the system clock from 2 MHz to 32 MHz
  OSC_CTRL |= OSC_RC32MEN_bm;
  while(!(OSC_STATUS & OSC_RC32MRDY_bm));
  CCP = 0xD8;
  CLK_CTRL = (1 << CLK_SCLKSEL_gp);

  kernelData.state = SYSTEM_OK;
  kernelData.error = GLOB_NO_ERROR;

  stackManager_initialize();

  // Reserve the kernel stack
  if(stackManager_lock(KERNEL_BLOCK_START, KERNEL_BLOCK_COUNT) != GLOB_NO_ERROR)
  {
    kernelData.state = SYSTEM_ERROR;
    kernelData.error = GLOB_ERROR_INIT;
  }

  // Reserve the global heap
  if(stackManager_lock(HEAP_BLOCK_START, HEAP_BLOCK_COUNT) != GLOB_NO_ERROR)
  {
    kernelData.state = SYSTEM_ERROR;
    kernelData.error = GLOB_ERROR_INIT;
  }

  processManager_initialize();
  dispatcher_initialize(rr_prio_scheduler);
}

uint8_t run_megaOS(Process_handler userspace_main)
{
  Process* process;

  if(kernelData.state != SYSTEM_ERROR)
  {
    kernelData.error = processService_createProcess(&process, userspace_main, 3, BASE);

    if(kernelData.error == GLOB_NO_ERROR)
    {
      // Start the idle process
      SPL = processManager.running->stackPointer;
      SPH = processManager.running->stackPointer >> 8;

      asm("POP R0");
      asm("OUT __SREG__, R0");

      asm("POP R31");
      asm("POP R30");
      asm("POP R29");
      asm("POP R28");
      asm("POP R27");
      asm("POP R26");
      asm("POP R25");
      asm("POP R24");
      asm("POP R23");
      asm("POP R22");
      asm("POP R21");
      asm("POP R20");
      asm("POP R19");
      asm("POP R18");
      asm("POP R17");
      asm("POP R16");
      asm("POP R15");
      asm("POP R14");
      asm("POP R13");
      asm("POP R12");
      asm("POP R11");
      asm("POP R10");
      asm("POP R9");
      asm("POP R8");
      asm("POP R7");
      asm("POP R6");
      asm("POP R5");
      asm("POP R4");
      asm("POP R3");
      asm("POP R2");
      asm("POP R1");
      asm("POP R0");

      asm("RET");
    }
    else
    {
      kernelData.state = SYSTEM_ERROR;
    }
  }

  return kernelData.error;
}
