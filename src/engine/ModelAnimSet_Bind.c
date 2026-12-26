/* ModelAnimSet_Bind -- bind a model instance's animations, MAIN. The model file holds five animation
 * groups (archive members 0..4, counted by NitroFile_GetSection0Byte9); one default-heap block holds a pointer
 * slot per animation, handed out group by group (a group without animations gets NULL; with none
 * at all the set is cleared). Every animation is then allocated as an animation object for the
 * instance's resource model (NNS_G3dAllocAnmObj with the default allocator) and initialised
 * (NNS_G3dAnmObjInit); group 3 (texture pattern) also gets the texture set of the instance's
 * resource list. The per-group counts and `texSrc` are recorded in the set. Codegen: each loop
 * keeps its own block-scoped count `n`; one function-scope `n` swaps the third loop's n/anm registers.
 *
 * The ROM returns `texSrc`: it reloads it into r0 for the last store (`ldr r0,[sp,#4]; strh
 * r0,[fp,#0xa]`, 0x0202a378) and leaves it there, and Resource_BindFileToSlot returns that r0 as
 * its own result. The C cannot say so: declared `int` with `return texSrc;` (or any spelling of
 * it, measured) mwcc copies the value to r1 for the halfword store, 4 bytes more. */

#include "nitro/types.h"
#include <nitro/mi/memory.h>
#include <nnsys/g3d/mem.h>
#include <nnsys/g3d/kernel.h>
#include <nnsys/g3d/binres/res_struct_accessor.h>
#include <nnsys/g3d/binres/res_struct_accessor_anm.h>

#ifdef SDK_BUILD_LINUX
#include "game/model_linux.h"

extern void *Archive_GetMember(void *file, int section, int index);
extern int NitroFile_GetSection0Byte9(void *file);
extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);
extern int NNSi_FndFreeFromDefaultHeap(void *block);
extern NNSFndAllocator *NNSi_FndGetAllocatorForDefaultHeap(int index);

void ModelAnimSet_Release(ModelAnimSet *set)
{
    if (set->storage == NULL) {
        return;
    }
    for (int track = 0; track < MODEL_ANIMATION_TRACKS; ++track) {
        for (int i = 0; i < set->count[track]; ++i) {
            NNS_G3dFreeAnmObj(set->allocator, set->objects[track][i]);
        }
    }
    NNSi_FndFreeFromDefaultHeap(set->storage);
    MI_CpuFill8(set, 0, sizeof(*set));
}

BOOL ModelAnimSet_Bind(ModelAnimSet *set, ModelInst *inst, void *file, int mode)
{
    void *files[MODEL_ANIMATION_TRACKS];
    int counts[MODEL_ANIMATION_TRACKS];
    int total = 0;

    MI_CpuFill8(set, 0, sizeof(*set));
    set->mode = mode;
    for (int track = 0; track < MODEL_ANIMATION_TRACKS; ++track) {
        files[track] = Archive_GetMember(file, track, 0);
        counts[track] = NitroFile_GetSection0Byte9(files[track]);
        total += counts[track];
    }
    if (total == 0) {
        return TRUE;
    }

    set->allocator = NNSi_FndGetAllocatorForDefaultHeap(0);
    set->storage = NNSi_FndAllocFromDefaultExpHeap(total * sizeof(*set->storage));
    if (set->storage == NULL) {
        return FALSE;
    }
    NNSG3dAnmObj **next = set->storage;
    for (int track = 0; track < MODEL_ANIMATION_TRACKS; ++track) {
        if (counts[track] == 0) {
            continue;
        }
        set->objects[track] = next;
        const NNSG3dResTex *textures = track == 3
            ? NNS_G3dGetTex(Archive_GetMember(file, 7, 0)) : NULL;
        for (int i = 0; i < counts[track]; ++i) {
            void *animation = NNS_G3dGetAnmByIdx(files[track], i);
            NNSG3dAnmObj *object = animation != NULL
                ? NNS_G3dAllocAnmObj(set->allocator, animation, inst->resMdl) : NULL;
            if (object == NULL) {
                ModelAnimSet_Release(set);
                return FALSE;
            }
            NNS_G3dAnmObjInit(object, animation, inst->resMdl, textures);
            *next++ = object;
            ++set->count[track];
        }
    }
    return TRUE;
}

#else
typedef struct ModelResList {
    char pad00[0xc];
    void *texFile;                      /* +0x0c */
} ModelResList;

typedef struct ModelInst {
    char pad00[0x74];
    ModelResList *resList;              /* +0x74 */
    void *resMdl;                       /* +0x78 */
} ModelInst;

typedef struct ModelAnimSet {
    u16 count[5];                       /* +0x00 */
    u16 texSrc;                         /* +0x0a */
    int pad0c;
    void **objs[5];                     /* +0x10 */
} ModelAnimSet;

extern void *Archive_GetMember(void *file, int nMember, int nSub);
extern int NitroFile_GetSection0Byte9(void *anmSet);
extern void *NNSi_FndAllocFromDefaultExpHeap(unsigned int size);
extern void *NNSi_FndGetAllocatorForDefaultHeap(int idx);

void ModelAnimSet_Bind(ModelAnimSet *set, ModelInst *inst, void *file, int texSrc)
{
    int i;
    int total = 0;
    int j;

    for (i = 0; i < 5; i++) {
        total += NitroFile_GetSection0Byte9(Archive_GetMember(file, i, 0));
    }
    if (total > 0) {
        void **slot = NNSi_FndAllocFromDefaultExpHeap(total * 4);

        for (i = 0; i < 5; i++) {
            int n = NitroFile_GetSection0Byte9(Archive_GetMember(file, i, 0));
            if (n > 0) {
                set->objs[i] = slot;
                slot += n;
            } else {
                set->objs[i] = 0;
            }
        }
    } else {
        MI_CpuFill8(set, 0, sizeof(ModelAnimSet));
    }
    for (i = 0; i < 5; i++) {
        void *anmSet = Archive_GetMember(file, i, 0);
        int n = NitroFile_GetSection0Byte9(anmSet);

        for (j = 0; j < n; j++) {
            void *anm = NNS_G3dGetAnmByIdx(anmSet, j);

            set->objs[i][j] = NNS_G3dAllocAnmObj(NNSi_FndGetAllocatorForDefaultHeap(0), anm, inst->resMdl);
            NNS_G3dAnmObjInit(set->objs[i][j], anm, inst->resMdl,
                          i == 3 ? NNS_G3dGetTex(Archive_GetMember(inst->resList->texFile, 7, 0)) : 0);
        }
        set->count[i] = n;
    }
    set->texSrc = texSrc;
}
#endif
