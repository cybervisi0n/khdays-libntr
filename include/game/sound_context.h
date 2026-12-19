#ifndef GAME_SOUND_CONTEXT_H
#define GAME_SOUND_CONTEXT_H

#include "nitro/fx/fx.h"
#include "nnsys/snd/player.h"
#include "nnsys/snd/sndarc.h"
#include "nnsys/snd/sndarc_stream.h"

#define SND_BANK_NUM 4
#define SND_BANK_SIZE 0x1c00

typedef struct SoundNode {
    struct SoundNode *next;
    struct SoundNode *prev;
    VecFx32 position;
    u16 flags;
    u16 id;
    u32 serial;
    NNSSndHandle handle;
} SoundNode;

typedef struct SoundRequestSlot {
    u16 id;
    u8 kind;
    u8 stamp;
} SoundRequestSlot;

typedef struct SoundRequestRing {
    SoundRequestSlot slots[32];
    u16 from;
    u16 count;
    u8 tick;
} SoundRequestRing;

typedef struct SoundCommand {
    u8 type;
    u8 parameter;
    u16 duration;
} SoundCommand;

typedef struct SoundCtx {
    NNSSndArc arc;
    int prevWaveLevel;
    int waveLevel;
    int waveState;
    char mainArea[0x5e400];
    char bankArea[SND_BANK_NUM][SND_BANK_SIZE];
    char streamArea[0x4b000];
    NNSSndHeapHandle mainHeap;
    NNSSndHeapHandle bankHeap[SND_BANK_NUM];
    NNSSndHeapHandle streamHeap;
    char effectArea[0x4000];
    NNSSndHeapHandle effectHeap;
    NNSSndStrmHandle strm[2];
    NNSSndHandle seHandle;
    NNSSndHandle bgmHandle;
    VecFx32 listener;
    VecFx32 listenerRight;
    SoundNode node[16];
    SoundNode *freeNode;
    SoundNode *activeNode;
    int volumeA;
    int volumeB;
    u16 level;
    s16 curBgm;
    s16 nextBgm;
    u16 bgmFlags;
    u8 bgmState;
    u8 masterLevel;
    u8 padding[2];
    int bgmTimer;
    u8 bankState[SND_BANK_NUM];
    u8 bankRefs[SND_BANK_NUM];
    s16 bankId[SND_BANK_NUM];
    union {
        s8 idBank[0x8a];
        struct {
            s8 initialBankIds[SND_BANK_NUM];
            SoundRequestRing recentRequests;
        } requests;
    } bankMap;
    SoundCommand command;
    SoundCommand queuedCommands[4];
    u8 queueHead;
    u8 queueCount;
    u8 flagC;
    u8 enabled;
    u8 busy;
    u8 tailPadding;
} SoundCtx;

extern SoundCtx *gSoundMgr;

SoundNode *ScriptPool_AllocSlot(void);
void Sound_UpdateSpatial(SoundNode *node);

#endif
