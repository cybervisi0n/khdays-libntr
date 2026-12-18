/* Ov008_RebuildGridHits -- rebuild every grid hit cell: resets the layer (Ov008_RebuildPanelRevealMask),
 * re-registers each node in the list at obj+0x1e7c with its (page, col, row) keys, then flushes
 * the renderer at obj+0xac. */
#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov008_RebuildPanelRevealMask(int obj);

extern void Ov008_PlaceNodeShape(int obj, int node, unsigned int page, unsigned int col,
                                unsigned int row, int flag);
extern void EnqueueObjGfxCommand(int renderer);

void Ov008_RebuildGridHits(int param_1) {
    intptr_t n;
    Ov008_RebuildPanelRevealMask(param_1);
    for (n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1e7c), 0); n != 0;
         n = (intptr_t)NNS_FndGetNextListObject((void *)(param_1 + 0x1e7c), (void *)(intptr_t)n)) {
        Ov008_PlaceNodeShape(param_1, n, *(unsigned short *)(n + 10),
                            *(unsigned short *)(n + 0xc), *(unsigned short *)(n + 0xe), 0);
    }
    EnqueueObjGfxCommand(param_1 + 0xac);
}
