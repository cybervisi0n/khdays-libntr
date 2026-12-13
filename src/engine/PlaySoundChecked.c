/* Starts a sound effect sequence from the sound archive unless the same sound was just played
 * (recent-sound ring). */

#include <nnsys/snd/sndarc_player.h>

extern unsigned char *gSoundMgr;
extern int RecentRing_Record(void *ptr, int arg);


void PlaySoundChecked(void *ptr, int arg) {
    if (ptr == 0) {
        ptr = *(void **)(gSoundMgr + 0x9c);
    }

    if (RecentRing_Record(ptr, arg) == 0) {
        return;
    }

    NNS_SndArcPlayerStartSeqArc((struct NNSSndHandle *)(gSoundMgr + 0xb44c8), (int)ptr, arg);
}
