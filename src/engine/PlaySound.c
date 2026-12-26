/* Starts a sound effect sequence from the sound archive (on the default bank when none is given).
 */

#include <nnsys/snd/sndarc_player.h>

#ifdef SDK_BUILD_LINUX
#include "game/sound_context.h"
#else
extern char *gSoundMgr;
#endif


int PlaySound(int arg0, int arg1) {
#ifdef SDK_BUILD_LINUX
    return NNS_SndArcPlayerStartSeqArc(&gSoundMgr->bgmHandle, arg0, arg1);
#else
    if (arg0 == 0) {
        arg0 = *(int *)(gSoundMgr + 0x9c);
    }

    return NNS_SndArcPlayerStartSeqArc((struct NNSSndHandle *)(gSoundMgr + 0xb44c8), arg0, arg1);
#endif
}
