/* Waits for the card thread, then loads the overlay image. */

#include "game/engine.h"
#include "nitro/fs/overlay.h"

extern int FSi_WaitForCardThread();


int Loader_LoadOverlayImage(int a) {
    FSi_WaitForCardThread(a);
    return FS_LoadOverlayImage((FSOverlayInfo *)(unsigned long)a);
}
