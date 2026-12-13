/*
 * Include header files for all drivers that have been imported from
 * Atmel Software Framework (ASF).
 */
#include <asf.h>
#include "megaOS.h"
#include "userspace.h"

int main (void)
{
  board_init();

  init_megaOS();
  run_megaOS(startup);

  return 0;
}
