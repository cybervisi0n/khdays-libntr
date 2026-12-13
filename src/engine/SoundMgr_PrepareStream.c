/* Prepares stream slot index with the stream id. */


#include "nnsys/snd/sndarc_stream.h"

extern int gSoundMgr;

void SoundMgr_PrepareStream(int param_1, int param_2) {
    NNS_SndArcStrmPrepare((struct NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + param_1 * 4), param_2, 0);
}
