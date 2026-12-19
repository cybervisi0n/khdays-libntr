/* Frees a tile text renderer's buffer (+0x2c); returns 1. */

#include "game/tile_text.h"

extern int NNSi_FndFreeFromDefaultHeap(void *block);

int TileTextRenderer_Destroy(void *pR0)
{
    TileTextRenderer *renderer = pR0;
    NNSi_FndFreeFromDefaultHeap(renderer->pixels);
    return 1;
}
