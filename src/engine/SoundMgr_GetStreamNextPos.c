/* Next playing position of stream slot index, or -1 at the end. */

#include "nnsys/snd/sndarc_stream.h"

extern unsigned char *gSoundMgr;



int SoundMgr_GetStreamNextPos(int index) {
    unsigned int value = NNS_SndArcStrmGetCurrentPlayingPos((struct NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + index * 4)) + 1;

    if (value >= NNS_SndArcStrmGetTimeLength((struct NNSSndStrmHandle *)(gSoundMgr + 0xb44bc + index * 4))) {
        value = -1;
    }

    return value;
}
