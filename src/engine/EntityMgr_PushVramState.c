/* Pushes the texture VRAM manager and GFX state onto the entity manager's 16-deep stack; returns
 * the new depth. */



#include "nitro/os/common/printf.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"

extern void GFXi_SaveStateTo(void *);

typedef struct {
    unsigned char pad0[0xa1d0];
    unsigned char arr1[16][0x28];      /* offset 0xa1d0 */
    unsigned char gap1[0x450 - 0x1d0 - 16 * 0x28];
    unsigned char arr2[16][8];         /* offset 0xa450 */
    unsigned char gap2[0x4d0 - 0x450 - 16 * 8];
    unsigned char counter;             /* offset 0xa4d0 */
} S;

extern S *gEntityMgr;

unsigned char EntityMgr_PushVramState(void) {
    S *s = gEntityMgr;
    if (s->counter < 0x10) {
        NNS_GfdGetFrmTexVramState((NNSGfdFrmTexVramState *)(&s->arr1[s->counter]));
        GFXi_SaveStateTo(&s->arr2[s->counter]);
        s->counter++;
    } else {
        OS_Terminate();
    }
    return s->counter;
}
