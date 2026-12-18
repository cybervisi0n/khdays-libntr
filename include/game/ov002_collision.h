#ifndef GAME_OV002_COLLISION_H
#define GAME_OV002_COLLISION_H

#include "game/actor_record.h"
#include "nitro/fx/fx.h"

int Ov002_CollCastResolvePassThrough(int sphereCast, const struct unk_struct_Actor_GetRecord *hit,
                                   void *unusedPos, VecFx32 *unitDir, VecFx32 *disp,
                                   VecFx32 *origin, void *unusedMotion, VecFx32 *hitPos,
                                   void **passOwner);

#endif
