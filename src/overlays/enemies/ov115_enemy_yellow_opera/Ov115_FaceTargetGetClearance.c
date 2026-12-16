/* Distance between the two context nodes minus both radii (clamped at 0); orients the context
 * towards the target and optionally returns the delta. */

#include "nitro/fx/fx_vec.h"




extern int Mtx33_LookAt();
extern int Quat_FromMtx33();

extern const VecFx32 data_02042264;

typedef struct { int a, b, c; } Vec3;

typedef struct {
    char pad74[0x74];
    char sub[0xc];
    int v80;
} Node;

typedef struct {
    Node *n0;
    char pad4[8];
    Node *n0c;
    char padc[0x64];
    char sub[0xc];
} Inner;

typedef struct {
    int field0;
    Inner *inner;
} Obj;

int Ov115_FaceTargetGetClearance(Obj *obj, Vec3 *out)
{
    Node *na;
    Node *nb;
    Inner *inner;
    int diff;
    char localB[0x24];
    Vec3 localA;

    inner = obj->inner;
    nb = inner->n0c;
    if (nb == 0) {
        return 0;
    }
    na = inner->n0;

    VEC_Subtract((const VecFx32 *)nb->sub, (const VecFx32 *)na->sub, (VecFx32 *)&localA);
    diff = VEC_Mag((const VecFx32 *)&localA) - nb->v80 - na->v80;
    VEC_Normalize((const VecFx32 *)&localA, (VecFx32 *)&localA);
    if (diff < 0) {
        diff = 0;
    }
    Mtx33_LookAt(localB, nb->sub, na->sub, &data_02042264);
    Quat_FromMtx33(inner->sub, localB);
    if (out != 0) {
        *out = localA;
    }
    return diff;
}
