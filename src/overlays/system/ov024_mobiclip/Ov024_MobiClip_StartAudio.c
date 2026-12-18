#include "nitro/os/ARM9/cache.h"
/* MobiClip: hand the decoded audio to the two hardware channels.
 *
 * The stream keeps its left and right sample buffers separate. Both are pushed
 * out of the data cache, channels 0 and 1 are taken, each is pointed at its own
 * buffer as a looping 16-bit stream, and an alarm is armed to fire every half
 * buffer so the decoder can refill the half that just played.
 */

#include "nitro/snd/ARM9/interface.h"
#include "nitro/snd/common/alarm.h"
#include "nitro/snd/common/command.h"


#include "nitro/types.h"

struct MobiClipAudioStream {
    int pad0000;
    short *pLeft;
    short *pRight;
    int pad000c;
    int nSampleRate;
    int pad0014;
    u32 nBlockSamples;
    int pad001c;
    u32 nBlocks;
};

extern int Math_DivMod(u32 nBase, int nSampleRate);


extern void Ov024_MuteChannel3(void);

void Ov024_MobiClip_StartAudio(struct MobiClipAudioStream *pStream)
{
    int nTimer;

    nTimer = Math_DivMod(0x00ffb0ff, pStream->nSampleRate);
    DC_StoreRange(pStream->pLeft, (pStream->nBlocks * pStream->nBlockSamples) << 1);
    DC_StoreRange(pStream->pRight, (pStream->nBlocks * pStream->nBlockSamples) << 1);
    SND_LockChannel(3, 0);
    SND_SetupChannelPcm(0, 1, pStream->pLeft, 1, 0,
                        (pStream->nBlocks * pStream->nBlockSamples) >> 1,
                        0, 0, nTimer, 0x20);
    SND_SetupChannelPcm(1, 1, pStream->pRight, 1, 0,
                        (pStream->nBlocks * pStream->nBlockSamples) >> 1,
                        0, 0, nTimer, 0x5f);
    SND_SetupAlarm(0, nTimer * 0x64, 0, (void *)&Ov024_MuteChannel3, 0);
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(1);
}
