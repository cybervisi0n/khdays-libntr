/* Waits for the card ROM transfer (CARD_TryWaitRomAsync). Returns whether the transfer has
 * finished. */

#include "nitro/card/rom.h"

BOOL Ov008_CARD_TryWaitRomAsync(void)
{
    return CARD_TryWaitRomAsync();
}
