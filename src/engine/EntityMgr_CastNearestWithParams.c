/* Runs Collision_CastNearest with ready-made cast parameters against the collision of the entity
 * manager's model group `index` (8-byte records from +4). */
#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_CastNearestWithParams(int index, const CollCastParams *params)
{
    return Collision_CastNearest(GetTrackEntryBase(index), params);
}
