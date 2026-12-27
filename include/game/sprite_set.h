#ifndef GAME_SPRITE_SET_H
#define GAME_SPRITE_SET_H
#include "nitro/types.h"

typedef struct unk_struct_Res_LoadSpriteSet_chars {
    u8 pad0[0x10];
    int nCharSize;
    const u8 *pCharData;
} Ov002PageChars;
typedef struct unk_struct_Res_LoadSpriteSet_palette {
    int nFormat, n_pad;
    u32 dwSize;
    const void *pData;
} BgPlttSrc;
typedef struct unk_struct_Res_LoadSpriteSet {
    void *pScreen;
    Ov002PageChars *pChar;
    BgPlttSrc *pPalette;
#ifdef SDK_BUILD_LINUX
    Ov002PageChars characters;
    BgPlttSrc palette;
#endif
} SpriteResSet;
#endif
