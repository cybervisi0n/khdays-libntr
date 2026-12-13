/* Wait for the card thread to go idle, then FS_LoadOverlay. The paired teardown is
 * UnloadOverlaySync. */


#include "game/engine.h"
#include "nitro/fs/overlay.h"

extern void FSi_WaitForCardThread(int, int);

void LoadOverlaySync(int a, int b)
{
    FSi_WaitForCardThread(a, b);
    FS_LoadOverlay((MIProcessor)a, (FSOverlayID)b);
}
