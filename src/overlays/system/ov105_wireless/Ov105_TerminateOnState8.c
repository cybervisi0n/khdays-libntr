/* Ov105_TerminateOnState8 -- fatal-check the scene state, ov105. When the scene reaches
 * error state 8, logs code 9 (Ov105_WH_ChangeSysState) and terminates. */

#include "nitro/utest.h"

extern void Ov105_WH_ChangeSysState(int);

void Ov105_TerminateOnState8(char *scene) {
    if (*(unsigned short *)(scene + 2) == 8) {
        Ov105_WH_ChangeSysState(9);
        OS_Terminate();
    }
}
