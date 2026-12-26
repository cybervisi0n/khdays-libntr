/* Return +0x4bc4 of the ov000 global object when both it and the value are non-null, else 0. */
#ifdef SDK_BUILD_LINUX
#include "new_game_context.h"

extern Ov000NewGameHostContext *data_ov000_0205ac28;

int Ov000_GetSubSceneResult(void) {
    return data_ov000_0205ac28 != NULL ? data_ov000_0205ac28->activeMode : 0;
}
#else
extern int data_ov000_0205ac28;
int Ov000_GetSubSceneResult(void) {
    int b = data_ov000_0205ac28;
    return (b != 0 && *(int *)(b + 0x4bc4) != 0) ? *(int *)(b + 0x4bc4) : 0;
}
#endif
