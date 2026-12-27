/* The send callback of AsyncMessage_Flush (WM_SetMPDataToPortEx's completion, its argument the
 * message): while the message queue exists, a message whose buffer is the one just sent is no
 * longer pending. */

#include "nitro/types.h"
#include "nitro/wm.h"

#include "game/msg_queue.h"


void AsyncMessage_OnSendDone(void *arg) {
    WMPortSendCallback *cb = (WMPortSendCallback *)arg;
    MsgQueueBuf *message;
    const u16 *sent;
    if (gMsgQueue == 0) return;
    message = (MsgQueueBuf *)cb->arg;
    sent = cb->data;
    if (message->pBuffer == (const void *)sent) message->state = 0;
}
