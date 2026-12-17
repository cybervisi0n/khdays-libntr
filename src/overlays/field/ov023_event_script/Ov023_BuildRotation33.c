/* Ov023_BuildRotation33 -- Ov023_BuildRotation33: build a 3x3 rotation from three u16 angles:
 * the identity concatenated (MTX_Concat33) with the X, then Y, then Z rotations
 * (MTX_RotX33_ / MTX_RotY33_ / MTX_RotZ33_ from FX_SinCosTable_), each built on a fresh
 * identity. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_trig.h"

extern const short data_0203d210[];                                 /* FX_SinCosTable_: sin, cos pairs */

void Ov023_BuildRotation33(MtxFx33 *pOut, int nAngleX, int nAngleY, int nAngleZ)
{
    MtxFx33 mtx;

    MTX_Identity33_((MtxFx33 *)pOut);
    MTX_Identity33_(&mtx);
    MTX_RotX33_(&mtx, data_0203d210[(nAngleX >> 4) * 2], data_0203d210[(nAngleX >> 4) * 2 + 1]);
    MTX_Concat33((const MtxFx33 *)pOut, &mtx, (MtxFx33 *)pOut);
    MTX_Identity33_(&mtx);
    MTX_RotY33_(&mtx, data_0203d210[(nAngleY >> 4) * 2], data_0203d210[(nAngleY >> 4) * 2 + 1]);
    MTX_Concat33((const MtxFx33 *)pOut, &mtx, (MtxFx33 *)pOut);
    MTX_Identity33_(&mtx);
    MTX_RotZ33_(&mtx, data_0203d210[(nAngleZ >> 4) * 2], data_0203d210[(nAngleZ >> 4) * 2 + 1]);
    MTX_Concat33((const MtxFx33 *)pOut, &mtx, (MtxFx33 *)pOut);
}
