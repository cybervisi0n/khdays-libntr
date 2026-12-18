/* Waits for the card ROM transfer (CARD_TryWaitRomAsync). */



#include "nitro/card/rom.h"
BOOL Ov025_CARD_TryWaitRomAsync(void) {
    return CARD_TryWaitRomAsync();
}
