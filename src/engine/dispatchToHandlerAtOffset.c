/* Sets the volume of the BGM player. */

extern int gSoundMgr;
#include "nnsys/snd/player.h"
void dispatchToHandlerAtOffset(int param_1) {
    NNS_SndPlayerSetVolume((NNSSndHandle *)(gSoundMgr + 0xb44c8), param_1);
}
