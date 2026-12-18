/* Sets up the default 3D view for the menu: orthographic projection, unit scale, identity rotation,
 * zero translation and a camera looking down the Z axis. */

#include "nnsys/g3d/glbstate.h"
#include "nitro/fx/fx_mtx44.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/mi/memory.h"
#include "nitro/fx/fx_mtx43.h"

#include "nitro/types.h"
#include "nitro/fx/fx.h"

static inline void setProjection(int top, int bottom, int left, int right, int near, int far)
{
    MTX_OrthoW(top, bottom, left, right, near, far, 0x1000,
                  &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~0x50u;
}

void Ov008_SetupDefault3dView(void)
{
    VecFx32 base;
    VecFx32 camera;
    VecFx32 target;
    VecFx32 up;
    MtxFx33 rotation;

    setProjection(0x1800, -0x1800, 0x2000, -0x2000, 0x1000, 0x190000);
    base.x = base.y = base.z = 0x1000;
    NNS_G3dGlbSetBaseScale(&base);
    MTX_Identity33_(&rotation);
    MI_Copy36B(&rotation, &NNS_G3dGlb.prmBaseRot);
    NNS_G3dGlb.flag &= ~0xa4u;
    base.x = base.y = base.z = 0;
    NNS_G3dGlbSetBaseTrans(&base);
    up.x = up.z = target.x = target.y = target.z =
        camera.x = camera.y = 0;
    camera.z = 0xa000;
    up.y = -0x1000;
    NNS_G3dGlb.camPos = camera;
    NNS_G3dGlb.camUp = up;
    NNS_G3dGlb.camTarget = target;
    MTX_LookAt(&camera, &up, &target, (MtxFx43 *)&NNS_G3dGlb.cameraMtx);
    NNS_G3dGlb.flag &= ~0xe8u;
    NNS_G3dGlbFlushP();
}
