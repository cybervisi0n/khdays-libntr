/* Loads a font file from the archive into the font (+8) and initialises it for UTF-16 text
 * (NNS_G2dFontInitUTF16); returns 1. */

#include "game/tile_text.h"

extern void *Archive_LoadFile();


int Font_LoadUTF16(FontResource *font, const char *name, int arg2, int arg3) {
    font->data = Archive_LoadFile(name, 0xe, arg2, arg3);
    NNS_G2dFontInitUTF16(&font->font, font->data);
    return 1;
}
