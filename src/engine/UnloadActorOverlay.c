/* Unloads overlay 107 (the actor framework). */

#include "nitro/types.h"
#include "game/engine.h"

typedef u32 FSOverlayID;

#define FS_OVERLAY_ID_ov107 107u

void UnloadActorOverlay(void) {
    UnloadOverlaySync(0, FS_OVERLAY_ID_ov107);
}
