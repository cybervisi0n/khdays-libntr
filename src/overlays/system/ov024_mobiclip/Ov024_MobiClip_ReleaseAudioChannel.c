/* Ov024_MobiClip_ReleaseAudioChannel -- MobiClip player: silence and release the video's audio channel.
 * Mutes channel 3, waits for the sound command queue to drain around stopping the timer, then
 * unlocks the channel and waits again. */

#include "nitro/snd/ARM9/interface.h"
#include "nitro/snd/common/command.h"








void Ov024_MobiClip_ReleaseAudioChannel(void) {
    unsigned int tag;

    SND_SetChannelVolume(3, 0, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
    SND_StopTimer(3, 0, 0, 0);
    SND_UnlockChannel(3, 0);
    SND_FlushCommand(1);
}
