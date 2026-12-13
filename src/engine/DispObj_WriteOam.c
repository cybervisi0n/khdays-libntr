/* DispObj_WriteOam -- write a display object's cell into OAM, MAIN. Skipped unless the object is
 * visible (bit 0 of +0x78) and both scales (+0x84/+0x88) are non-zero. A scale below 1.0 needs
 * an affine entry; a scale above 1.0 or any rotation (cos +0x7c != 1.0 or sin +0x80 != 0) needs
 * a double-size one. For affine objects the rotation is scaled for the cell layout, its inverse
 * scaled by 1/scale is registered as an OBJ affine parameter (TableAppendRecord), and the cell is
 * expanded at +0xc through NNS_G2dMakeCellToOams into a local 128-entry OAM buffer that
 * DispObj_FinishOams hands to the renderer with the parameter index. */

#include "nitro/types.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_mtx22.h"
#include "nitro/mi/memory.h"
#include "nnsys/g2d/g2d_CellAnimation.h"


struct DispObjFlags { unsigned int visible : 1; };

typedef struct DispObj {
    char pad00[0xc];
    NNSG2dFVec2 pos;                    /* +0x0c */
    char pad14[0x44 - 0x14];
    const NNSG2dCellData *pCell;        /* +0x44 */
    char pad48[0x78 - 0x48];
    struct DispObjFlags flags;          /* +0x78 */
    fx32 rotCos;                        /* +0x7c */
    fx32 rotSin;                        /* +0x80 */
    fx32 scaleX;                        /* +0x84 */
    fx32 scaleY;                        /* +0x88 */
} DispObj;


extern int TableAppendRecord(void *base, MtxFx22 *pMtx);
extern void DispObj_FinishOams(void *base, DispObj *obj, GXOamAttr *pOams, u16 numOams, int affineIndex);

void DispObj_WriteOam(void *base, DispObj *obj)
{
    BOOL bAffine = 0;
    BOOL bDouble = 0;
    fx32 sx = obj->scaleX;
    fx32 sy = obj->scaleY;
    int affineIndex;
    MtxFx22 *pMtx;
    MtxFx22 mtxSR;
    MtxFx22 mtxInv;
    GXOamAttr oams[128];

    if (!obj->flags.visible) {
        return;
    }
    if (sx == 0 || sy == 0) {
        return;
    }
    if (sx < 0x1000 || sy < 0x1000) {
        bAffine = 1;
    }
    if (sx > 0x1000 || sy > 0x1000) {
        bDouble = bAffine = 1;
    }
    if (obj->rotCos != 0x1000 || obj->rotSin != 0) {
        bDouble = bAffine = 1;
    }
    if (bAffine) {
        MTX_Rot22(&mtxSR, obj->rotSin, obj->rotCos);
        MI_CpuCopy8(&mtxSR, &mtxInv, sizeof(MtxFx22));
        MTX_ScaleApply22(&mtxSR, &mtxSR, sx, sy);
        MTX_ScaleApply22(&mtxInv, &mtxInv, FX_Inv(sx), FX_Inv(sy));
        affineIndex = TableAppendRecord(base, &mtxInv);
        pMtx = &mtxSR;
    } else {
        affineIndex = 0;
        pMtx = 0;
    }
    DispObj_FinishOams(base, obj, oams,
                  NNS_G2dMakeCellToOams(oams, 128, obj->pCell, pMtx, &obj->pos, (u16)affineIndex, bDouble),
                  affineIndex);
}
