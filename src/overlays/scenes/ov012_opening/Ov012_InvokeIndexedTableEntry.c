/* Loads the background palette of the indexed table entry; returns 1. */

#include "nitro/gx/gx_load.h"




int Ov012_InvokeIndexedTableEntry(int arg0, int arg1, int arg2) {
    int base = arg0 + (int)*(unsigned short *)(arg2 + 6) * 0xc;
    int t = ((int *)(base + 0x8000))[0x302];
    GX_LoadBGPltt((const void *)(*(int *)(t + 0xc)), 0, *(int *)(t + 8));
    return 1;
}
