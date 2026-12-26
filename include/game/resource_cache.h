#ifndef GAME_RESOURCE_CACHE_H
#define GAME_RESOURCE_CACHE_H

#include "game/heap.h"

#define RESOURCE_CACHE_CAPACITY 128

typedef struct ResourceSlot {
    u16 references;
    u16 users;
    u16 textureUsers;
    u16 mode;
    GameHeap *heap;
    void *data;
    union {
        char name[32];
        u32 handle;
    } key;
    BOOL keyIsHandle;
} ResourceSlot;

ResourceSlot *ResCache_FindSlot(const char *key);
void *ResSlot_Acquire(ResourceSlot *slot, int withTextures);
int ResSlot_Release(ResourceSlot *slot);
int ResSlot_ReleaseResource(ResourceSlot *slot);

#endif
