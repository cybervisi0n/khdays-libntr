/* Starts a stream on one of the stream players and records the stream id. */


#include "nnsys/snd/sndarc_stream.h"

#ifdef SDK_BUILD_LINUX
#include "game/sound_context.h"
#else
extern int gSoundMgr;
#endif

void StampByteAndInvokeSubStructAt(int arg0, int arg1) {
#ifdef SDK_BUILD_LINUX
    gSoundMgr->streamId = arg1;
    NNS_SndArcStrmStart(&gSoundMgr->strm[arg0], arg1, 0);
#else
    *(unsigned char *)(gSoundMgr + 0xb47b7) = arg1;
    NNS_SndArcStrmStart((NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + (arg0 << 2)), arg1, 0);
#endif
}
