/* Maps all VRAM to LCDC and clears it, then clears OAM (hidden) and both palettes. */

#include "nitro/gx/gx_vramcnt.h"
#include "nitro/memorymap.h"
#include "nitro/mi/memory.h"





void Ov001_ClearVideoMemory(void) {
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)HW_LCDC_VRAM, 0xa4000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xc0, (void *)HW_OAM, 0x400);
    MIi_CpuClearFast(0xc0, (void *)HW_DB_OAM, 0x400);
    MIi_CpuClearFast(0, (void *)HW_PLTT, 0x400);
    MIi_CpuClearFast(0, (void *)HW_DB_PLTT, 0x400);
}
