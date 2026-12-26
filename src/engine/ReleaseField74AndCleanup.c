/* Releases a model instance: frees its resource tables, releases its animation sequence (+0x74) and
 * detaches its scene node. */

#ifdef SDK_BUILD_LINUX
#include "game/model_linux.h"

void ReleaseField74AndCleanup(ModelInst *model)
{
    for (unsigned i = 0; i < MODEL_ANIMATION_TRACKS; ++i) {
        BindAnimTrack(model, i, &model->animBlock, -1);
    }
    ModelAnimSet_Release(&model->animBlock);
    if (model->resList != NULL) {
        ResSlot_ReleaseResource(model->resList);
        ResSlot_Release(model->resList);
        model->resList = NULL;
    }
}

#else
extern void FreeAllResourceTables();
extern void ResSlot_ReleaseResource();
extern void ResSlot_Release();
extern void SceneNode_Detach();

void ReleaseField74AndCleanup(void *pThis_) {
    int this_ = (int)pThis_;
    FreeAllResourceTables(this_ + 0xe0);
    if (*(int *)(this_ + 0x74) != 0) {
        ResSlot_ReleaseResource(*(int *)(this_ + 0x74));
        ResSlot_Release(*(int *)(this_ + 0x74));
    }
    *(int *)(this_ + 0x74) = 0;
    SceneNode_Detach(this_);
}
#endif
