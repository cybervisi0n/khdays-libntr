/* Records the current OS tick in a global. */


#include "nitro/os/common/tick.h"
extern long long data_0204be1c;
void Ov008_LatchTick(void)
{
    data_0204be1c = OS_GetTick();
}
