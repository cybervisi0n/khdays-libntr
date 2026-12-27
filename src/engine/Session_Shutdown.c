/* Frees every session buffer and releases both service instances. */

#include "nitro/types.h"
#include "game/heap.h"

extern void Session_ShutdownHookNoOp(void);
extern void VeneerTo_Obj_Destroy(void *p);

#include "game/msg_queue.h"
extern GameHeap *gMainHeap;

void Session_Shutdown(void)
{
    MsgQueueCtx *ctx = gMsgQueue;
    int i, j;

    if (ctx != 0) {
        for (i = 0; i < ctx->count; i++) {
            for (j = 0; j < 2; j++) {
                ExpHeap_Free(ctx->entries[i].slots[j].pBuffer, gMainHeap);
            }
        }
        ExpHeap_Free(ctx->entries, gMainHeap);
        Session_ShutdownHookNoOp();
        for (i = 0; i < 2; i++) {
            VeneerTo_Obj_Destroy(ctx->classHandle[i]);
        }
    }
    gMsgQueue = 0;
}
