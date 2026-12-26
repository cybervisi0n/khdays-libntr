


#include "nnsys/g3d/kernel.h"

#ifdef SDK_BUILD_LINUX
#include "game/model_linux.h"

void BindAnimTrack(ModelInst *model, unsigned short track, ModelAnimSet *table, short blend)
{
    if (track >= MODEL_ANIMATION_TRACKS || table->count[track] == 0 ||
        blend >= table->count[track]) {
        return;
    }
    NNSG3dAnmObj *current = model->anim[track];
    NNSG3dAnmObj *target = blend >= 0 ? table->objects[track][blend] : NULL;
    if (current == target) {
        return;
    }
    if (current != NULL) {
        NNS_G3dRenderObjRemoveAnmObj(&model->renderObj, current);
    }
    model->animId[track] = blend;
    model->anim[track] = target;
    if (target != NULL) {
        NNS_G3dRenderObjAddAnmObj(&model->renderObj, target);
        target->ratio = FX32_ONE;
        target->frame = 0;
    }
}

#else
/* pAnim: per-track animation binding state, embeds an NNSG3dRenderObj at +0x20. */
typedef struct {
    short field_00;
    short blend[5];      /* last blend code applied, per track */
    void *boundAnm[5];   /* bound NNSG3dAnmObj*, per track */
} AnimState;

/* pTable: per-track array of candidate anim objects, indexed by blend code. */
typedef struct {
    short numBlends[5];
    char pad_0a[0x10 - 0xa];
    void **blendAnms[5]; /* blendAnms[track][blendCode] -> NNSG3dAnmObj* */
} BlendTable;

void BindAnimTrack(AnimState *anim, unsigned short nTrack, BlendTable *table, short nBlend)
{
    if (table->numBlends[nTrack] == 0)
        return;

    void *cur = anim->boundAnm[nTrack];
    void *target = table->blendAnms[nTrack][nBlend];
    if (cur == target)
        return;

    if (cur != 0)
        NNS_G3dRenderObjRemoveAnmObj((NNSG3dRenderObj *)((char *)anim + 0x20), (NNSG3dAnmObj *)cur);

    anim->blend[nTrack] = nBlend;
    if (nBlend >= 0) {
        target = table->blendAnms[nTrack][nBlend];
        anim->boundAnm[nTrack] = target;
        NNS_G3dRenderObjAddAnmObj((NNSG3dRenderObj *)((char *)anim + 0x20), (NNSG3dAnmObj *)target);

        *(int *)((char *)anim->boundAnm[nTrack] + 4) = 0x1000; /* speed = FX32_ONE */
        *(int *)anim->boundAnm[nTrack] = 0;                    /* frame = 0 */
        return;
    }
    anim->boundAnm[nTrack] = 0;
}
#endif
