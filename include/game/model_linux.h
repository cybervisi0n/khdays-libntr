#ifndef GAME_MODEL_LINUX_H
#define GAME_MODEL_LINUX_H

#include "game/resource_cache.h"
#include "nnsys/g3d/kernel.h"

#define MODEL_ANIMATION_TRACKS 5

typedef struct ModelAnimSet {
    u16 count[MODEL_ANIMATION_TRACKS];
    u16 mode;
    NNSG3dAnmObj **objects[MODEL_ANIMATION_TRACKS];
    NNSG3dAnmObj **storage;
    NNSFndAllocator *allocator;
} ModelAnimSet;

typedef struct ModelInst {
    u16 flags;
    s16 animId[MODEL_ANIMATION_TRACKS];
    NNSG3dAnmObj *anim[MODEL_ANIMATION_TRACKS];
    NNSG3dRenderObj renderObj;
    ResourceSlot *resList;
    NNSG3dResMdl *resMdl;
    u16 frame;
    u16 frameSpeed;
    MtxFx33 rot;
    VecFx32 trans;
    VecFx32 scale;
    VecFx32 offset;
    s16 jointId;
    s16 animSlot[MODEL_ANIMATION_TRACKS];
    int userA;
    int userB;
    ModelAnimSet animBlock;
} ModelInst;

BOOL RegisterSeqAndInit(ModelInst *model, const void *key, int texSrcFlag, int mode);
BOOL ModelInst_Init(ModelInst *model, int texSrcFlag, int fileId, int mode);
BOOL ModelAnimSet_Bind(ModelAnimSet *set, ModelInst *inst, void *file, int mode);
void ModelAnimSet_Release(ModelAnimSet *set);
void BindAnimTrack(ModelInst *model, unsigned short track, ModelAnimSet *table, short blend);
void ReleaseField74AndCleanup(ModelInst *model);

#endif
