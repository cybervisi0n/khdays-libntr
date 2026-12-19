#ifndef GAME_OBJECT_SYSTEM_H
#define GAME_OBJECT_SYSTEM_H

#include <stdint.h>
#include "game/class_descriptor.h"
#include "game/heap.h"
#include "nitro/types.h"

struct unk_struct_RunClassConstructor {
    int flags;
    struct unk_struct_RunClassConstructor *previousCurrent;
    struct unk_struct_RunClassConstructor *prev;
    struct unk_struct_RunClassConstructor *next;
    u16 classId;
    u16 groupId;
    intptr_t state;
    GameClassFn method;
    GameHeap *heap;
    void *aux;
    int auxSize;
    int field28;
};

struct unk_struct_Obj_InitSystem {
    u8 frameRateMode;
    u8 reserved[3];
    struct unk_struct_RunClassConstructor *current;
    int frameCount;
    struct unk_struct_RunClassConstructor *head;
    u8 reserved10[0x10];
};

static inline intptr_t Obj_NormalizeState(intptr_t state)
{
#ifdef SDK_64BIT
    /* Legacy callbacks with an int return type can zero-extend the two sentinels. */
    if (state == (intptr_t)UINT32_MAX) {
        return -1;
    }
    if (state == (intptr_t)(UINT32_MAX - 1)) {
        return -2;
    }
#endif
    return state;
}

extern struct unk_struct_Obj_InitSystem gObjSystem;
extern struct unk_struct_RunClassConstructor *gObjKeyBuckets[64];

struct unk_struct_RunClassConstructor *InstantiateClass(const GameClassDescriptor *desc, intptr_t arg);
struct unk_struct_RunClassConstructor *RunClassConstructor(
    struct unk_struct_RunClassConstructor *obj, const GameClassDescriptor *desc, intptr_t arg);
struct unk_struct_RunClassConstructor *Obj_GetCurrent(void);
struct unk_struct_RunClassConstructor *Obj_Destroy(struct unk_struct_RunClassConstructor *obj);
void Obj_LinkNode(struct unk_struct_RunClassConstructor *node);
void Obj_UnlinkNode(struct unk_struct_RunClassConstructor *node);
int Instance_ReleaseIfDead(struct unk_struct_RunClassConstructor *obj);

#endif
