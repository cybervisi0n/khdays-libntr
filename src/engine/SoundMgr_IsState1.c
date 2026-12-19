/* Whether the sound manager state (+0xb46fc) is 1. */

#include "game/sound_context.h"

int SoundMgr_IsState1(void) {
    return gSoundMgr->bgmState == 1;
}
