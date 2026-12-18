/* Resolves a G3D texture resource's first texture and palette into the TEXIMAGE_PARAM and
 * palette-base words a menu quad draws with (4x4-compressed textures use their own VRAM key). */

#include "nnsys/g3d/binres/res_struct_accessor.h"


#include "nitro/types.h"

typedef struct Ov005TextureParams {u32 texImageParam, texPlttBase;} Ov005TextureParams;

void Ov005_ResolveTextureParams(Ov005TextureParams *params, const NNSG3dResFileHeader *resource) {
    NNSG3dResTex *tex = NNS_G3dGetTex(resource);
    NNSG3dResDictTexData *texData = NNS_G3dGetTexDataByIdx(tex, 0);
    NNSG3dResDictPlttData *plttData = NNS_G3dGetPlttDataByIdx(tex, 0);
    u32 flag;
    u16 texOffset;
    u16 plttBase;
    u32 texImageParam;
    u16 plttOffset;
    texImageParam = texData->texImageParam;
    plttBase = (u16)tex->plttInfo.vramKey;
    if ((texImageParam & 0x1c000000) != 0x14000000)
        texOffset = tex->texInfo.vramKey;
    else
        texOffset = tex->tex4x4Info.vramKey;
    flag = plttData->flag;
    plttOffset = plttData->offset;
    if ((flag & 1) == 0) {
        plttOffset >>= 1;
        plttBase >>= 1;
    }
    params->texImageParam = texImageParam + texOffset;
    params->texPlttBase = (u16)(plttOffset + plttBase);
}
