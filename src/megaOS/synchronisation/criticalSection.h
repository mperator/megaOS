#ifndef _CRITICALSECTION_H_
#define _CRITICALSECTION_H_

#include <asf.h>

uint8_t criticalSection_enter();
void criticalSection_leave(uint8_t status);

#endif
