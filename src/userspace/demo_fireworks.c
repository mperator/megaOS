/*
 * Demo "Fireworks" (dynamic processes)
 *
 * A launcher process creates a new rocket process for each LED at runtime, one after
 * the other. Each rocket flickers its LED for a while and then simply returns. The exit
 * handler removes the process and frees its stack blocks and PID again.
 * Because the launcher starts new rounds forever, the demo also shows that memory and
 * PIDs are really freed: otherwise process creation would fail after a few rounds and
 * all LEDs would stay on.
 */

#include "demos.h"

#define ROCKET_STACK_BLOCKS 2

static uint8_t pidLauncher;

// Flickers an LED, faster for low LEDs, and then terminates.
static void rocket(ioport_pin_t led, uint16_t period, uint8_t sparks)
{
  uint8_t i;

  for(i = 0; i < sparks; i++)
  {
    LED_Toggle(led);
    megaOS_wait(period);
  }

  LED_Off(led);
  // Returning ends the process (exit handler)
}

// A process handler has no parameters, so there is one small entry function per LED.
#define ROCKET(n) static void rocket##n(void) { rocket(LED##n, 30 + (n) * 10, 10 + (n) * 2); }
ROCKET(0)
ROCKET(1)
ROCKET(2)
ROCKET(3)
ROCKET(4)
ROCKET(5)
ROCKET(6)
ROCKET(7)

static const megaOSProcess_handler rockets[LED_COUNT] =
{
  rocket0, rocket1, rocket2, rocket3, rocket4, rocket5, rocket6, rocket7
};

static void launcher_process(void)
{
  uint8_t i;
  uint8_t pid;
  bool ascending = true;

  while(1)
  {
    for(i = 0; i < LED_COUNT; i++)
    {
      uint8_t n = ascending ? i : (LED_COUNT - 1 - i);

      if(megaOS_createProcess(&pid, rockets[n], ROCKET_STACK_BLOCKS, BASE) != GLOB_NO_ERROR)
      {
        // Out of memory or PIDs: show it with all LEDs on and stop
        PORTE.OUT = 0x00;
        while(1)
        {
          megaOS_wait(1000);
        }
      }

      megaOS_wait(120);
    }

    ascending = !ascending;

    // Pause until all rockets of this round are done
    megaOS_wait(2500);
  }
}

void demo_fireworks_startup(void)
{
  megaOS_createProcess(&pidLauncher, launcher_process, 3, BASE);
}
