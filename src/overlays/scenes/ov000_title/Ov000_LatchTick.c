#pragma thumb on
/* Ov000_LatchTick -- snapshot the current tick into data_0204be1c, ov000. */

#include "nitro/os/common/tick.h"


extern unsigned long long data_0204be1c;
void Ov000_LatchTick(void) {
    data_0204be1c = OS_GetTick();
}
