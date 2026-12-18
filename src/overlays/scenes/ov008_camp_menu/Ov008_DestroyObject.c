/* Destroy one object: if ctx's current-pointer (+0x4a70) points at obj, clear it;
 * release its two slot handles (+0x14,+0x18) unless empty (-1); unlink obj from
 * ctx's list (+0x4a38); free obj. */
#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Slot_UnlinkIfLinked(int ctx, int handle);

extern void NNSi_FndFreeFromDefaultHeap(int obj);
void Ov008_DestroyObject(int ctx, int obj) {
    int i;
    if (*(int *)(ctx + 0x4a70) == obj) {
        *(int *)(ctx + 0x4a70) = 0;
    }
    for (i = 0; i < 2; i++) {
        int handle = *(int *)(obj + i * 4 + 0x14);
        if (handle != -1) {
            Slot_UnlinkIfLinked(ctx, handle);
        }
    }
    NNS_FndRemoveListObject((NNSFndList *)(intptr_t)(ctx + 0x4a38), (void *)(intptr_t)obj);
    if (obj != 0) {
        NNSi_FndFreeFromDefaultHeap(obj);
    }
}
