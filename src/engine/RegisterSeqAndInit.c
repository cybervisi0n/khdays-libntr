/* Registers and initializes a sequence object from its resource descriptor. */


extern void ModelInst_Init();
extern int SND_RegisterSeq(int arg1, int arg3);

void RegisterSeqAndInit(void *pThis_, void *pArg1, int arg2, int arg3) {
    int this_ = (int)pThis_;
    int arg1 = (int)pArg1;
    *(int *)(this_ + 0x74) = SND_RegisterSeq(arg1, arg3);
    ModelInst_Init(this_, arg2, 1, arg3);
}
