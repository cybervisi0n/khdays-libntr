/* Formats the world's path string from its index. */

#include "nitro/os/common/printf.h"



extern char gOv002StrIntFmt[];
extern char gOv002PentName[];

void Ov002_FormatWorldPath(int arg0, int arg1) {
    OS_SPrintf((char *)arg1, gOv002StrIntFmt, gOv002PentName, *(signed char *)(arg0 + 1));
}
