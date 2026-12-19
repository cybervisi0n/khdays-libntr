/* Re-aim the actor: when the caller asks for it, take the delta between the
 * points at +0x14 and +0x20 and turn the orientation at +0x2c toward it, then
 * commit either way. The turn is skipped in the boot mode where data_0204be04
 * is set. */

#include "game/object_system.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"
#include "game/engine.h"


extern void Camera_CommitMatrices(void *actor);

extern unsigned char data_0204be04;

void Ov002_ReaimActor(struct unk_struct_RunClassConstructor *self, int reaim) {
    char *actor = self->aux;
    VecFx32 delta;

    if (reaim != 0) {
        VEC_Subtract((const VecFx32 *)(actor + 0x14), (const VecFx32 *)(actor + 0x20), &delta);

        if (data_0204be04 == 0) {
            SoundMgr_SetListener((VecFx32 *)(actor + 0x20), &delta, (VecFx32 *)(actor + 0x2c));
        }
    }

    Camera_CommitMatrices(actor);
}
