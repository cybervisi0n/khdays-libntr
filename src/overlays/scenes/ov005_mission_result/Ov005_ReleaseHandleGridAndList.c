/* Releases the 3x40 handle grid and every node of the list (DispatchByNodeKind on each), freeing
 * the nodes. */

#include "nnsys/fnd/list.h"


#include "game/engine.h"



extern int NNSi_FndFreeFromDefaultHeap();

void Ov005_ReleaseHandleGridAndList(int unused, int **a, int *b) {
    int i, j;
    int *cur;
    int *next;

    if (a != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x28; j++) {
                if (a[j] != 0) {
                    DispatchByNodeKind(&a[j]);
                }
            }
            a += 0x28;
        }
    }

    if (b == 0) {
        return;
    }

    cur = (int *)NNS_FndGetNextListObject((NNSFndList *)(long)(b), (void *)(long)(0));
    if (cur == 0) {
        return;
    }

    for (;;) {
        next = (int *)NNS_FndGetNextListObject((NNSFndList *)(long)(b), (void *)(long)(cur));
        NNS_FndRemoveListObject((NNSFndList *)(long)(b), (void *)(long)(cur));
        DispatchByNodeKind(cur + 9);
        if (cur != 0) {
            NNSi_FndFreeFromDefaultHeap(cur);
        }
        cur = next;
        if (next == 0) {
            return;
        }
    }
}
