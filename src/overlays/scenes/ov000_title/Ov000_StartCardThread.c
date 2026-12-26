/* The 0x2d0 block is an OSThread + its 0x200 stack (top at +0x2c0), followed by
 * the three call parameters the thread reads back. */

#include "card_transfer.h"

extern void *NNSi_FndAllocFromDefaultExpHeap(int size);

#ifndef SDK_BUILD_LINUX
extern void Ov000_Backup_ReadChunked(void *arg);
#endif

extern Ov000CardTransfer data_ov000_0205ac2c;

#ifdef SDK_BUILD_LINUX
#include "nitro/card/common.h"
#include "nitro/card/backup.h"
#include "nitro/mi/memory.h"

extern unsigned short data_0204be10;

void Ov000_StartCardThread(int offset, void *buffer, int size)
{
    /* libntr's host backup API reads the save file synchronously. */
    MI_CpuFill8(buffer, 0, size);
    CARD_LockBackup(data_0204be10);
    BOOL ok = CARD_ReadBackup(offset, buffer, size);
    data_ov000_0205ac2c.resultCode = ok ? 0 : CARD_GetResultCode();
    CARD_UnlockBackup(data_0204be10);
    data_ov000_0205ac2c.resultReady = TRUE;
}
#else
void Ov000_StartCardThread(int a, int b, int c) {
    data_ov000_0205ac2c.thread = NNSi_FndAllocFromDefaultExpHeap(0x2d0);
    data_ov000_0205ac2c.thread->paramA = a;
    data_ov000_0205ac2c.thread->paramC = c;
    data_ov000_0205ac2c.thread->paramB = b;
    OS_CreateThread((OSThread *)data_ov000_0205ac2c.thread, Ov000_Backup_ReadChunked,
                    data_ov000_0205ac2c.thread,
                    (char *)data_ov000_0205ac2c.thread + 0x2c0, 0x200, 0x11);
    OS_WakeupThreadDirect((OSThread *)data_ov000_0205ac2c.thread);
}
#endif
