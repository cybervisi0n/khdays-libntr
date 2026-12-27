/* Gets the NNS root heap and ORs bit 8 into the u16 at heap+2; if bit 0x10 is now clear returns 0,
 * else calls Scene_RequestPending(SCENE_CALENDAR, 0x190) and returns -2. */

#include "game/engine.h"

#include "game/scene.h"
extern char *NNSi_FndGetCurrentRootHeap(void);

int Ov012_SetHeapFlag8CheckFlag10(void) {
    unsigned short *p = (unsigned short *)(NNSi_FndGetCurrentRootHeap() + 2);
    unsigned int v = *p | 8;
    *p = v;
    if ((v & 0x10) == 0) return 0;
    Scene_RequestPending(SCENE_CALENDAR, 0x190);
    return -2;
}
