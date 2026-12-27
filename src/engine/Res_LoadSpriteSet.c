/*
 * Res_LoadSpriteSet - load a 2D sprite resource set (screen / character / palette)
 * from an archive into a 3-pointer SpriteResSet.
 *
 * Opens the archive (Obj_RelocateSections), then for each of the three slots looks up an
 * archive member by kind and index -- kind 6 (NRCS screen) at scrIdx, kind 1
 * (NCGR character) at charIdx, kind 0 (PLTT palette) at pltIdx -- and decodes it
 * into the matching output pointer. A negative index, a missing member, or a
 * decoder that returns 0 leaves that pointer NULL.
 */

#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "nnsys/g2d/load/g2d_NCL_load.h"

#ifdef SDK_BUILD_LINUX
#include "game/sprite_set.h"
#include "nnsys/g2d/g2d_Load.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"

extern void *Archive_GetMember(void *archive, int section, int index);

void Res_LoadSpriteSetView(void *dst, void *archive, int screen, int character, int palette)
{
    SpriteResSet *set = dst;
    void *file = Archive_GetMember(archive, 6, screen);
    set->pScreen = NULL;
    if (file) NNS_G2dGetUnpackedScreenData(file, (NNSG2dScreenData **)&set->pScreen);

    /* Packed NCGR/NCLR offsets are 32-bit even on the host. Keep the
     * source blocks untouched and resolve their offsets in the result. */
    file = Archive_GetMember(archive, 1, character);
    const NNSG2dBinaryBlockHeader *block = file ?
        NNS_G2dFindBinaryBlock(file, NNS_G2D_BINBLK_SIG_CHARACTERDATA) : NULL;
    set->pChar = NULL;
    if (block) {
        const WIN_NNSG2dCharacterData *raw = (const void *)(block + 1);
        set->characters.nCharSize = raw->szByte;
        set->characters.pCharData = (const u8 *)raw + raw->pRawData;
        set->pChar = &set->characters;
    }
    file = Archive_GetMember(archive, 0, palette);
    block = file ? NNS_G2dFindBinaryBlock(file, NNS_G2D_BINBLK_SIG_PALETTEDATA) : NULL;
    set->pPalette = NULL;
    if (block) {
        const WIN_NNSG2dPaletteData *raw = (const void *)(block + 1);
        set->palette.nFormat = raw->fmt;
        set->palette.dwSize = raw->szByte;
        set->palette.pData = (const u8 *)raw + raw->pRawData;
        set->pPalette = &set->palette;
    }
}
/* Fixed-size records in the original scene buffers contain three DS words. */
void Res_LoadSpriteSet(void *dst, void *archive, int screen, int character, int palette)
{
    u32 *words = dst;
    SpriteResSet view;
    Res_LoadSpriteSetView(&view, archive, screen, character, palette);
    words[0] = (u32)view.pScreen;
    words[1] = view.pChar ? (u32)(view.pChar->pCharData - sizeof(WIN_NNSG2dCharacterData)) : 0;
    words[2] = view.pPalette ? (u32)((const u8 *)view.pPalette->pData - sizeof(WIN_NNSG2dPaletteData)) : 0;
}
#else
extern void Obj_RelocateSections(int *arc, int a, int b, int c);
extern int Archive_GetMember(int arc, int type, int idx);

extern int GetResourceSubBlock_CHAR2(int member, void *out);


void Res_LoadSpriteSet(void *pArg1, void *pArg2, int param_3, int param_4, int param_5)
{
    unsigned int *param_1 = (unsigned int *)pArg1;
    int *param_2 = (int *)pArg2;
    int m;

    Obj_RelocateSections(param_2, 0, param_3, param_4);
    param_1[0] = 0;
    if (param_3 >= 0 && (m = Archive_GetMember((int)param_2, 6, param_3)) != 0 && NNS_G2dGetUnpackedScreenData((void *)m, (NNSG2dScreenData **)param_1) == 0)
        param_1[0] = 0;
    param_1[1] = 0;
    if (param_4 >= 0 && (m = Archive_GetMember((int)param_2, 1, param_4)) != 0 && GetResourceSubBlock_CHAR2(m, param_1 + 1) == 0)
        param_1[1] = 0;
    param_1[2] = 0;
    if (param_5 >= 0) {
        m = Archive_GetMember((int)param_2, 0, param_5);
        if (m != 0) {
            if (NNS_G2dGetUnpackedPaletteData((void *)m, (NNSG2dPaletteData **)(param_1 + 2)) == 0)
                param_1[2] = 0;
        }
    }
}

#endif
