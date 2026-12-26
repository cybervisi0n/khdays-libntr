/* FileLoader_Init -- start the file loader, MAIN. Once only (the 0x1800-byte work area is the marker):
 * allocates and clears the work area, the 0x420-byte streaming reader and the 0x460-byte reader
 * with its FSFile at +0x400, chains a pool of 32 requests (0x30 bytes each) into the free list,
 * clears the wait queue at +0x44c of the second reader, installs the two request hooks (EnqueueGfxCmd0 / EnqueueGfxCmd1), sets up the 32-slot request
 * queue and starts the loader thread (FileLoader_ThreadMain, priority 0x11, 0x240-byte stack in DTCM).
 * Returns TRUE. */

#include "game/file_loader.h"
#include "nitro/mi/memory.h"
#ifdef SDK_BUILD_LINUX
#include "game/resource_cache.h"
#endif

FileLoader gFileLoader;
extern GameHeap *gMainHeap;
extern unsigned char data_027e0350[0x240];

extern void EnqueueGfxCmd0(void);
extern void EnqueueGfxCmd1(void);
extern void FileLoader_ThreadMain(void *arg);




BOOL FileLoader_Init(void)
{
    int i;

    if (gFileLoader.work == 0) {
#ifdef SDK_BUILD_LINUX
        u32 cacheSize = RESOURCE_CACHE_CAPACITY * sizeof(ResourceSlot);
        gFileLoader.work = AllocFromExpHeapWrapper(cacheSize, gMainHeap);
        if (gFileLoader.work == NULL) {
            return FALSE;
        }
        MI_CpuFill8(gFileLoader.work, 0, cacheSize);
#else
        gFileLoader.work = AllocFromExpHeapWrapper(0x1800, gMainHeap);
        MI_CpuFill8(gFileLoader.work, 0, 0x1800);
#endif
        gFileLoader.reader = ExpHeap_AllocOrDefault(sizeof(*gFileLoader.reader), 0x20, gMainHeap);
        gFileLoader.reader2 = ExpHeap_AllocOrDefault(sizeof(*gFileLoader.reader2), 0x20, gMainHeap);
#ifdef SDK_BUILD_LINUX
        gFileLoader.reader2->request = 0;
#endif
        FS_InitFile(&gFileLoader.reader2->file);
        gFileLoader.pool = AllocFromExpHeapWrapper(32 * sizeof(*gFileLoader.pool), gMainHeap);
        for (i = 0; i < 32; i++) {
            gFileLoader.pool[i].next = (i < 31) ? &gFileLoader.pool[i + 1] : 0;
        }
        gFileLoader.freeList = gFileLoader.pool;
        gFileLoader.hookA = EnqueueGfxCmd0;
        gFileLoader.hookB = EnqueueGfxCmd1;
        OS_InitMessageQueue(&data_0204bc1c, data_0204bc3c, 32);
        OS_InitThreadQueue(&gFileLoader.reader2->idleQueue);
#ifdef SDK_BUILD_LINUX
        OS_CreateThread(&data_0204bcbc, FileLoader_ThreadMain, 0,
                        data_027e0350 + sizeof(data_027e0350), sizeof(data_027e0350), 0x11);
#else
        OS_CreateThread(&data_0204bcbc, FileLoader_ThreadMain, 0, data_027e0350, 0x240, 0x11);
#endif
        OS_WakeupThreadDirect(&data_0204bcbc);
    }
    return 1;
}
