/* Two-level archive lookup: take the table pointer for `member`, then the entry for `index` within
 * it, or null when the member table is absent. Ov002_LoadBackgroundSet uses members 0, 1 and 6 for
 * a background's palette, character data and screen map. */

#ifdef SDK_BUILD_LINUX
#include "game/resource_pack.h"
#endif

void *Archive_GetMember(void *pR0, int r1, int r2)
{
#ifdef SDK_BUILD_LINUX
    const ResourcePack *pack = pR0;
    if (pack == NULL || (unsigned)r1 >= RESOURCE_PACK_SECTION_COUNT) {
        return NULL;
    }
    const ResourcePackSection *section = ResourcePack_GetSection(pack, r1);
    if (section == NULL || (unsigned)r2 >= section->count) {
        return NULL;
    }
    return (u8 *)pR0 + section->offsets[r2];
#else
    int *r0 = (int *)pR0;
    int *p = ((int **)(r0 + r1))[2];
    return p ? (void *)((int **)(p + r2))[1] : 0;
#endif
}
