/*
 * Demo "Scheduler" (round robin with priorities)
 *
 * Three tasks compute without pause and only advance their display every
 * STEP_LOOPS loop iterations. How fast the LEDs move therefore shows directly how
 * much CPU time each task gets from the scheduler.
 *
 *   Task L:  LED0-LED3  running light
 *   Task R1: LED4-LED5  2-bit counter, 3x slower than the running light
 *   Task R2: LED6-LED7  2-bit counter, 6x slower than the running light
 *
 * All processes share the same address space, so the input task controls the others
 * through plain volatile variables:
 *
 *   SW0-SW2: pause/resume task L, R1, R2. A paused task sleeps in megaOS_wait,
 *            and the others get faster because they share the CPU among fewer tasks.
 *   SW3:     switches the priority of task L between BASE and GRAND. There is no
 *            syscall for that, so task L is killed and created again with the new
 *            priority. With GRAND the right side stops: R1 and R2 starve.
 *
 * The input task itself runs with GRAND, so it is still scheduled while task L has
 * GRAND. It sleeps almost all the time and therefore takes hardly any CPU time.
 */

#include "demos.h"

#define STEP_LOOPS      15000

// Speed of the 2-bit counters relative to the running light (higher = slower)
#define R1_STEPS_PER_COUNT  3
#define R2_STEPS_PER_COUNT  6
#define PAUSE_POLL_MS   20
#define INPUT_POLL_MS   20

#define TASK_L   0
#define TASK_R1  1
#define TASK_R2  2
#define TASK_COUNT 3

static volatile bool paused[TASK_COUNT];

static uint8_t pidTask[TASK_COUNT];
static uint8_t pidInput;
static process_priority priorityL = BASE;

// Shows value on count LEDs starting at firstLed. The LEDs are active low.
// Uses single-pin writes (OUTSET/OUTCLR), so tasks never overwrite each other's LEDs.
static void leds_show(uint8_t firstLed, uint8_t count, uint8_t value)
{
  uint8_t i;

  for(i = 0; i < count; i++)
  {
    if(value & (1 << i))
      LED_On(IOPORT_CREATE_PIN(PORTE, firstLed + i));
    else
      LED_Off(IOPORT_CREATE_PIN(PORTE, firstLed + i));
  }
}

// Burns CPU time for STEP_LOOPS loop iterations.
static void busy_step(void)
{
  volatile uint16_t i;

  for(i = 0; i < STEP_LOOPS; i++)
  {
  }
}

static void pause_if_requested(uint8_t task)
{
  while(paused[task])
  {
    megaOS_wait(PAUSE_POLL_MS);
  }
}

static void task_left(void)
{
  uint8_t position = 0;

  while(1)
  {
    pause_if_requested(TASK_L);
    leds_show(0, 4, 1 << position);
    position = (position + 1) & 0x03;
    busy_step();
  }
}

// The counter advances only every stepsPerCount busy steps, so the right tasks count
// slower than the running light although they get the same CPU time.
static void task_right(uint8_t task, uint8_t firstLed, uint8_t stepsPerCount)
{
  uint8_t counter = 0;
  uint8_t step;

  while(1)
  {
    leds_show(firstLed, 2, counter);
    counter = (counter + 1) & 0x03;

    for(step = 0; step < stepsPerCount; step++)
    {
      pause_if_requested(task);
      busy_step();
    }
  }
}

static void task_right1(void)
{
  task_right(TASK_R1, 4, R1_STEPS_PER_COUNT);
}

static void task_right2(void)
{
  task_right(TASK_R2, 6, R2_STEPS_PER_COUNT);
}

static void input_process(void)
{
  uint8_t i;
  bool wasPressed[TASK_COUNT + 1] = { false };

  while(1)
  {
    for(i = 0; i <= TASK_COUNT; i++)
    {
      bool pressed = gpio_pin_is_low(IOPORT_CREATE_PIN(PORTF, i));

      if(pressed && !wasPressed[i])
      {
        if(i < TASK_COUNT)
        {
          paused[i] = !paused[i];
        }
        else
        {
          // SW3: restart task L with the other priority
          priorityL = (priorityL == BASE) ? GRAND : BASE;

          megaOS_killProcess(pidTask[TASK_L]);
          megaOS_createProcess(&pidTask[TASK_L], task_left, 2, priorityL);
        }
      }

      wasPressed[i] = pressed;
    }

    // Also serves as debouncing
    megaOS_wait(INPUT_POLL_MS);
  }
}

void demo_scheduler_startup(void)
{
  megaOS_createProcess(&pidTask[TASK_L], task_left, 2, priorityL);
  megaOS_createProcess(&pidTask[TASK_R1], task_right1, 2, BASE);
  megaOS_createProcess(&pidTask[TASK_R2], task_right2, 2, BASE);
  megaOS_createProcess(&pidInput, input_process, 3, GRAND);
}
