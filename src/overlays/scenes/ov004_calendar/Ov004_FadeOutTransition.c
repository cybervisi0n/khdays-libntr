/* Fades the calendar out over time and moves to the final phase. */

#include "nitro/os/common/tick.h"


#include "nitro/types.h"
extern void SetMasterBrightnessMain(int brightness);

#ifdef SDK_BUILD_LINUX
#include "calendar.h"
#else
typedef struct {
    unsigned char opaque0000[0xaf8];
    int transitionPhase;
    int opaque0afc;
    u64 lastTick;
} Ov004Context;
extern Ov004Context *data_ov004_02051384;
#endif


void Ov004_FadeOutTransition(void)
{
    u64 elapsed = OS_GetTick() - data_ov004_02051384->lastTick;
    SetMasterBrightnessMain(-(int)(elapsed / 0x6646));
    if (elapsed > 0x6646d)
        data_ov004_02051384->transitionPhase = 4;
}
