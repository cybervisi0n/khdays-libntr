#ifndef OV000_MENU_CONTEXT_H
#define OV000_MENU_CONTEXT_H

#include "nitro/types.h"

typedef struct unk_struct_ov000_menu_context {
    int counter;
    u8 pad_0004[8];
    u8 node[0x108];
    u8 scrollBounds[0x9c];
    u8 objectManager[0x4a38];
    u8 inputSource[0x1c];
    int cells[10];
    s8 pendingPage;
    s8 page;
    s8 cursorRow[3];
    s8 altLayout;
    u8 pad_4c32[0xa];
    int layoutReady;
    u8 pad_4c40[0x13];
    u8 loadAvailable;
    int extraOptionAvailable;
    int inputReady;
    u8 pad_4c5c[8];
    long long enterTick;
} Ov000MenuContext;

#endif
