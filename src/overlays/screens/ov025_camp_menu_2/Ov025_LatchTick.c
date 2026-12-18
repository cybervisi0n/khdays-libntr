/* Records the current OS tick in a global. */


#include "nitro/os/common/tick.h"
extern int data_0204be1c;

void Ov025_LatchTick(void) {
    *(long long *)&data_0204be1c = OS_GetTick();
}
