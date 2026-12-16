/* Dash tick of the ov173 enemy (x2: ov173/174). Once the +0x48 timer passes 0x600 and a target is
 * held (+0x10): aims at the target (flat direction, scaled to both radii plus 0x1000), rotates the
 * aim around Y by a random angle in [-0xc91, 0xc91], adds the raw offset, caps the resulting
 * +0x20 velocity at 0x7800, clips it against the world (+0x7c) with a sphere cast of the actor's
 * radius and a ray cast (each hit scales the velocity by the hit's +0xc fraction), drops the
 * target and advances to Ov173_EndDash. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

struct CastHit {
    char pad00[0xc];
    int nFraction;
};

extern int RandNextScaled(int bound);


extern void ScaleVec3Fx12(int scale, const VecFx32 *v, VecFx32 *out);

extern struct CastHit *Collision_CastSphere(void *world, const VecFx32 *from, const VecFx32 *step, int radius);
extern struct CastHit *Collision_CastRayEx(void *world, const VecFx32 *from, const VecFx32 *step, void *filter);
extern void ScaleVec3Fixed27(int scale, const VecFx32 *v, VecFx32 *out);
extern void SetIndexedSlot(int *node, int slot, void *cb);
extern const short data_0203d210[];
extern void Ov173_EndDash(void);

void Ov173_DashTick(int *node)
{
    int *state = (int *)node[1];
    MtxFx33 rot;
    VecFx32 aim;
    VecFx32 dir;
    int angle;
    int idx;
    int scene;
    struct CastHit *hit;

    state[0x12] += *(int *)(*node + 0x2c);
    if (state[0x12] < 0x600) {
        return;
    }
    if (state[4] != 0) {
        angle = RandNextScaled(0x1923) - 0xc91;
        scene = *(int *)(*state + 4);
        VEC_Subtract((VecFx32 *)(state[4] + 0x74), (VecFx32 *)(*state + 0x74), &dir);
        dir.y = 0;
        VEC_Normalize(&dir, &aim);
        ScaleVec3Fx12(*(int *)(state[4] + 0x80) + *(int *)(*state + 0x80) + 0x1000, &aim, &aim);
        idx = (unsigned short)((0x28BE60DB9391LL * angle + 0x80000000000LL) >> 44);   /* FX_RAD_TO_IDX */
        MTX_RotY33_(&rot, data_0203d210[(idx >> 4) << 1], data_0203d210[((idx >> 4) << 1) + 1]);
        MTX_MultVec33(&aim, &rot, (VecFx32 *)(state + 8));
        VEC_Add((VecFx32 *)(state + 8), &dir, (VecFx32 *)(state + 8));
        {
            int mag = VEC_Mag((VecFx32 *)(state + 8));
            VEC_Normalize((VecFx32 *)(state + 8), &aim);
            if (mag > 0x7800) {
                ScaleVec3Fx12(0x7800, &aim, (VecFx32 *)(state + 8));
            }
        }
        hit = Collision_CastSphere(*(void **)(scene + 0x7c), (VecFx32 *)state[2], (VecFx32 *)(state + 8), *(int *)(*state + 0x80));
        if (hit != 0) {
            ScaleVec3Fixed27(hit->nFraction, (VecFx32 *)(state + 8), (VecFx32 *)(state + 8));
        }
        hit = Collision_CastRayEx(*(void **)(scene + 0x7c), (VecFx32 *)state[2], (VecFx32 *)(state + 8), 0);
        if (hit != 0) {
            ScaleVec3Fixed27(hit->nFraction, (VecFx32 *)(state + 8), (VecFx32 *)(state + 8));
        }
        state[4] = 0;
    }
    SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), Ov173_EndDash);
}
