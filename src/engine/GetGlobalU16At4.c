/* ITCM getter: reads the u16 at offset 4 of the object pointed to by data_0204c228. */

#include "game/session.h"

unsigned short GetGlobalU16At4(void) {
    return data_0204c228->memberMask;
}
