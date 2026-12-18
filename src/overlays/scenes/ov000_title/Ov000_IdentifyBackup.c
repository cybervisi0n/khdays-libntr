/* Tail-call CARD_IdentifyBackup with the constant 0x1001. */

#include "nitro/card/common.h"
#include "nitro/card/backup.h"


int Ov000_IdentifyBackup(void) {
    return CARD_IdentifyBackup(0x1001);
}
