/* Runs every entry of the current effect list (data_0204c22c): with the list's +0x6c request clear
 * the +0x68 state resets; inside the effect arena (gSubHeap, Heap_SetCurrent) each of the +8
 * entries (+4 array, 12 bytes each) is stepped by CmdPacket_Dispatch; the request is then consumed. */

#include "game/engine.h"

#include "game/session.h"
extern GameHeap *gSubHeap;

void EffectList_Step(void)
{
    PacketCtx *list = data_0204c22c;
    int i;
    GameHeap *old;

    if (list == 0) {
        return;
    }
    if (list->request == 0) {
        list->state = 0;
    }
    old = Heap_SetCurrent(gSubHeap);
    for (i = 0; i < list->slotCount; i++) {
        CmdPacket_Dispatch(&list->slot[i]);
    }
    list->request = 0;
    Heap_SetCurrent(old);
}
