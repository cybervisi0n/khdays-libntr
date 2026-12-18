#include "nitro/mi/memory.h"

#include "game/ov008_camp_menu.h"
/* Copy 0x58 bytes from (global + 0x436) into the caller's buffer. */
#define MISSION_CONTEXT (data_ov008_02090f24.pContext)

void Ov008_CopyMissionOptionTextRows(void *param_1) {
    int g = (int)data_ov008_02090f24.pContext;
    MI_CpuCopy8((const void *)(g + 0x436), param_1, 0x58);
}
