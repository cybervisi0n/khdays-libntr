#include "nnsys/g3d/util.h"

/* Drops one reference; at zero releases the resource (HPAK group or G3D resource). Returns 1 when
 * released. */

#ifdef SDK_BUILD_LINUX
#include "game/resource_cache.h"
#include "game/resource_pack.h"

extern void ResGroup_Release(ResourcePack *pack);
int ResSlot_ReleaseResource(ResourceSlot *slot)
{
    if (slot->users == 0 || --slot->users != 0) {
        return FALSE;
    }
    if (slot->textureUsers != 0) {
        if (*(u32 *)slot->data == RESOURCE_PACK_MODEL) {
            ResGroup_Release(slot->data);
        } else {
            NNS_G3dResDefaultRelease(slot->data);
        }
        slot->textureUsers = 0;
    }
    return TRUE;
}

#else
extern int ResGroup_Release(void *p);


struct S {
    short _0;
    unsigned short x2;
    unsigned short x4;
    char _6[6];
    void *xc;
};

int ResSlot_ReleaseResource(struct S *p)
{
    p->x2 = p->x2 - 1;
    if (p->x2 == 0) {
        if (*(int *)p->xc == 0x4850414B) {
            ResGroup_Release(p->xc);
        } else {
            NNS_G3dResDefaultRelease(p->xc);
        }
        p->x4 = 0;
        return 1;
    }
    return 0;
}
#endif
