/* True when the stream slot's current playing position is non-zero. */

#include "nnsys/snd/sndarc_stream.h"

extern char *gSoundMgr;


int SoundStrm_HasPlaybackPos(int index) {
    return NNS_SndArcStrmGetCurrentPlayingPos((struct NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + index * 4)) != 0;
}
