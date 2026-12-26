/* Switches between direct texture uploads and queued texture uploads. */

#include "game/engine.h"
#include "game/file_loader.h"

void InstallHandlerPairByFlag(int arg0) {
    if (arg0 == 0) {
        gFileLoader.hookA = (void *)Gfd_LoadTexB;
        gFileLoader.hookB = (void *)Gfd_LoadTexPlttB;
    } else {
        gFileLoader.hookA = (void *)EnqueueGfxCmd0;
        gFileLoader.hookB = (void *)EnqueueGfxCmd1;
    }
}
