/* Starts stream slot index at the position with the manager's volume. */


#include "nnsys/snd/sndarc_stream.h"

extern unsigned char *gSoundMgr;

int SoundMgr_StartStream(int arg0, int arg1)
{
    unsigned char *base = gSoundMgr;
    return (int)NNS_SndArcStrmStart((struct NNSSndStrmHandle *)(base + 0xb44bc + arg0 * 4), base[0xb47b7], arg1);
}
