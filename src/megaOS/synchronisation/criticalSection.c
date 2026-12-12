#include "criticalSection.h"

// private
void criticalSection_initialize()
{
  sei();
}

uint8_t criticalSection_enter()
{
  uint8_t status = SREG;

  if(status & 128)
    cli();

  return status;
}

void criticalSection_leave(uint8_t status)
{
  if(status & 128)
    sei();
}
