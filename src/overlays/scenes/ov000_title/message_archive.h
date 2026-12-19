#ifndef OV000_MESSAGE_ARCHIVE_H
#define OV000_MESSAGE_ARCHIVE_H

#include "nitro/types.h"

typedef struct Ov000MessageArchive {
    const u32 *data;
    u32 count;
    const u8 *firstRecord;
} Ov000MessageArchive;

#endif
