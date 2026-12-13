/* Clears the VBlank work, installs the VBlank handler and enables the VBlank IRQ. */

#include "nitro/mi/memory.h"
#include "nitro/os/common/interrupt.h"
#include "nitro/gx/gx.h"



extern char data_027e0088[];
extern void OSi_VBlankInterruptHandler(void);

void Boot_InitVBlank(void) {
    MI_CpuFill8(data_027e0088, 0, 0x88);
    OS_SetIrqFunction(1, OSi_VBlankInterruptHandler);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
}
