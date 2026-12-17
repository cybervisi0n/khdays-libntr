/* ov022: draw one projectile.
 *
 * Builds the orientation the shot is drawn with from its own direction: a yaw
 * whenever the direction has any horizontal part, then a pitch whenever it has
 * a vertical one, each concatenated onto an identity. The result goes into the
 * global orientation matrix, the camera's two targets are set from the shot's
 * scale and position, and the model is submitted.
 */

#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/mi/memory.h"
#include "nnsys/g3d/sbc.h"


#include "nitro/types.h"
#include "nitro/fx/fx.h"

struct Shot {
    u8 pad0000[0x1c];
    VecFx32 vecDir;              /* 0x001c */
    u8 pad0028[0x20];
    u8 renderObj;                /* 0x0048 */
    u8 pad0049[0x83];
    VecFx32 vecPos;              /* 0x00cc */
    VecFx32 vecScale;            /* 0x00d8 */
};

extern char data_02047428[];     /* G3D globals: the base rotation */

extern struct {
    char _p00[0xd4];
    unsigned int flags;          /* 0xd4 */
} NNS_G3dGlb;

extern void NNS_G3dGlbSetBaseScale(const VecFx32 * pScale);
extern void NNS_G3dGlbSetBaseTrans(const VecFx32 * pTrans);
extern void Gfx_ApplyBaseTransform(void);               /* apply the base transform */
           /* NNS_G3dDraw */

void Ov022_DrawShot(struct Shot *pShot)
{
    MtxFx33 mYaw;
    MtxFx33 mPitch;
    MtxFx33 mRot;
    VecFx32 vDir;

    MTX_Identity33_(&mRot);
    VEC_Normalize((const VecFx32 *)&pShot->vecDir, &vDir);
    if (vDir.x != 0 || vDir.z != 0) {
        MTX_RotY33_(&mYaw, vDir.x, vDir.z);
        MTX_Concat33(&mYaw, &mRot, &mRot);
    }
    if (vDir.y != 0) {
        if (vDir.z != 0) {
            MTX_RotX33_(&mPitch, -vDir.y, 0x1000);
        } else {
            MTX_RotX33_(&mPitch, -vDir.y, 0);
        }
        MTX_Concat33(&mPitch, &mRot, &mRot);
    }
    NNS_G3dGlbSetBaseScale(&pShot->vecScale);
    MI_Copy36B(&mRot, data_02047428);
    NNS_G3dGlb.flags &= ~0xa4;
    NNS_G3dGlbSetBaseTrans(&pShot->vecPos);
    Gfx_ApplyBaseTransform();
    NNS_G3dDraw((NNSG3dRenderObj *)&pShot->renderObj);
}
