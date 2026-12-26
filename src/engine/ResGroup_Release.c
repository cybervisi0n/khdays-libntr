#include "nnsys/g3d/util.h"

/* Drops a reference to an 'HPAK' resource group; at zero releases every G3D resource of its section
 * 7. */

#ifdef SDK_BUILD_LINUX
#include "game/resource_pack.h"
void ResGroup_Release(ResourcePack *pack)
{
    if (!pack->ready || pack->signature != RESOURCE_PACK_MODEL) {
        return;
    }
    const ResourcePackSection *models = ResourcePack_GetSection(pack, 7);
    if (models != NULL) {
        for (u32 i = 0; i < models->count; ++i) {
            NNS_G3dResDefaultRelease((u8 *)pack + models->offsets[i]);
        }
    }
    pack->ready = 0;
}

#else
typedef struct {
    int tag;
    int counter;
    int *sections[8];
} ResGroup;



void ResGroup_Release(ResGroup *state)
{
    int i, j;

    if (state->counter == 0) {
        return;
    }
    state->counter = state->counter - 1;
    if (state->counter == 0 && state->tag == 0x4850414b) {
        for (i = 0; i < 8; i++) {
            if (state->sections[i] != 0) {
                j = 0;
                while (j < *(unsigned int *)state->sections[i]) {
                    if (i == 7) {
                        NNS_G3dResDefaultRelease((void *)state->sections[i][j + 1]);
                    }
                    j = j + 1;
                }
            }
        }
    }
}
#endif
