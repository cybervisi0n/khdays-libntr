/* Ov000_RegisterLogoObjects -- register the 10 logo objects with the sub-object manager,
 * ov000. Re-adds each object (heap[0x1301+i]) to the manager @heap[0x6c] via
 * Obj_CommitAlphaBlend, then commits with Obj_CommitAllSlots. */
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "nnsys/gfd/VramTransferMan/gfd_VramTransferManager.h"

extern void *NNSi_FndGetCurrentRootHeap(void);

void Ov000_RegisterLogoObjects(void)
{
    Ov000LogoState *logo = NNSi_FndGetCurrentRootHeap();
    unsigned count = 0;
    for (unsigned i = 0; i < sizeof(logo->cells) / sizeof(*logo->cells); ++i) {
        Ov000MenuCell *cell = &logo->cells[i];
        if (!cell->visible) {
            continue;
        }
        unsigned written = NNS_G2dMakeCellToOams(logo->oam + count, 128 - count,
            NNS_G2dGetCellAnimationCurrentCell(&cell->animation), NULL,
            &cell->position, 0, FALSE);
        for (unsigned j = 0; j < written; ++j) {
            G2_SetOBJPriority(&logo->oam[count + j], 1);
        }
        count += written;
        if (cell->ticking) {
            NNS_G2dTickCellAnimation(&cell->animation, FX32_ONE);
        }
    }
    for (unsigned i = count; i < 128; ++i) {
        logo->oam[i].attr01 = 0x200;
    }
    NNS_GfdRegisterNewVramTransferTask(NNS_GFD_DST_2D_OBJ_OAM_SUB, 0,
                                     logo->oam, sizeof(logo->oam));
}
#else
extern void *NNSi_FndGetCurrentRootHeap(void);
extern void Obj_CommitAlphaBlend(void *mgr, void *obj);
extern void Obj_CommitAllSlots(void *mgr);
void Ov000_RegisterLogoObjects(void) {
    int *h = (int *)NNSi_FndGetCurrentRootHeap();
    int i;
    for (i = 0; i < 10; i++) {
        Obj_CommitAlphaBlend((void *)(h + 0x6c), ((void **)h)[0x1301 + i]);
    }
    Obj_CommitAllSlots((void *)(h + 0x6c));
}
#endif
