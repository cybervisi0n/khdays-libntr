#ifndef GAME_COLLISION_CAST_STATE_H
#define GAME_COLLISION_CAST_STATE_H

#include "nitro/fx/fx.h"

struct CollisionFace88;
struct CollisionFace84;

typedef struct unk_struct_CollCast_Init_params {
    const VecFx32 *origin;
    const VecFx32 *direction;
    s32 radius;
    u16 directionIsUnit;
    u16 flags;
    void *exclude;
} CollCastParams;

typedef struct unk_struct_CollCast_Init {
    u32 mode00;
    struct CollisionFace88 *faces04;
    struct CollisionFace84 *faces08;
    struct CollisionFace84 *faces0c;
    VecFx32 modelStart10;
    VecFx32 direction1c;
    VecFx32 origin28;
    s32 minX34;
    s32 minZ38;
    s32 maxX3c;
    s32 maxZ40;
    VecFx32 unitDirection44;
    s32 directionLength50;
    VecFx32 modelEnd54;
    VecFx32 candidateHit60;
    s32 candidateT6c;
    const void *cachedPlane70;
    s32 radius74;
    s32 nearestHit78;
    u8 pad7c[8];
    void *exclude84;
    u16 flags88;
} CollCastState;

struct unk_struct_Actor_GetRecord;
struct unk_struct_Collision_RunRayCast_world {
    u16 flags;
    u16 count;
    void **models;
};

struct unk_struct_Actor_GetRecord *Collision_RunRayCast(
    struct unk_struct_Collision_RunRayCast_world *world, const CollCastParams *params);
struct unk_struct_Actor_GetRecord *Collision_RunSphereCast(
    struct unk_struct_Collision_RunRayCast_world *world, const CollCastParams *params);
struct unk_struct_Actor_GetRecord *Collision_CastNearest(
    struct unk_struct_Collision_RunRayCast_world *world, const CollCastParams *params);

struct unk_struct_Actor_GetRecord *EntityMgr_RayCastWithParams(int index, const CollCastParams *params);
struct unk_struct_Actor_GetRecord *EntityMgr_SphereCastWithParams(int index, const CollCastParams *params);
struct unk_struct_Actor_GetRecord *EntityMgr_CastNearestWithParams(int index, const CollCastParams *params);
struct unk_struct_Actor_GetRecord *EntityMgr_RunCastSimple(
    int index, const VecFx32 *origin, const VecFx32 *direction, void *exclude);

struct unk_struct_Actor_GetRecord *EntityMgr_RunSphereCast(
    int index, const VecFx32 *origin, const VecFx32 *direction, s32 radius, void *exclude);

struct unk_struct_Actor_GetRecord *Collision_CastRay(
    struct unk_struct_Collision_RunRayCast_world *world, const VecFx32 *origin, const VecFx32 *direction);

#endif
