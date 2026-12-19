/* Enqueues the upload of a text surface's tile buffer (rows times row size bytes) to its VRAM
 * destination. */

#include "game/tile_text.h"

extern int GFXi_EnqueueCommand(int type, u32 offset, const void *src, u32 size);

int Text_UploadTileBuffer(TileTextRenderer *renderer) {
    return GFXi_EnqueueCommand(renderer->mode, renderer->tileBytes * renderer->charBase,
                               renderer->pixels, renderer->size);
}
