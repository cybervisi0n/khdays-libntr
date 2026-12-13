/* Stops every sound-effect player (players 2 to 31). */



#include "nnsys/snd/player.h"

void SoundMgr_StopAllSePlayers(void) {
    int index;

    for (index = 2; index < 0x20; index++) {
        NNS_SndPlayerStopSeqByPlayerNo(index, 0);
    }
}
