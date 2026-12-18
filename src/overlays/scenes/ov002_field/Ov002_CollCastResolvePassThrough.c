#include "game/engine.h"
#include "game/collision_object.h"
#include "game/ov002_collision.h"
#include "nitro/fx/fx_vec.h"

extern void NNSi_FndGetCurrentRootHeap(void);

int Ov002_CollCastResolvePassThrough(int sphereCast, const struct unk_struct_Actor_GetRecord *hit,
                                   void *unusedPos, VecFx32 *unitDir, VecFx32 *disp,
                                   VecFx32 *origin, void *unusedMotion, VecFx32 *hitPos,
                                   void **passOwner)
{
    const CollisionObject *object;
    const u8 *face;
    int slot;
    int tag;
    int passed = 0;
    int distance;

    NNSi_FndGetCurrentRootHeap();
    if (hit == 0) {
        return 0;
    }

    Vec3ScaleAddQ27(hit->distance, disp, origin, hitPos);
    face = hit->face;
    for (slot = 1; slot < 3 && !passed; slot++) {
        int index = face == 0 ? 0xff : face[0x80 + slot];
        const struct unk_struct_Actor_GetRecord_entry *record = Actor_GetRecord(hit, index);

        if (record != 0) {
            for (tag = 0; tag < 4; tag++) {
                if (record->tags[tag] == 5) {
                    object = hit->object;
                    *passOwner = object == 0 ? 0 : object->owner;
                    passed = 1;
                    break;
                }
            }
        }
    }

    if (!passed) {
        return 1;
    }

    distance = VEC_Distance(origin, hitPos);
    if (*passOwner == 0) {
        distance += 0x500;
    }
    VEC_Add(origin, disp, disp);
    VEC_MultAdd(distance, unitDir, origin, origin);
    VEC_Subtract(disp, origin, disp);
    VEC_Mag(disp);
    return 0;
}
