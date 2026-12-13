/* Pauses or resumes the BGM player; returns the current BGM id when none is playing. */

#include "nnsys/snd/player.h"

extern char *gSoundMgr;


int SoundMgr_PauseBgm(int arg) {
    char *base = gSoundMgr;
    int value = *(short *)(base + 0xb46f6);

    if (value < 0) {
        return value;
    }

    NNS_SndPlayerPause((struct NNSSndHandle *)(base + 0xb44c4), (BOOL)arg);
    return 0;
}
