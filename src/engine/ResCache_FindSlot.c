/* ResCache_FindSlot = ResCache_FindSlot. Looks a resource up in the 128-entry cache table
 * (gFileLoader[2], 0x30 bytes each) by `key`: a key with bit 31 set is a numeric id compared with
 * the entries' ids (bit 31 set too), any other key is a name compared (strcmp) with the named
 * entries. Returns the entry, or else the last unused entry seen (0 when the table is full); the
 * caller takes a reference by bumping refCount. */

#ifdef SDK_BUILD_LINUX
#include <string.h>
#include "game/archive.h"
#include "game/file_loader.h"
#include "game/resource_cache.h"

ResourceSlot *ResCache_FindSlot(const char *key)
{
    ResourceSlot *entries = gFileLoader.work;
    ResourceSlot *unused = NULL;
    if (entries == NULL || key == NULL) {
        return NULL;
    }
    BOOL isHandle = Archive_IsHandle(key);

    for (int i = 0; i < RESOURCE_CACHE_CAPACITY; ++i) {
        ResourceSlot *entry = &entries[i];
        if (entry->references == 0) {
            unused = entry;
        } else if (isHandle && entry->keyIsHandle) {
            if (entry->key.handle == (u32)(uintptr_t)key) {
                return entry;
            }
        } else if (!isHandle && !entry->keyIsHandle && strcmp(entry->key.name, key) == 0) {
            return entry;
        }
    }
    return unused;
}
#else
#include "nitro/types.h"

typedef struct ResCacheEntry {
    u16 refCount;       /* 0x00: 0 = unused */
    char pad02[0xe];
    char name[0x20];    /* 0x10: or an id with bit 31 set */
} ResCacheEntry;

extern ResCacheEntry *gFileLoader[];
extern int strcmp(const char *a, const char *b);   /* strcmp */

ResCacheEntry *ResCache_FindSlot(const char *key)
{
    /* The scan cursor (current entry and its reference count) is a one-element array read through
     * an index that is always 0: its members only become registers once the index is folded,
     * which is the ROM's register assignment (same device as MsgQueue_Init). */
    struct {
        ResCacheEntry *entry;
        u16 refCount;
    } cur[1];
    int n = 0;
    int i;
    ResCacheEntry *unused;
    unsigned int keyIsId = (unsigned int)key & 0x80000000;

    unused = 0;
    cur[n].entry = gFileLoader[2];

    for (i = 0; i < 0x80; i++, cur[n].entry++) {
        cur[n].refCount = cur[n].entry->refCount;

        if (cur[n].refCount != 0) {
            unsigned int id = *(unsigned int *)cur[n].entry->name;
            unsigned int entryIsId = id & 0x80000000;

            if (keyIsId != 0 && entryIsId != 0) {
                if ((unsigned int)key == id) {
                    return cur[n].entry;
                }
            }
            if (keyIsId == 0 && entryIsId == 0) {
                if (strcmp(cur[n].entry->name, key) == 0) {
                    return cur[n].entry;
                }
            }
        }
        if (cur[n].refCount == 0) {
            unused = cur[n].entry;
        }
    }
    return unused;
}
#endif
