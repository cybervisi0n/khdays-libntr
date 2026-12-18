/* Ov002_RewindTagTrackerNode -- (re)arm an animation node: zero its accumulator
 * (+0x14/+0x18), stamp the current time (+0x1c), rewind to frame 0 (+4) and hand
 * that frame to the resolver. See Ov002_TickTagTrackerNodes for the ticker. */

#include "nitro/os/common/tick.h"


extern void Ov002_TagTracker_InvokeCallback(int owner, int tag);

void Ov002_RewindTagTrackerNode(int param_1, int param_2) {
    *(int *)(param_2 + 0x14) = 0;
    *(int *)(param_2 + 0x18) = 0;
    *(long long *)(param_2 + 0x1c) = OS_GetTick();
    *(unsigned short *)(param_2 + 4) = 0;
    Ov002_TagTracker_InvokeCallback(param_1,
        *(int *)(*(int *)(param_2 + 0x2c) + *(unsigned short *)(param_2 + 4) * 4));
}
