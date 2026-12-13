/* Waits for the card thread, then loads the overlay info. */

#include "game/engine.h"
#include "nitro/fs/overlay.h"

extern void FSi_WaitForCardThread(void *arg0);


int Loader_LoadOverlayInfo(void *info, int proc, int id) {
    FSi_WaitForCardThread(info);
    return FS_LoadOverlayInfo((FSOverlayInfo *)info, (MIProcessor)proc, (FSOverlayID)id);
}
