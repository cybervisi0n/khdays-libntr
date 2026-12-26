/* Returns the word the object's indexed pointer points to, or 0 when the pointer is NULL. */

#ifdef SDK_BUILD_LINUX
#include "game/resource_pack.h"
#endif

int Obj_GetIndirectWord(int *r0, int r1)
{
#ifdef SDK_BUILD_LINUX
    if (r0 == NULL || (unsigned)r1 >= RESOURCE_PACK_SECTION_COUNT) {
        return 0;
    }
    const ResourcePackSection *section = ResourcePack_GetSection((const ResourcePack *)r0, r1);
    return section != NULL ? section->count : 0;
#else
    int *p = ((int **)(r0 + r1))[2];
    if (p != 0)
        return *p;
    return 0;
#endif
}
