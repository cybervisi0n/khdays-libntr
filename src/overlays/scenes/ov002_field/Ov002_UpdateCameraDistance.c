/* Advance the camera's held distance toward the selector's target and return it
 * with a fixed offset added.
 *
 * With the flag clear nothing moves. Otherwise the aim direction is compared
 * with the direction to the tracked point: a wide angle or a far point means
 * the view is clear and the held distance is pulled down by 0x80, never below
 * the selector's target. A narrow angle on a near point means the point may be
 * occluded, so up to twenty probes are taken and every failed round pushes the
 * wanted distance out by 0x200; the held distance then rises toward it by at
 * most 0x100, again clamped at the target.
 *
 * The two rate limits are nested clamp expressions rather than guarded ifs: as
 * an if with a body, mwcc predicates the load and compare instead of branching,
 * because the outer and inner tests share a condition code and merge. The loop
 * counter is declared immediately before the target so the two land in the
 * registers the ROM uses.
 */

#include "game/object_system.h"
#include "nitro/fx/fx_vec.h"


#include "game/engine.h"

extern char data_ov002_0207e764[];




extern int Ov002_IsPointOnScreen(int *pOut, const int *pVec, int nA, int nB);

int Ov002_UpdateCameraDistance(int nIndex) {
    int nProbe;
    int aAim[3];
    int aTo[3];
    int nOffset = nIndex * 0xc;
    char *nCam = (char *)Obj_GetCurrent()->aux;
    int i;
    int nTarget = *(int *)(data_ov002_0207e764 + nOffset);

    if ((*(unsigned int *)(nCam + 0x38) & 0x8000000) != 0) {
        int nLength;
        int nDot;

        VEC_Subtract((const VecFx32 *)((int *)(nCam + 0x14)), (const VecFx32 *)((int *)(nCam + 0x20)), (VecFx32 *)aAim);
        VEC_Normalize((const VecFx32 *)aAim, (VecFx32 *)aAim);
        VEC_Subtract((const VecFx32 *)((int *)(nCam + 0x8c)), (const VecFx32 *)((int *)(nCam + 0x20)), (VecFx32 *)aTo);
        nLength = VEC_Mag((const VecFx32 *)aTo);
        VEC_Normalize((const VecFx32 *)aTo,(VecFx32 *)aTo);
        nDot = VEC_DotProduct((const VecFx32 *)aAim, (const VecFx32 *)aTo);

        if (nDot > 0xa00 && nLength < 0x50000) {
            i = 0;

            do {
                if (Ov002_IsPointOnScreen(&nProbe, (int *)(nCam + 0x8c), 0, 0)
                        != 0 &&
                    Ov002_IsPointOnScreen(&nProbe, (int *)(nCam + 0x8c), 0x14,
                                        0x14) != 0) {
                    break;
                }
                i++;
                nTarget += 0x200;
            } while (i < 0x14);
        } else {
            int nCur = *(int *)(nCam + 0x98);
            int nStep = nCur - 0x80;

            nCur = (nCur < nStep)
                       ? nCur
                       : ((nStep < *(int *)(data_ov002_0207e764 + nOffset))
                              ? *(int *)(data_ov002_0207e764 + nOffset)
                              : nStep);
            *(int *)(nCam + 0x98) = nCur;
        }

        {
            int nCur = *(int *)(nCam + 0x98);

            if (nTarget - nCur > 0) {
                int nStep = nCur + 0x100;

                if (nStep <= nTarget) {
                    nTarget = *(int *)(data_ov002_0207e764 + nOffset);
                    if (nStep >= nTarget) {
                        nTarget = nStep;
                    }
                }
                *(int *)(nCam + 0x98) = nTarget;
            }
        }
        nTarget = *(int *)(nCam + 0x98);
    }
    return nTarget + 0xc00;
}
