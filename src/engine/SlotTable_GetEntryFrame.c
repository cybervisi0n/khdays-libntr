/* Current frame of slot entry idx's cell animation (0 for negative). */



#include "nnsys/g2d/g2d_Animation.h"

int SlotTable_GetEntryFrame(char *arg0, int arg1) {
    if (arg1 < 0) {
        return 0;
    }
    return (int)NNS_G2dGetAnimCtrlCurrentFrame((const NNSG2dAnimController *)(arg0 + 0x18 + arg1 * 0x8c));
}
