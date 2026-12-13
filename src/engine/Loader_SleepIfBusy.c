/* Sleeps the loader thread while requests are pending or active; returns 1. */


#include "game/engine.h"
#include "nitro/os/common/thread.h"

extern struct { char _0[4]; char *field_4; char _8[0x34]; int field_3c; } gFileLoader;

int Loader_SleepIfBusy(void)
{
    if (gFileLoader.field_3c <= 0) {
        if (*(int *)(gFileLoader.field_4 + 0x448) == 0) goto out;
    }
    OS_SleepThread((OSThreadQueue *)(gFileLoader.field_4 + 0x4c + 0x400));
out:
    return 1;
}
