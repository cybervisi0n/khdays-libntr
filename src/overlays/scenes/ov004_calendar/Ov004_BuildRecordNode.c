/* Allocate a 0x58-byte record node, zero it, and copy ~25 fields from the source record
 * (param_1) with their native widths (several u16/u8 values widened into u32 slots, two
 * u16 reads truncated to bytes). node[4] is a bool (source field 0xc == 1). Finally parse
 * four sub-values out of param_2 via Ov004_DupWideString, threading the cursor. */

#include "nitro/mi/memory.h"


#include "game/ov008_mission_list.h"

extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);
extern short *Ov004_DupWideString(short **cursor, short *in);
unsigned int *Ov004_BuildRecordNode(const struct unk_struct_ov008_mission_list_record *record, short *param_2) {
    short *cur;
    unsigned int *n = (unsigned int *)NNSi_FndAllocFromDefaultExpHeap(0x58);
    MI_CpuFill8(n, 0, 0x58);
    *(u16 *)((char *)n + 0x00) = record->nFileNumber;
    *(u16 *)((char *)n + 0x02) = record->nMissionNumber;
    *(u16 *)((char *)n + 0x04) = record->nCategory;
    *(u16 *)((char *)n + 0x06) = record->nShownNumber;
    *(u16 *)((char *)n + 0x08) = record->nTier;
    *(u16 *)((char *)n + 0x0a) = record->nBackPayload;
    *(u8 *)((char *)n + 0x0c) = record->bSpecial;
    *(int *)((char *)n + 0x10) = (record->nHidden == 1);
    *(u8 *)((char *)n + 0x14) = record->nFlags;
    *(u8 *)((char *)n + 0x0d) = record->b15;
    *(u8 *)((char *)n + 0x15) = record->nCompletionWeight;
    *(int *)((char *)n + 0x1c) = record->nFirstDay;
    *(int *)((char *)n + 0x18) = record->nKind;
    *(u16 *)((char *)n + 0x20) = record->nTimeLimit;
    *(u16 *)((char *)n + 0x22) = record->nEnemies;
    *(u16 *)((char *)n + 0x24) = record->nInfoFlags;
    *(u8 *)((char *)n + 0x26) = (u8)record->nStatA;
    *(u8 *)((char *)n + 0x27) = (u8)record->nStatB;
    *(u8 *)((char *)n + 0x28) = record->nStatC;
    *(u16 *)((char *)n + 0x2a) = record->nStatD;
    *(u16 *)((char *)n + 0x2c) = record->nStatE;
    *(u16 *)((char *)n + 0x2e) = record->nRewardKind;
    *(int *)((char *)n + 0x30) = record->w2a;
    *(int *)((char *)n + 0x34) = record->w2c;
    *(int *)((char *)n + 0x38) = record->w2e;
    n[0xf] = (unsigned int)Ov004_DupWideString(&cur, param_2);
    n[0x10] = (unsigned int)Ov004_DupWideString(&cur, cur);
    n[0x11] = (unsigned int)Ov004_DupWideString(&cur, cur);
    n[0x12] = (unsigned int)Ov004_DupWideString(0, cur);
    return n;
}
