/* True when the stream slot's current playing position is non-zero. */

#include "nnsys/snd/sndarc_stream.h"

#ifdef SDK_BUILD_LINUX
#include "game/sound_context.h"
#else
extern char *gSoundMgr;
#endif


int SoundStrm_HasPlaybackPos(int index) {
#ifdef SDK_BUILD_LINUX
    return NNS_SndArcStrmGetCurrentPlayingPos(&gSoundMgr->strm[index]) != 0;
#else
    return NNS_SndArcStrmGetCurrentPlayingPos((struct NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + index * 4)) != 0;
#endif
}
