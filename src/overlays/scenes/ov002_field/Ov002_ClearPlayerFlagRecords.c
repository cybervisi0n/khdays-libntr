/* Clears the four player flag records. */

#include "nitro/mi/memory.h"


#include "game/ov002.h"

void Ov002_ClearPlayerFlagRecords(void) {
    MI_CpuFill8(data_ov002_0207f9a0, 0, sizeof(data_ov002_0207f9a0));
}
