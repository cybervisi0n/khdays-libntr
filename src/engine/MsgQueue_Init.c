/* Clears the four message queue slots and installs the receive dispatcher on channel 11. */

#include "game/session.h"

void MsgQueue_Init(void)
{
    PacketCtx *p = data_0204c22c;
    int i;
    for (i = 0; i < 4; i++) {
        p->sequence[i] = 0;
    }
    StoreGlobalPtrArray4At0c(11, MsgQueue_RecvDispatch);
}
