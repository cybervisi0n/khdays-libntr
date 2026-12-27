/* Sends or applies the pending message according to the session mode, then clears it; returns 1
 * when there was one. */

#include "nitro/types.h"
#include "nitro/wm.h"

#include "game/msg_queue.h"

extern int Session_GetLinkMode(void);
extern u16 GetGlobalU16At4(void);
extern WMErrCode Ov105_WM_SetMPDataToPortEx(WMCallbackFunc callback, void *arg, const u16 *sendData, u16 sendDataSize, u16 destBitmap, u16 port, u16 prio);
extern void AsyncMessage_FlushHookNoOp(void);
extern void dispatchByObjTypeBits(void *data, int size);

int AsyncMessage_Flush(MsgQueueBuf *message)
{
    int result;

    if (message->writeOffset == 0) {
        return 0;
    }

    switch (Session_GetLinkMode()) {
    case 2:
        message->state = 1;
        result = Ov105_WM_SetMPDataToPortEx(AsyncMessage_OnSendDone, message,
                                    (const u16 *)message->pBuffer, message->writeOffset,
                                    (u16)(GetGlobalU16At4() & 0xfffe), 12, 0);
        if (result != 2) {
            AsyncMessage_FlushHookNoOp();
        }
        dispatchByObjTypeBits(message->pBuffer, message->writeOffset);
        break;
    case 1:
        dispatchByObjTypeBits(message->pBuffer, message->writeOffset);
        break;
    case 3:
        message->state = 1;
        result = Ov105_WM_SetMPDataToPortEx(AsyncMessage_OnSendDone, message,
                                    (const u16 *)message->pBuffer, message->writeOffset,
                                    0, 12, 0);
        if (result != 2) {
            AsyncMessage_FlushHookNoOp();
        }
        break;
    }

    message->writeOffset = 0;
    return 1;
}
