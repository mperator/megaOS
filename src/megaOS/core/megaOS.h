#ifndef MEGAOS_H_
#define MEGAOS_H_

#include <asf.h>

#include "defines.h"
#include "process.h"
#include "stackmanager.h"

void init_megaOS(void);
uint8_t run_megaOS(Process_handler userspace_main);

#endif /* MEGAOS_H_ */
