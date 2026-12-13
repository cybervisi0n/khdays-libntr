/* Sets the animation sequence of a 2D slot's cell animation from its resource's sequence list. */

#include "nnsys/g2d/g2d_CellAnimation.h"
#include "nnsys/g2d/load/g2d_NAN_load.h"

extern int List_Nth(int a, int b);



void SetSubitemValueFromIndex(void *pArg1, int param_2, unsigned param_3) {
    int param_1 = (int)pArg1;
    int r;
    if (param_2 < 0) return;
    r = List_Nth(param_1, *(int *)(param_1 + param_2 * 0x8c + 0x78));
    r = (int)NNS_G2dGetAnimSequenceByIdx((const NNSG2dAnimBankData *)*(unsigned short **)(r + 0x10), param_3 & 0xffff);
    NNS_G2dSetCellAnimationSequence((NNSG2dCellAnimation *)(param_1 + 0x18 + param_2 * 0x8c), (const NNSG2dAnimSequence *)r);
}
