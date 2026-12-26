#pragma thumb on
/* Ov000_ReapTerminatedJobResult -- Scene 1 (boot/logo) async save-op reaper, ov000. THUMB.
 * If a background save thread (data_ov000_0205ac2c[+8]) is running and has finished
 * (OS_IsThreadTerminated), harvest its result word (thread+0x2cc), free the thread
 * object, and clear the slot. Returns the harvested result, or -1 while still busy
 * (or if no thread is pending). Polled by Ov000_PollSaveLoad. */

#include "nitro/os/common/thread.h"


#ifdef SDK_BUILD_LINUX
#include "card_transfer.h"
extern Ov000CardTransfer data_ov000_0205ac2c;
#else
extern char data_ov000_0205ac2c[];
#endif

extern void NNSi_FndFreeFromDefaultHeap(void *ptr);

#define g_saveThread (*(void **)(data_ov000_0205ac2c + 8))

int Ov000_ReapTerminatedJobResult(void) {
    int result = -1;
#ifdef SDK_BUILD_LINUX
    if (data_ov000_0205ac2c.resultReady) {
        result = data_ov000_0205ac2c.resultCode;
        data_ov000_0205ac2c.resultReady = FALSE;
    }
#else
    if (g_saveThread != 0 && OS_IsThreadTerminated(g_saveThread) != 0) {
        result = *(int *)((char *)g_saveThread + 0x2cc);
        NNSi_FndFreeFromDefaultHeap(g_saveThread);
        g_saveThread = 0;
    }
#endif
    return result;
}
