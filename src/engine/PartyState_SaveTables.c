/* Copies the party tables into their saved copies. */

#include "nitro/mi/memory.h"

extern char data_0204c6a0[];
extern char data_0204c7a4[];
extern char data_0204c6b4[];
extern char data_0204c7b8[];
extern char data_0204c714[];
extern char data_0204c818[];

void PartyState_SaveTables(void) {
    MI_CpuCopy8(data_0204c6a0, data_0204c7a4, 0x14);
    MI_CpuCopy8(data_0204c6b4, data_0204c7b8, 0x60);
    MI_CpuCopy8(data_0204c714, data_0204c818, 0x1e);
}
