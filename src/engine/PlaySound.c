/* Starts a sound effect sequence from the sound archive (on the default bank when none is given).
 */

#include <nnsys/snd/sndarc_player.h>

extern char *gSoundMgr;


int PlaySound(int arg0, int arg1) {
    if (arg0 == 0) {
        arg0 = *(int *)(gSoundMgr + 0x9c);
    }

    return NNS_SndArcPlayerStartSeqArc((struct NNSSndHandle *)(gSoundMgr + 0xb44c8), arg0, arg1);
}
