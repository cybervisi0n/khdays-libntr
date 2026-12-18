#ifndef GAME_COLLISION_OBJECT_H
#define GAME_COLLISION_OBJECT_H

#include "game/collision_cast_state.h"

typedef struct unk_struct_Coll_WalkTreeForHit CollisionObject;

typedef struct CollisionObjectVtable {
    void *slot00;
    void *slot04;
    s32 (*test08)(CollisionObject *, CollCastState *);
    s32 (*testSphere0c)(CollisionObject *, CollCastState *);
    void (*finish10)(CollisionObject *, CollCastState *, void *);
    void (*finishSphere14)(CollisionObject *, CollCastState *, void *);
} CollisionObjectVtable;

struct unk_struct_Coll_WalkTreeForHit {
    void *field00;
    CollisionObject *next04;
    u8 field08[0x14];
    CollisionObjectVtable *vtable1c;
    u16 field20;
    u16 rejectMask22;
    u32 field24;
    void *owner;
    VecFx32 position2c;
    s32 radius38;
    s32 height3c;
};

#endif
