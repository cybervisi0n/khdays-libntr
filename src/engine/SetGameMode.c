/* Stores the byte argument into a global. */

#include "game/object_system.h"

void SetGameMode(int arg0)
{
    gObjSystem.frameRateMode = (unsigned char)arg0;
}
