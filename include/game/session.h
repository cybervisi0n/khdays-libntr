#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "nitro/types.h"
#include "nitro/math/rand.h"

typedef struct unk_struct_Session_Init {
    int id;
    u16 memberMask;
    u16 packedMask;
    MATHRandContext32 rand;
    u16 selfIndex;
    u16 selfPos;
    struct unk_struct_RunClassConstructor *handleA;
    struct unk_struct_RunClassConstructor *handleB;
    u16 syncDisabled : 1;
} SessionCtx;

typedef struct unk_struct_Session_LayoutPacketSlots {
    u8 *data;
    u16 len;
    u16 size;
    int busy;
} PacketSlot;

typedef void (*PacketHandler)(u8 *, int);

typedef struct unk_struct_Session_Init_2 {
    int moviePlaying;
    PacketSlot *slot;
    int slotCount;
    PacketHandler handlers[20];
    void *scratch;
    u16 sequence[4];
    int state;
    int request;
    u8 *message;
} PacketCtx;

/* Modes 1 and 2 use two large slots and three small ones. */
#define SESSION_PACKET_BYTES (5 * sizeof(PacketSlot) + 2 * 0x3d8 + 3 * 0xc0)

extern SessionCtx *data_0204c228;
extern PacketCtx *data_0204c22c;
extern u8 data_027e07fc[SESSION_PACKET_BYTES];
void CmdPacket_Dispatch(PacketSlot *packet);
void StoreGlobalPtrArray4At0c(int index, PacketHandler value);
void MsgQueue_RecvDispatch(u8 *data, int size);

#endif
