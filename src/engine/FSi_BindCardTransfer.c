#pragma thumb on
/* Switch the active card-transfer id. When the id is unchanged, just re-arm the current slot at
 * +0x98. Otherwise store the new id, wait for the card thread to go idle, re-arm the previous
 * slot at +0x94, bind the id to the list, and allocate a new current slot.
 *
 * Parked as an address-CSE tie -- the original recomputes `obj+0x9c` in each branch (in THUMB
 * that is two instructions, since 0x9c is past the scaled ldr offset) while mwcc hoisted it into
 * a callee-saved register. Reaching the fields through a STRUCT is what reproduces it: each
 * `obj->waveState` is its own address computation, where a single `*(unsigned int *)(obj + 0x9c)`
 * expression is one value mwcc is free to keep. */

#include <nnsys/snd/heap.h>
#include <nnsys/snd/sndarc_loader.h>

extern long long FSi_WaitForCardThread(void);
extern void SoundMgr_WaitLoaderIfState1(long long tick);



#include "game/sound_context.h"

void FSi_BindCardTransfer(unsigned int id) {
    SoundCtx *obj = gSoundMgr;

    if ((unsigned int)obj->waveState == id) {
        NNS_SndHeapLoadState(obj->mainHeap, obj->waveLevel);
        return;
    }
    obj->waveState = id;
    SoundMgr_WaitLoaderIfState1(FSi_WaitForCardThread());
    NNS_SndHeapLoadState(obj->mainHeap, obj->prevWaveLevel);
    NNS_SndArcLoadSeqArc(id, obj->mainHeap);
    obj->waveLevel = NNS_SndHeapSaveState(obj->mainHeap);
}
