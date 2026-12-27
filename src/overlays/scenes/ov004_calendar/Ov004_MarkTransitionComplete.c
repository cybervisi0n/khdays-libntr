/* Marks the calendar transition as complete. */

#ifdef SDK_BUILD_LINUX
#include "calendar.h"
#else
typedef struct {
    unsigned char opaque0000[0x5550];
    int transitionComplete;
} Ov004Context;
extern Ov004Context *data_ov004_02051384;
#endif

void Ov004_MarkTransitionComplete(void)
{
    if (!data_ov004_02051384->transitionComplete)
        data_ov004_02051384->transitionComplete = 1;
}
