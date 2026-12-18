/* Clears the state block (+0x2c, +0xcc) and frees every object of the three lists at +8, +0x14 and
 * +0x20. */

#include "nitro/mi/memory.h"
#include "nnsys/fnd/list.h"


extern int INITi_CpuClear32_0x01ff86fc();

extern int NNSi_FndFreeFromDefaultHeap();

void Ov000_ClearStateFreeLists(char *r4) {
    int *r5;
    int *r6;

    MI_CpuFill8(r4 + 0x2c, 0, 0xa0);
    INITi_CpuClear32_0x01ff86fc(0, r4 + 0xcc, 0x18);
    *(int *)(r4 + 0) = 0;
    *(int *)(r4 + 4) = 0;
    *(short *)(r4 + 0x70) = 1;

    r5 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 8), (void *)(long)(0));
    if (r5 != 0) {
        do {
            r6 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 8), (void *)(long)(r5));
            NNS_FndRemoveListObject((NNSFndList *)(long)(r4 + 8), (void *)(long)(r5));
            if (r5 != 0) {
                NNSi_FndFreeFromDefaultHeap(r5);
            }
            r5 = r6;
        } while (r6 != 0);
    }

    r5 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x14), (void *)(long)(0));
    if (r5 != 0) {
        do {
            r6 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x14), (void *)(long)(r5));
            NNS_FndRemoveListObject((NNSFndList *)(long)(r4 + 0x14), (void *)(long)(r5));
            if (r5 != 0) {
                NNSi_FndFreeFromDefaultHeap(r5);
            }
            r5 = r6;
        } while (r6 != 0);
    }

    r5 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x20), (void *)(long)(0));
    if (r5 != 0) {
        do {
            r6 = NNS_FndGetNextListObject((NNSFndList *)(long)(r4 + 0x20), (void *)(long)(r5));
            NNS_FndRemoveListObject((NNSFndList *)(long)(r4 + 0x20), (void *)(long)(r5));
            if (r5 != 0) {
                NNSi_FndFreeFromDefaultHeap(r5);
            }
            r5 = r6;
        } while (r6 != 0);
    }
}
