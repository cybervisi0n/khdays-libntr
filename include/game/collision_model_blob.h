#ifndef GAME_COLLISION_MODEL_BLOB_H
#define GAME_COLLISION_MODEL_BLOB_H

#include "nitro/fx/fx.h"

typedef struct CollisionRegion {
    s32 centerX00;
    s32 centerZ04;
    s32 size08;
} CollisionRegion;

typedef union CollisionRelPtr {
    u32 offset;
    void *pointer;
} CollisionRelPtr;

typedef struct unk_struct_Coll_ResolveModelBlobPointers {
    u32 runtime00;
    u32 runtime04;
    u32 runtime08;
    u32 runtime0c;
    u8 data10[0x54];
    VecFx32 castOffset64;
    u8 data70[4];
    u16 flags74;
    u16 field76;
    u16 pointerCount78;
    u16 nodeCount7a;
    u16 face88Count7c;
    u16 face84Count7e;
    u16 face84Count80;
    u16 namedRecordCount82;
    CollisionRegion region84;
    u8 data90[4];
    CollisionRelPtr field94;
    CollisionRelPtr pointerTable98;
    CollisionRelPtr treeRoot9c;
    CollisionRelPtr modelDataA0;
    CollisionRelPtr faces84A4;
    CollisionRelPtr faces84A8;
    CollisionRelPtr namedRecordsAc;
} CollisionModelBlob;

#endif
