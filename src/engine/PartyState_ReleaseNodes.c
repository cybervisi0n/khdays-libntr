/* Releases the node of each of the two party records. */

#include "game/engine.h"

extern char data_0204c500;

void PartyState_ReleaseNodes(void) {
    int index = 0;
    char *ptr = &data_0204c500;
    int zero = index;

    for (; index < 2; index++) {
        if (*(int *)(ptr + 0x44) != 0) {
            DispatchByNodeKind(ptr + 0x44);
            *(int *)(ptr + 0x44) = zero;
        }
        ptr += 0x48;
    }
}
