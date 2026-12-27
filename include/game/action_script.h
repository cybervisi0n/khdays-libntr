#ifndef GAME_ACTION_SCRIPT_H
#define GAME_ACTION_SCRIPT_H
#include "nitro/types.h"

/* Addresses in VM records are single words, even when the dispatch table
 * contains native pointers. Scripts and callbacks live in the low 4 GiB. */
typedef struct unk_struct_Script_Start_entry {
    int id, size;
    u32 base, start, ip, table;
    u32 action, arg;
    u32 callbacks[5][2];
} ScriptEntry;

typedef struct unk_struct_ScriptVm_ResolveOperand_slot {
    short kind, pad;
    int value;
} OperandSlot;

extern void *data_020425ec[21];
#endif
