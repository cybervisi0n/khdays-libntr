/* Loads a font file from the archive into the font (+8) and initialises it for UTF-16 text
 * (NNS_G2dFontInitUTF16); returns 1. */

#include "nnsys/g2d/g2d_Font.h"

extern int Archive_LoadFile();


int Font_LoadUTF16(int *font, char *name, int arg2, int arg3) {
    font[2] = Archive_LoadFile(name, 0xe, arg2, arg3);
    NNS_G2dFontInitUTF16((NNSG2dFont *)font, (void *)font[2]);
    return 1;
}
