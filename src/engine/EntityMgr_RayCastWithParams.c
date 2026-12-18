/* Casts a ray (Collision_RunRayCast) with ready-made cast parameters against the collision of the
 * entity manager's model group `index` (8-byte records from +4). EntityMgr_RunRayCast builds the
 * parameters itself. */
#include "game/collision_cast_state.h"

extern void *GetTrackEntryBase(int index);

struct unk_struct_Actor_GetRecord *EntityMgr_RayCastWithParams(int index, const CollCastParams *params)
{
    return Collision_RunRayCast(GetTrackEntryBase(index), params);
}
