/* Face-target entry: dir = target(+0x3dc)+0x74 - self+0x74 flattened (y = 0) and normalised;
 * builds the aim pose at state+0x38 from data_02042264 and atan2(dir.x, dir.z), copies it down
 * to state+0x28 and, unless the +8 flag byte is set, plays pose 0x17 and hands off to 020ceeb8. */

#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "game/enemy_common.h"
#include "game/engine.h"

struct m4 { int w[4]; };
struct S213 { char pad[0x28]; struct m4 dst; struct m4 src; };


extern void SetIndexedSlot(int self, int idx, int cb);
extern void Ov213_AiEnterSubState9(void);
extern int  data_02042264;

void Ov213_EnterFaceTarget(int *self) {
    int *state = (int *)self[1];
    VecFx32 v;

    VEC_Subtract((const VecFx32 *)(*(int *)(*state + 0x3dc) + 0x74), (const VecFx32 *)(*state + 0x74), (VecFx32 *)&v);
    v.y = 0;
    VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
    QuatFromAxisAngle((void *)(state + 0xe), &data_02042264, FX_Atan2(v.x, v.z));
    ((struct S213 *)state)->dst = ((struct S213 *)state)->src;
    if (*(unsigned char *)state[2] != 0) return;
    Ov107_PostTagUpdate((Actor *)(*state), 0x17, 0);
    SetIndexedSlot((int)self, *(signed char *)((int)self + 0x20), (int)&Ov213_AiEnterSubState9);
}
