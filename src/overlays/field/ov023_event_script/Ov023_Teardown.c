/* Ov023_Teardown -- ov023 teardown. In global mode 4 only: hand the screens back
 * (GX_SetGraphicsMode), map VRAM bank 8 to the LCDC, wipe 0xa4000 bytes of it from 0x06800000, and
 * release the sound mutex. Then drop the scene request (StoreToGlobalPtr4FieldE4IfSet(0)). */

#include "nitro/gx/gx.h"
#include "nitro/gx/gx_vramcnt.h"
#include "nitro/mi/memory.h"


#include "game/engine.h"



void Ov023_Teardown(void) {
    if (LoadGlobalU16At0() == 4) {
        GX_SetGraphicsMode(1, 0, 1);
        GX_SetBankForLCDC(8);
        MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
        GX_DisableBankForLCDC();
    }
    StoreToGlobalPtr4FieldE4IfSet(0);
}
