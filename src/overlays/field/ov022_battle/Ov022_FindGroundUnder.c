/* ov022: find the ground under a point.
 *
 * Casts straight down from just above the point given and reports where it
 * lands. A surface that carries state of its own is only accepted while that
 * state still belongs to a live piece; anything else is treated as no ground at
 * all. The contact point and the hit itself are both optional outputs, so a
 * caller that only wants to know whether there is ground can pass neither.
 */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "game/actor_record.h"
#include "nitro/fx/fx.h"
#include "game/engine.h"

#define CAST_FLAGS 0xf
#define CAST_RISE 0x800
#define CAST_REACH 0x8000

/* CollCastParams */
struct HitPass {
    u8 pad0000[0x158];
    void *pElement;              /* 0x0158 */
};

/* Hit */
/* Vec3ScaleAddQ27 is Vec3ScaleAddQ27; it still carries its address name. */

int Ov022_FindGroundUnder(int nSlotIndex, const VecFx32 *pvecPos,
                        VecFx32 *pvecOut, struct unk_struct_Actor_GetRecord **ppHit)
{
    VecFx32 vecOrigin;
    VecFx32 vecDir;
    VecFx32 vecHit;
    CollCastParams qry = {0};
    struct unk_struct_Actor_GetRecord *pHit;

    vecHit = *pvecPos;
    vecOrigin.x = pvecPos->x;
    vecOrigin.y = pvecPos->y + CAST_RISE;
    vecOrigin.z = pvecPos->z;
    vecDir.z = 0;
    vecDir.x = 0;
    vecDir.y = -CAST_REACH;
    qry.origin = &vecOrigin;
    qry.direction = &vecDir;
    qry.directionIsUnit = 0;
    qry.flags = CAST_FLAGS;
    qry.exclude = 0;
    pHit = EntityMgr_RayCastWithParams((u16)nSlotIndex, &qry);
    if (pHit != 0) {
        if (pHit->object != 0 && (pHit->object->owner == 0 || ((struct HitPass *)pHit->object->owner)->pElement == 0)) {
            return 0;
        }
        Vec3ScaleAddQ27(pHit->distance, &vecDir, &vecOrigin, &vecHit);
        if (pvecOut != 0) {
            *pvecOut = vecHit;
        }
        if (ppHit != 0) {
            *ppHit = pHit;
        }
        return 1;
    }
    return 0;
}
