#include "nitro/gx/gx_load.h"

/* Loads texture image data into texture VRAM (begin/load/end). */





void Gfd_LoadTexB(void *src, unsigned offset, unsigned size) {
    GX_BeginLoadTex();
    GX_LoadTex(src, offset, size);
    GX_EndLoadTex();
}
