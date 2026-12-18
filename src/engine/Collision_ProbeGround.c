/* Casts a ray 5 units down from just above the position of the entry named `key`; stores the hit
 * point (or the position) in out. Returns 1 on a hit. */

#include "nitro/fx/fx.h"
#include "game/engine.h"
#include "game/actor_record.h"
#include "game/collision_cast_state.h"

typedef struct Entry {
    char pad_0000[8];
    VecFx32 pos;
} Entry;

extern Entry *CollModel_FindEntry(void *cont, void *key);

int Collision_ProbeGround(void *cont, void *key, void *out) {
    Entry *entry = CollModel_FindEntry(cont, key);
    VecFx32 from;
    VecFx32 dir;
    struct unk_struct_Actor_GetRecord *hit;

    from.x = entry->pos.x;
    from.y = entry->pos.y + 0x1000;
    from.z = entry->pos.z;
    dir.x = 0;
    dir.y = -0x5000;
    dir.z = 0;

    hit = Collision_CastRay(cont, &from, &dir);
    if (hit != 0) {
        Vec3ScaleAddQ27(hit->distance, &dir, &from, (VecFx32 *)out);
        return 1;
    }
    *(VecFx32 *)out = entry->pos;
    return 0;
}
