/* Returns the frame-rate mode (gObjSystem byte 0). main starts every frame on a V-blank and then
 * waits for one more (mode 0), two more (mode 1) or none (mode 2): 0 = 30 fps, 1 = 20 fps,
 * 2 = 60 fps. Game code scales per-frame speeds and timings by 1.5 in mode 1. */

#include "game/object_system.h"

int GetFrameRateMode(void) {
    return gObjSystem.frameRateMode;
}
