/* Release the pending deferred-draw handle (data_0204c20c[1]) if any: run its
 * finalizer (NNS_G3dResDefaultRelease with the supplied args), free the buffer, and clear both
 * slots of the handle pair. Returns 1. */
#pragma thumb on
#include "nnsys/g3d/util.h"

extern void NNSi_FndFreeFromDefaultHeap(void *p);
extern int data_0204c20c[];
int DeferredDraw_Release(int param_1, int param_2, int param_3, int param_4) {
    if ((unsigned int *)data_0204c20c[1] != 0) {
        /* SDK NNS_G3dResDefaultRelease takes a single arg; the supplied args
         * (param_2/3/4) have no SDK counterpart and are dropped. */
        NNS_G3dResDefaultRelease((void *)data_0204c20c[1]);
        (void)param_2; (void)param_3; (void)param_4;
        NNSi_FndFreeFromDefaultHeap((void *)data_0204c20c[1]);
        data_0204c20c[1] = 0;
        data_0204c20c[0] = 0;
    }
    return 1;
}
