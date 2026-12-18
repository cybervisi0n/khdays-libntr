
#include "nitro/fx/fx.h"

/* The stored yaw the whole scene is drawn at, as a sine and cosine pair. */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_vec.h"

extern short data_0203e210[2];

/* The engine's sine and cosine table: entry n is at [n * 2] and [n * 2 + 1]. */
extern short data_0203d210[];


extern void func_01ff9044(MtxFx33 *pMtx, const VecFx32 *pAxis, int nSin, int nCos);
extern void ScaleVec3Fx12(int nFactor, const VecFx32 *pSrc, VecFx32 *pDst);

/* Turn a direction into a spread offset of a given length.
 *
 * The direction is flattened to the ground plane and normalised, rotated into
 * the scene's yaw frame, then tilted around that frame's own axis by the angle
 * whose index is the caller's step shifted right by four, and finally
 * normalised again and scaled out to the requested length.
 */
void Ov002_BuildSpreadOffset(const VecFx32 *pDir, int nLength, int nStep, VecFx32 *pOut)
{
    MtxFx33 mtx;
    VecFx32 vAxis;
    VecFx32 vDir;
    int nAngle;

    vDir = *pDir;
    vDir.y = 0;
    VEC_Normalize(&vDir, &vDir);

    MTX_RotY33_(&mtx, data_0203e210[0], data_0203e210[1]);
    MTX_MultVec33((const VecFx32 *)&vDir, &mtx, (VecFx32 *)&vAxis);

    nAngle = nStep >> 4;
    func_01ff9044(&mtx, &vAxis, data_0203d210[nAngle * 2], data_0203d210[nAngle * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)&vDir, &mtx, (VecFx32 *)&vDir);

    VEC_Normalize(&vDir, &vDir);
    ScaleVec3Fx12(nLength, &vDir, &vDir);

    *pOut = vDir;
}
