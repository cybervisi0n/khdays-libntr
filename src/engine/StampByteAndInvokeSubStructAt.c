/* Starts a stream on one of the stream players and records the stream id. */


#include "nnsys/snd/sndarc_stream.h"

extern int gSoundMgr;

void StampByteAndInvokeSubStructAt(int arg0, int arg1) {
    *(unsigned char *)(gSoundMgr + 0xb47b7) = arg1;
    NNS_SndArcStrmStart((NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + (arg0 << 2)), arg1, 0);
}
