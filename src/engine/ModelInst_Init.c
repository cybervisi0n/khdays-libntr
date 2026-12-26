/* ModelInst_Init -- set up a model instance, MAIN. Resolves the model file `fileId` through the
 * instance's resource list (+0x74, ResSlot_Acquire; with both a texture source and a file the
 * loader's texture flag is lowered around the lookup), sets the textures up from `texSrc` when
 * given (ModelArchive_DropTextureImage), takes model 0 of the file's model set as the resource model (+0x78) and
 * initialises the render object (+0x20) with it, binds the animation block (+0xe0, ModelAnimSet_Bind),
 * clears the five animation slots (ids +0x2 / +0xca, handles +0xc), and resets the transform:
 * identity rotation (+0x80), zero translation (+0xa4), unit scale (+0xb0), zero offset (+0xbc).
 * Returns TRUE. */

#include "nitro/types.h"
#include "nitro/fx/fx.h"
#include <nitro/fx/fx_mtx33.h>
#include <nnsys/g3d/binres/res_struct_accessor.h>
#include <nnsys/g3d/kernel.h>

#ifdef SDK_BUILD_LINUX
#include "game/model_linux.h"

BOOL ModelInst_Init(ModelInst *inst, int texSrcFlag, int fileId, int mode)
{
    extern void *Archive_GetMember(void *file, int section, int index);
    /* Keep the backing texture data available to libntr and bound animations. */
    (void)texSrcFlag;
    void *file = ResSlot_Acquire(inst->resList, fileId);
    if (file == NULL) {
        return FALSE;
    }

    const NNSG3dResFileHeader *resource = Archive_GetMember(file, 7, 0);
    NNSG3dResMdlSet *models = resource != NULL ? NNS_G3dGetMdlSet(resource) : NULL;
    inst->resMdl = models != NULL ? NNS_G3dGetMdlByIdx(models, 0) : NULL;
    if (inst->resMdl == NULL) {
        return FALSE;
    }
    NNS_G3dRenderObjInit(&inst->renderObj, inst->resMdl);
    if (!ModelAnimSet_Bind(&inst->animBlock, inst, file, mode)) {
        return FALSE;
    }

    for (int i = 0; i < MODEL_ANIMATION_TRACKS; ++i) {
        inst->animId[i] = -1;
        inst->animSlot[i] = -1;
        inst->anim[i] = NULL;
    }
    inst->frame = 0;
    inst->frameSpeed = 0;
    MTX_Identity33_(&inst->rot);
    inst->trans.x = inst->trans.y = inst->trans.z = 0;
    inst->scale.x = inst->scale.y = inst->scale.z = FX32_ONE;
    inst->flags = 0;
    inst->offset.x = inst->offset.y = inst->offset.z = 0;
    inst->jointId = -1;
    inst->userA = 0;
    inst->userB = 0;
    return TRUE;
}

#else
typedef struct ModelResList {
    char pad00[8];
    void *texSet;                       /* +0x08 */
} ModelResList;

typedef struct ModelInst {
    u16 flags;                          /* +0x00 */
    s16 animId[5];                      /* +0x02 */
    void *anim[5];                      /* +0x0c */
    char renderObj[0x54];               /* +0x20: NNSG3dRenderObj */
    ModelResList *resList;              /* +0x74 */
    void *resMdl;                       /* +0x78 */
    u16 frame;                          /* +0x7c */
    u16 frameSpeed;                     /* +0x7e */
    MtxFx33 rot;                        /* +0x80 */
    VecFx32 trans;                      /* +0xa4 */
    VecFx32 scale;                      /* +0xb0 */
    VecFx32 offset;                     /* +0xbc */
    s16 jointId;                        /* +0xc8 */
    s16 animSlot[5];                    /* +0xca */
    int pad0d4;
    int userA;                          /* +0xd8 */
    int userB;                          /* +0xdc */
    char animBlock[0xc];                /* +0xe0 */
    int animCount;                      /* +0xec */
} ModelInst;

extern void InstallHandlerPairByFlag(int flag);
extern void *ResSlot_Acquire(ModelResList *list, int fileId);
extern void ModelArchive_DropTextureImage(void *file, void *texSet, int texSrc);
extern void *Archive_GetMember(void *file, int nMember, int nSub);
extern void ModelAnimSet_Bind(void *animBlock, ModelInst *inst, void *file, int texSrc);

static inline void *GetResDataByIdx(const NNSG3dResDict *dict, u32 idx)
{
    if (dict != 0 && idx < dict->numEntry) {
        const NNSG3dResDictEntryHeader *hdr = (const NNSG3dResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

        return (void *)&hdr->data[idx * hdr->sizeUnit];
    }
    return 0;
}

static inline void *GetMdlByIdx(const NNSG3dResMdlSet *mdlSet, u32 idx)
{
    if (mdlSet) {
        const u32 *data = GetResDataByIdx(&mdlSet->dict, idx);

        if (data) {
            return (u8 *)mdlSet + *data;
        }
    }
    return 0;
}

BOOL ModelInst_Init(ModelInst *inst, int texSrcFlag, int fileId, int texSrc)
{
    void *file;
    int i;

    if (texSrcFlag != 0 && fileId != 0) {
        InstallHandlerPairByFlag(0);
    }
    file = ResSlot_Acquire(inst->resList, fileId);
    if (texSrcFlag != 0) {
        if (fileId != 0) {
            InstallHandlerPairByFlag(1);
        }
        ModelArchive_DropTextureImage(file, inst->resList->texSet, texSrc);
    }
    inst->resMdl = GetMdlByIdx(NNS_G3dGetMdlSet(Archive_GetMember(file, 7, 0)), 0);
    NNS_G3dRenderObjInit((NNSG3dRenderObj *)inst->renderObj, inst->resMdl);
    inst->animCount = 0;
    ModelAnimSet_Bind(inst->animBlock, inst, file, texSrc);
    for (i = 0; i < 5; i++) {
        inst->animId[i] = -1;
        inst->animSlot[i] = -1;
        inst->anim[i] = 0;
    }
    inst->frame = 0;
    inst->frameSpeed = 0;
    MTX_Identity33_(&inst->rot);
    inst->trans.x = inst->trans.y = inst->trans.z = 0;
    inst->scale.x = inst->scale.y = inst->scale.z = 0x1000;
    inst->flags = 0;
    inst->offset.x = inst->offset.y = inst->offset.z = 0;
    inst->jointId = -1;
    inst->userA = 0;
    inst->userB = 0;
    return 1;
}
#endif
