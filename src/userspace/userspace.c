/*
 * Test application for the XPLAIN board:
 * process1 periodically toggles LED4 and LED7 (counter-based), process2 toggles LED1-LED3 every 500 ms.
 * Both share testlock.
 */

#include "userspace.h"

void process1(void)
{
  volatile uint16_t counter = 1000;

  megaOS_wait(7500);

  while(1)
  {
    counter--;

    if(counter == 0)
    {
      LOCK(&testlock);

      asm("NOP");

      LED_Toggle(LED4);
      LED_Toggle(LED7);

      counter = 2000;

      UNLOCK(&testlock);
    }

    megaOS_wait(10);
  }
}

void process2(void)
{
  while(1)
  {
    megaOS_wait(500);

    LOCK(&testlock);

    asm("NOP");

    LED_Toggle(LED1);
    LED_Toggle(LED2);
    LED_Toggle(LED3);

    UNLOCK(&testlock);
  }
}

void startup(void)
{
  lock_initialize(&testlock);
  signal_initialize(&testsignal);

  megaOS_createProcess(&pid2, process2, 3, BASE);
  megaOS_createProcess(&pid1, process1, 3, BASE);
}
