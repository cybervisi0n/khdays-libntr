/* Sets the flag of the local player's record. */

extern int Session_GetLocalPlayerIndex();
#include "game/ov002.h"

void Ov002_MarkLocalPlayerFlag(int arg0) {
    int r = Session_GetLocalPlayerIndex(arg0);
    data_ov002_0207f9a0[r].local = 1;
}
