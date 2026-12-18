
#include "nitro/types.h"
#include "nitro/fx/fx.h"
#include "game/engine.h"

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_vec.h"
/* data_ov002_0207ef80 and data_ov002_0207ef80_offsets are the SAME address under
 * two names, and that is required rather than cosmetic: the ROM's literal pool
 * holds 0x0207ef80 in two separate entries, and mwcc emits two only for two
 * distinct symbols.  One view flattens entry 1, the other reads the table. */


extern VecFx32 data_ov002_0207ef80[];
extern VecFx32 data_ov002_0207ef80_offsets[];
extern s16 data_0203d210[];             /* kSinCosTable */



/* Spreads one peer away from a shared place so several do not land on top of
   each other.  An nIndex of -1 means the local peer.  The slot's offset is
   rotated about Y by nAngle and added to pPlace. */
void Ov002_ScatterPlaceByIndex(const VecFx32 *pPlace, int nAngle, int nIndex,
                         VecFx32 *pOut)
{
    MtxFx33 mtx;
    VecFx32 vOffset;

    if (nIndex == -1) {
        nIndex = QueryActiveStateOrDelegate();
    }
    if (LoadGlobalU16At0() == 0x2a) {
        data_ov002_0207ef80[1].x = 0;
        data_ov002_0207ef80[1].z = 0;
    }

    vOffset = data_ov002_0207ef80_offsets[nIndex];
    MTX_Identity33_(&mtx);
    MTX_RotY33_(&mtx, data_0203d210[(nAngle >> 4) * 2],
                data_0203d210[(nAngle >> 4) * 2 + 1]);
    MTX_MultVec33((const VecFx32 *)&vOffset, &mtx, (VecFx32 *)&vOffset);
    VEC_Add(&vOffset, pPlace, pOut);
}
