/* Interworking tail-call thunk to the ov023 handler. */

#include "nitro/mi/card.h"


int Ov009_CARD_TryWaitRomAsync(void) {
    return CARD_TryWaitRomAsync();
}
