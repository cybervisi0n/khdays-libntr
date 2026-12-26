/* Starts the save-card read of a save slot: resets the card state, records the slot and starts the
 * card thread on that slot's block (0x2018 bytes each). */

#include "game/engine.h"

#ifdef SDK_BUILD_LINUX
#include "card_transfer.h"
#else
extern void Ov000_StartCardThread(int arg0, int arg1, int arg2);
#endif

extern unsigned char data_ov000_0205ac2c[];
extern void *data_0204be14;

void Ov000_BeginCardTransfer(int slot) {
    Sleep_Block();
    data_ov000_0205ac2c[0] = 0;
    data_ov000_0205ac2c[1] = (unsigned char)slot;
    Ov000_StartCardThread((data_ov000_0205ac2c[1] << 1) * 0x2018 + 0x20,
#ifdef SDK_BUILD_LINUX
                        data_0204be14, 0x2018);
#else
                        (int)data_0204be14, 0x2018);
#endif
}
