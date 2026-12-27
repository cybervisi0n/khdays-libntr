#ifndef GAME_OV002_H
#define GAME_OV002_H
#include "nitro/types.h"

typedef struct unk_struct_ov002_blink {
    u64 nLastTick;
    int nPhase;
    int bHoldsPanel;
    u8 *pTileData;
} Ov002BlinkState;

typedef struct unk_struct_ov002_loading {
    Ov002BlinkState *state;
    struct unk_struct_RunClassConstructor *task;
} Ov002Loading;

typedef struct unk_struct_ov002_registry {
    struct unk_struct_RunClassConstructor *task;
    char *pContext;
} Ov002SceneRef;

typedef struct unk_struct_ov002_player_flag {
    int page;
    int valueB;
    int valueA;
    int reserved;
    u16 local;
    u16 pad;
} Ov002PlayerFlag;

typedef struct unk_struct_ov002_blit {
    u32 source;
    u16 wStride;
    u8 bWidth;
    u8 bHeight;
    void *pParams;
} Ov002BlitDesc;

extern Ov002PlayerFlag data_ov002_0207f9a0[4];
extern Ov002Loading data_ov002_0207fa18;
extern Ov002SceneRef data_ov002_0207fa20;
#endif
