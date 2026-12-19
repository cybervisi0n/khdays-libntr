/* Calls the object's vtable slot 1 on its +4 sub-object. */

#ifdef SDK_PORT
#include "game/tile_text.h"

int CallVirtSlot1(TileTextRenderer *renderer, int color)
{
    NNS_G2dCharCanvasClear(&renderer->canvas, color);
    return 0;
}
#else
int CallVirtSlot1(int *p, int q) {
    return ((int (*)(int *, int))(((int *)p[6])[1]))((int *)((char *)p + 4), q);
}
#endif
