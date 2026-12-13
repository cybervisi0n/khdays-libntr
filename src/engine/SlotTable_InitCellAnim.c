/* Initialises the entry's cell animation with sequence b of the bank (skips negative). */




#include "nnsys/g2d/g2d_CellAnimation.h"
#include "nnsys/g2d/load/g2d_NAN_load.h"

void SlotTable_InitCellAnim(void *p, unsigned int a, void *q, int b)
{
    unsigned int v;
    if (b < 0) return;
    v = (unsigned int)NNS_G2dGetAnimSequenceByIdx((const NNSG2dAnimBankData *)(unsigned long)a, (unsigned int)(unsigned short)b);
    NNS_G2dInitCellAnimation((NNSG2dCellAnimation *)p, (const NNSG2dAnimSequence *)v, (const NNSG2dCellDataBank *)q);
}
