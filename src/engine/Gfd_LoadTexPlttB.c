#include "nitro/gx/gx_load.h"

/* Loads palette data into texture palette VRAM (begin/load/end). */





void Gfd_LoadTexPlttB(void *src, unsigned offset, unsigned size) {
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(src, offset, size);
    GX_EndLoadTexPltt();
}
