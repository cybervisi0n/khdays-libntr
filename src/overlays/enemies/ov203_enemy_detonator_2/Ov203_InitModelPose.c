/* Ov203_InitModelPose: ported from a matched sibling family (same shape, constants and offsets adjusted). */

#include "nitro/fx/fx_vec.h"

extern int Ov107_AiState_DispatchModelCallbacks();
extern int *Ov107_GetActorManager();
extern void ScaleVec3Fx12();

extern void Srt_SetTranslation();

typedef struct {
    int data[11];
} Mat;

typedef struct {
    char pad0[0x3d4];
    char *src;
    char padsrc[0xc];
    Mat mat;
    char pad[28];
} Obj;

void Ov203_InitModelPose(Obj *obj, int flag) {
    VecFx32 tmp;

    Ov107_AiState_DispatchModelCallbacks(obj, flag);

    obj->mat = *(Mat *)(obj->src + 4);

    ScaleVec3Fx12(-0x400, (void *)(*Ov107_GetActorManager() + 0x7c), &tmp);
    VEC_Add((const VecFx32 *)((char *)&obj->mat + 16), (const VecFx32 *)&tmp, (VecFx32 *)&tmp);
    Srt_SetTranslation(&obj->mat, &tmp);
}
