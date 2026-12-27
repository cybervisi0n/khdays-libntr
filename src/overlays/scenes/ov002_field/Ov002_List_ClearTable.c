/* Clears the object list's 0x100-byte table. */

extern void INITi_CpuClear32_0x01ff86fc();
#include "game/ov002.h"

void Ov002_List_ClearTable(void) {
    INITi_CpuClear32_0x01ff86fc(0, data_ov002_0207fa20.pContext + 0x7c, 0x100);
}
