/* Turns toward the heading, integrates and damps the velocity, resolves it against collision and
 * stores the new position; runs the move timer down. */

#include "nitro/fx/fx_vec.h"
#include "stubs.h"


extern int Angle_TurnToward();
extern int QuatFromAxisAngle();
extern int Srt_SetRotationQuat();

extern int ScaleVec3Fx12();

extern int Vec3TransformViaTempMtx();
extern void *Collision_CastSphereEx(int world, void *pos, void *dir, int radius, int flags);
extern int ScaleVec3Fixed27();

typedef struct { int a, b, c; } Vec3;

extern Vec3 data_02042264;
extern Vec3 data_02041dc8;

typedef struct {
    char pad0[0x2c];
    int f2c;
} Field0;

typedef struct {
    Field0 *field0;
    void *f4;
    char pad8[0x74];
    int f7c;
} Node;

typedef struct {
    Node *n0;
    char pad4[8];
    Vec3 *fc;
    Vec3 v10;
    char pad1c[0xc];
    Vec3 v28;
    char pad34[0xc];
    int f40;
    int f44;
    char pad48[0xc];
    int f54;
} Inner;

typedef struct {
    Field0 *field0;
    Inner *inner;
} Obj;

typedef struct {
    char pad0[8];
    int f8;
    void *fc;
} Result;

void Ov230_AiIntegrateMotion(Obj *obj)
{
    Inner *inner = obj->inner;
    int local28[4];
    Vec3 local1c;
    char local10[0xc];
    Vec3 center;
    void *node4;
    Result *res;

    local1c = inner->v10;

    inner->f40 = Angle_TurnToward(inner->f40, inner->f44,
                               obj->field0->f2c * 0xbe / 100, 0);
    QuatFromAxisAngle(local28, &data_02042264, inner->f40);
    Srt_SetRotationQuat((char *)inner->n0 + 0xa0, local28);
    VEC_Add((const VecFx32 *)&local1c, (const VecFx32 *)&inner->v28, (VecFx32 *)&local1c);
    ScaleVec3Fx12(0xb00, &inner->v28, &inner->v28);

    if ((VEC_NormalizeRet((const VecFx32 *)&inner->v28, (VecFx32 *)local10), VEC_Mag((const VecFx32 *)&inner->v28)) < 0x80) {
        inner->v28 = data_02041dc8;
    }

    node4 = inner->n0->f4;
    center.a = 0;
    center.b = 0x1800;
    center.c = 0x1000;
    Vec3TransformViaTempMtx(&center, (char *)inner->n0 + 0xa0, &center);
    VEC_Add((const VecFx32 *)&center, (const VecFx32 *)inner->fc, (VecFx32 *)&center);
    res = (Result *)Collision_CastSphereEx(*(int *)((char *)node4 + 0x7c), &center, &local1c, 0x1800, 0);
    if (res != 0 && res->f8 == 0) {
        ScaleVec3Fixed27(res->fc, &local1c, &local1c);
    }

    *(Vec3 *)((char *)inner->n0 + 0xf0) = local1c;
    inner->v10 = data_02041dc8;

    inner->f54 = inner->f54 - obj->field0->f2c;
    if (inner->f54 <= 0) {
        inner->f54 = 0;
    }
}
