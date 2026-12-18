#ifndef KHDAYS_GFD_REGIONS_H
#define KHDAYS_GFD_REGIONS_H

#include <nitro/types.h>

/* NitroSystem keeps the corresponding frame-texture region type private. */
typedef struct {
    u32 head;
    u32 tail;
    BOOL active;
    BOOL halfSize;
    u16 index;
    u16 padding;
    u32 baseAddress;
} GameGfdFrmTexRegion;

extern GameGfdFrmTexRegion gGfdFrmTexRegions[5];

#endif
