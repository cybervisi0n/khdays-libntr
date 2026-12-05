/* Initialises the entry's cell animation with sequence b of the bank (skips negative). */




void SlotTable_InitCellAnim(void *p, unsigned int a, void *q, int b)
{
    unsigned int v;
    if (b < 0) return;
    v = NNS_G2dGetAnimSequenceByIdx(a, (unsigned int)(unsigned short)b);
    NNS_G2dInitCellAnimation(p, v, q);
}
