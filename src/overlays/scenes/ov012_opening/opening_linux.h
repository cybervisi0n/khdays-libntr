#ifndef OV012_OPENING_LINUX_H
#define OV012_OPENING_LINUX_H

#include <stdio.h>
#include "nitro/types.h"

typedef struct unk_struct_ov012_opening {
    u16 state;
    u16 flags;
    unsigned nextFrame;
    FILE *video;
    u8 planes[256 * 160 * 3 / 2];
    u16 pixels[160][256];
} Opening;

extern Opening *data_ov012_0205cb20;
#endif
