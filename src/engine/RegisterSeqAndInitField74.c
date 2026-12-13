/* Registers the model's animation sequence (+0x74) and initialises the model instance with its
 * resource. */


extern void ModelInst_Init();
extern int SND_RegisterSeq(int arg1, int arg3);

void RegisterSeqAndInitField74(int this_, int arg1, int arg2, int arg3) {
    *(int *)(this_ + 0x74) = SND_RegisterSeq(arg1, arg3);
    ModelInst_Init(this_, arg2, 0, arg3);
}
