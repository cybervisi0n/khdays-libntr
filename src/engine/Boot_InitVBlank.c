/* Clears the VBlank work, installs the VBlank handler and enables the VBlank IRQ. */

#include "nitro/mi/memory.h"
#include "nitro/os/common/interrupt.h"
#include "nitro/gx/gx.h"



extern void VBlank_ResetState(void);
extern void OSi_VBlankInterruptHandler(void);

void Boot_InitVBlank(void) {
    VBlank_ResetState();
    OS_SetIrqFunction(1, OSi_VBlankInterruptHandler);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
}
