#ifdef SDK_BUILD_LINUX
#include "calendar.h"
int Ov004_GetResult(void) {
    return !data_ov004_02051384 || data_ov004_02051384->transitionComplete;
}
#else
/* Read the word at +0x5550 of the ov004 global object, or 1 if absent. */
extern int data_ov004_02051384;
int Ov004_GetResult(void) {
    if (data_ov004_02051384 == 0) return 1;
    return *(int *)(data_ov004_02051384 + 0x5550);
}

#endif
