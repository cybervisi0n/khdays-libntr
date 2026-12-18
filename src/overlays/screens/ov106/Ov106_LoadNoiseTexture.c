/* Ov106_LoadNoiseTexture -- Ov106_LoadNoiseTexture: load the noise overlay's texture into the
 * state block data_ov106_020b8b68 points at.  The resource is opened (0201ef9c, kind 0xd),
 * set up under the handler pair (0201f390 0 / 1, 02025138) and its texture block taken
 * (NNS_G3dGetTex 02017088); from the first texture and palette entries the block keeps the
 * texture image parameter plus the VRAM key of its format (+0x74, with bit 29 set), the
 * palette base (+0x78, offset plus key, halved for 16-colour palettes), the width (+0x7c) and
 * height (+0x80) fields of the extra parameter; the resource file is freed.
 * PROVENANCE: byte-identical twin of ov023's Ov023_LoadNoiseTexture (Ov023_LoadNoiseTexture), same code and
 * pool layout in the ov106 event scene; the ov023 source is the analysed one. */

#include "nnsys/g3d/binres/res_struct_accessor.h"


#include "nitro/types.h"
#include "game/engine.h"


typedef struct Ov023NoiseState {
    u8   pad_00[0x74];
    u32  nTexImageParam;      /* 0x74 */
    u32  nPlttBase;           /* 0x78 */
    u32  nWidth;              /* 0x7c */
    u32  nHeight;             /* 0x80 */
} Ov023NoiseState;

extern NNSG3dResFileHeader *Archive_LoadFile(const char *pszName, int nKind); /* open a resource file */
extern void NNSi_FndFreeFromDefaultHeap(void *pBlock);
extern Ov023NoiseState *data_ov106_020b8b68;                              /* the noise overlay state */

void Ov106_LoadNoiseTexture(const char *pszTexture)
{
    NNSG3dResFileHeader *pResource;
    NNSG3dResTex *tex;
    NNSG3dResDictTexData *texData;
    NNSG3dResDictPlttData *plttData;
    u16 texOffset;
    u16 plttOffset;
    u16 plttBase;

    pResource = Archive_LoadFile(pszTexture, 0xd);
    InstallHandlerPairByFlag(0);
    G3dRes_DefaultSetup(pResource);
    InstallHandlerPairByFlag(1);
    tex = NNS_G3dGetTex(pResource);
    texData = NNS_G3dGetTexDataByIdx(tex, 0);
    plttData = NNS_G3dGetPlttDataByIdx(tex, 0);
    plttOffset = plttData->offset;
    plttBase = (u16)tex->plttInfo.vramKey;
    if ((texData->texImageParam & 0x1c000000) != 0x14000000) {
        texOffset = tex->texInfo.vramKey;
    } else {
        texOffset = tex->tex4x4Info.vramKey;
    }
    if ((plttData->flag & 1) == 0) {
        plttOffset >>= 1;
        plttBase >>= 1;
    }
    data_ov106_020b8b68->nWidth = (u16)(texData->extraParam & 0x7ff);
    data_ov106_020b8b68->nHeight = (u16)((texData->extraParam >> 11) & 0x7ff);
    data_ov106_020b8b68->nPlttBase = (u16)(plttOffset + plttBase);
    data_ov106_020b8b68->nTexImageParam = (texData->texImageParam + texOffset) | 0x20000000;
    NNSi_FndFreeFromDefaultHeap(pResource);
}
