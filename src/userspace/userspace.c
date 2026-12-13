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

static void original_startup(void)
{
  lock_initialize(&testlock);
  signal_initialize(&testsignal);

  megaOS_createProcess(&pid2, process2, 3, BASE);
  megaOS_createProcess(&pid1, process1, 3, BASE);
}

/*
 * Demo selection with the buttons SW4-SW6 (SW0-SW3 are used by the demos themselves).
 *
 * Stopping a running demo with megaOS_killProcess is not clean: processes that are
 * blocked in a lock or signal list would never be freed. Instead the selection is stored
 * in a .noinit variable, which keeps its value across a reset, and the controller is
 * restarted with a software reset. After power-on, MEGAOS_DEMO is used.
 */

#define DEMO_COUNT       3
#define DEMO_FIRST_BTN   4   // SW4 = demo 0 ... SW6 = demo 2
#define DEMO_MAGIC       0xA5

static uint8_t demoSelection __attribute__((section(".noinit")));
static uint8_t demoMagic     __attribute__((section(".noinit")));

static uint8_t pidSelector;

static uint8_t demo_selected(void)
{
  bool softwareReset = (RST.STATUS & RST_SRF_bm) != 0;

  // Clear the reset flags (write 1 to clear)
  RST.STATUS = RST.STATUS;

  if(softwareReset && demoMagic == DEMO_MAGIC && demoSelection < DEMO_COUNT)
  {
    return demoSelection;
  }

  return MEGAOS_DEMO;
}

static void selector_process(void)
{
  uint8_t i;

  while(1)
  {
    for(i = 0; i < DEMO_COUNT; i++)
    {
      if(gpio_pin_is_low(IOPORT_CREATE_PIN(PORTF, DEMO_FIRST_BTN + i)))
      {
        // Wait until the button is released, then restart with the new demo
        while(gpio_pin_is_low(IOPORT_CREATE_PIN(PORTF, DEMO_FIRST_BTN + i)))
        {
          megaOS_wait(10);
        }

        demoSelection = i;
        demoMagic = DEMO_MAGIC;

        cli();
        _PROTECTED_WRITE(RST.CTRL, RST_SWRST_bm);
      }
    }

    megaOS_wait(20);
  }
}

void startup(void)
{
  uint8_t demo = demo_selected();
  uint8_t i;

  // Briefly flash the LED above the button that belongs to the running demo
  for(i = 0; i < 6; i++)
  {
    LED_Toggle(IOPORT_CREATE_PIN(PORTE, DEMO_FIRST_BTN + demo));
    megaOS_wait(100);
  }

  megaOS_createProcess(&pidSelector, selector_process, 2, BASE);

  switch(demo)
  {
    case 1:  demo_scheduler_startup(); break;
    case 2:  demo_fireworks_startup(); break;
    default: original_startup();       break;
  }
}
