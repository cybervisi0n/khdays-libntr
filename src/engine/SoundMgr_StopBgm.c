/* Stops the BGM player sequence with the fade frames and marks the manager stopping. */

#include "nnsys/snd/player.h"

extern unsigned char *gSoundMgr;


void SoundMgr_StopBgm(int arg) {
    unsigned char *base = gSoundMgr;

    *(short *)(base + 0xb46f6) = -1;
    NNS_SndPlayerStopSeq((struct NNSSndHandle *)(base + 0xb44c4), arg);
    *(int *)(base + 0xb4700) = arg;
    *(unsigned char *)(base + 0xb46fc) = 4;
}
