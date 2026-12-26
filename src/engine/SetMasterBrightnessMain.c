#include "nitro/gx/gx.h"
extern unsigned char data_027e0080;
extern unsigned char gMasterBrightness;

/* Main-engine master brightness: apply now if DISPSTAT says we are in V-blank,
 * else stash it and flag a deferred update (data_027e0080 bit 0). */
void SetMasterBrightnessMain(int brightness) {
    gMasterBrightness = (unsigned char)brightness;
    {
        volatile unsigned short *reg_dispstat = &reg_GX_DISPSTAT;
        if (*reg_dispstat & 1) {
            GX_SetMasterBrightness(brightness);
            data_027e0080 &= ~1;
        } else {
            data_027e0080 |= 1;
        }
    }
}
