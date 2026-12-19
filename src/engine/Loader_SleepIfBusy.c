/* Sleeps the loader thread while requests are pending or active; returns 1. */


#include "game/file_loader.h"

int Loader_SleepIfBusy(void)
{
    if (gFileLoader.hold <= 0) {
        if (gFileLoader.reader2->request == 0) goto out;
    }
    OS_SleepThread(&gFileLoader.reader2->idleQueue);
out:
    return 1;
}
