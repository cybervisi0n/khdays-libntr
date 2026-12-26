/* Stores the sub-scene's halfword +0x1c. */

/* If the ov000 global object exists, store a u16 at +0x1c. */
#ifdef SDK_BUILD_LINUX
#include "new_game_context.h"

extern Ov000NewGameHostContext *data_ov000_0205ac28;

void Ov000_SetSubSceneHalf1C(short param_1) {
    if (data_ov000_0205ac28 != NULL) {
        data_ov000_0205ac28->inputMask = param_1;
    }
}
#else
extern int data_ov000_0205ac28;
void Ov000_SetSubSceneHalf1C(short param_1) {
    if (data_ov000_0205ac28 != 0) *(short *)(data_ov000_0205ac28 + 0x1c) = param_1;
}
#endif
