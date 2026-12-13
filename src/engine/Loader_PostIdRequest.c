/* Posts a type-2 request (id and two arguments) to the loader thread. */

#include "game/engine.h"
#include "nitro/os/common/message.h"

extern void *Loader_PopFreeRequest(void);


extern int data_0204bc1c;

typedef struct {
    char _0[4];
    int type;
    unsigned short id;
    char _a[2];
    int arg1;
    int arg2;
} Message_0201f70c;

void Loader_PostIdRequest(unsigned short id, int arg1, int arg2)
{
    Message_0201f70c *msg = Loader_PopFreeRequest();

    if (msg == 0)
        return;

    msg->type = 2;
    msg->id = id;
    msg->arg1 = arg1;
    msg->arg2 = arg2;
    OS_SendMessage((OSMessageQueue *)&data_0204bc1c, (OSMessage)msg, 1);
}
