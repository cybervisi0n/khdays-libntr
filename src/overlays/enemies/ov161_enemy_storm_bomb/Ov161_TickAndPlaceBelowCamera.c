/* Runs the base callbacks, copies the source transform and offsets it 0.19 units toward the camera.
 */

#include "nitro/fx/fx_vec.h"


extern int Ov107_AiState_DispatchModelCallbacks();
extern int *Ov107_GetActorManager();
extern void ScaleVec3Fx12();

extern void Srt_SetTranslation();

typedef struct {
    int data[11];
} Mat;

typedef struct {
    char pad0[0x390];
    char *src;
    Mat mat;
    char pad[28];
} Obj;

void Ov161_TickAndPlaceBelowCamera(Obj *obj, int flag) {
    int tmp[3];

    Ov107_AiState_DispatchModelCallbacks(obj, flag);

    obj->mat = *(Mat *)(obj->src + 4);

    ScaleVec3Fx12(-0x300, *Ov107_GetActorManager() + 0x7c, tmp);
    VEC_Add((const VecFx32 *)((char *)&obj->mat + 16), (const VecFx32 *)tmp, (VecFx32 *)tmp);
    Srt_SetTranslation(&obj->mat, tmp);
}
