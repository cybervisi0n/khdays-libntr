#ifndef GAME_MSG_QUEUE_H
#define GAME_MSG_QUEUE_H

#include "nitro/types.h"

typedef struct unk_struct_MsgQueue_Init_2_buf {
    int state;
    u8 *pBuffer;
    u16 writeOffset;
    u16 pad;
} MsgQueueBuf;

typedef struct unk_struct_MsgQueue_Init_2_entry {
    MsgQueueBuf slots[2];
    MsgQueueBuf *pActive;
    unsigned int activeIndex;
} MsgQueueEntry;

typedef struct unk_struct_MsgQueue_Post_slot {
    u16 handle;
    u16 size;
    u8 type;
    u8 flags;
} MsgSlot;

typedef struct unk_struct_MsgQueue_Post_state {
    u8 state:2, lpi:3, top:3;
    u8 peer;
    u16 handle;
    u8 payload[0x30];
} MsgState;

typedef struct unk_struct_MsgQueue_Post {
    unsigned int freeMask;
    MsgSlot slots[32];
    MsgState states[32];
    u16 seq;
} MsgCtx;

typedef struct unk_struct_MsgQueue_Init_2 {
    int moviePlaying;
    MsgQueueEntry *entries;
    int count;
    MsgCtx pool;
    u8 reserved754[4];
    struct unk_struct_RunClassConstructor *classHandle[2];
} MsgQueueCtx;

extern MsgQueueCtx *gMsgQueue;
int Node_FlipDoubleBuffer(MsgQueueEntry *entry);
int AsyncMessage_Flush(MsgQueueBuf *message);
void AsyncMessage_OnSendDone(void *arg);

#endif
