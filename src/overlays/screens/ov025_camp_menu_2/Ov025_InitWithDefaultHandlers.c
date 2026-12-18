/* Zero a 0xc-byte record, then set its +4/+8 handler slots from the source pair, falling back to
 * the default handlers MsgDb_FetchRecord / DispatchByNodeKind when a slot is null. */

#include "nitro/mi/memory.h"

#include "game/engine.h"


void Ov025_InitWithDefaultHandlers(unsigned int *arg0, unsigned int *arg1) {
    unsigned int v;
    MI_CpuFill8(arg0, 0, 0xc);
    v = arg1[0];
    if (v == 0) v = (unsigned int)MsgDb_FetchRecord;
    arg0[1] = v;
    v = arg1[1];
    if (v == 0) v = (unsigned int)DispatchByNodeKind;
    arg0[2] = v;
}
