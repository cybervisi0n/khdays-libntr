/* Wait for the card thread to go idle, then FS_UnloadOverlay. See LoadOverlaySync. */

#include "nitro/fs/file.h"
#include "nitro/fs/overlay.h"

extern void FSi_WaitForCardThread(int, int);


void UnloadOverlaySync(int a, int b)
{
    FSi_WaitForCardThread(a, b);
    FS_UnloadOverlay((MIProcessor)a, (FSOverlayID)b);
}
