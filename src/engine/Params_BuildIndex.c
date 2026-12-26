/* Builds the packed parameter index data_0204c590 from table 0x13 (0x73 records, MsgDb_LoadDb /
 * MsgDb_FetchRecord / DispatchByNodeKind / ResSlot_Release_2): for every record present (+0x20) the width is the
 * position of the highest bit set in its +0x24 mask (4 bits, `lo`) and the start is the running sum
 * of the previous widths (12 bits, `hi`). */
#pragma thumb on

#include "nitro/types.h"
#ifndef SDK_BUILD_LINUX
#include "game/engine.h"
#else
#include "game/archive.h"
#include "nnsys/fnd/expheap.h"
#include "nitro/utest.h"
#endif

struct Params {
    unsigned short lo : 4;
    unsigned short hi : 12;
};

typedef struct {
    char pad00[0x20];
    int present;        /* 0x20 */
    u8 mask;            /* 0x24 */
} TableRec;

extern struct Params data_0204c590[];

#ifdef SDK_BUILD_LINUX
extern char gDbDbPath[];
extern void *Msg_OpenContainerAndReadHeader(const char *name, int mode);
extern void *Archive_LoadFile(const char *key, u32 mode);
extern int NNSi_FndFreeFromDefaultHeap(void *memory);

void Params_BuildIndex(void)
{
    enum { dbId = 0x13, recordCount = 0x73, recordSize = 4 };
    void *archive = Msg_OpenContainerAndReadHeader(gDbDbPath, 0xf);
    if (archive == NULL) {
        OS_Terminate();
        return;
    }
    u32 handle = ARCHIVE_HANDLE(archive, dbId);
    const u32 *table = Archive_LoadFile((const char *)(uintptr_t)handle, 0xf);
    NNSi_FndFreeFromDefaultHeap(archive);
    if (table == NULL || *table < recordCount ||
        NNS_FndGetSizeForMBlockExpHeap(table) < sizeof(*table) + recordCount * recordSize) {
        NNSi_FndFreeFromDefaultHeap((void *)table);
        OS_Terminate();
        return;
    }

    /* Db13's numeric columns contain the width mask and presence flag. */
    const u8 *record = (const u8 *)(table + 1);
    int start = 0;
    for (int i = 0; i < recordCount; ++i, record += recordSize) {
        unsigned mask = record[3] != 0 ? record[2] : 0;
        unsigned width = 0;
        for (; mask != 0; mask >>= 1) {
            ++width;
        }
        data_0204c590[i].lo = width;
        data_0204c590[i].hi = start;
        start += width;
    }
    NNSi_FndFreeFromDefaultHeap((void *)table);
}
#else
void Params_BuildIndex(void)
{
    int start;
    TableRec *rec = 0;
    int i;
    int width;

    MsgDb_LoadDb(0x13, 0xf);
    start = 0;
    for (i = 1; i < 0x74; i++) {
        MsgDb_FetchRecord(&rec, 0x13, i, 0xf);
        data_0204c590[i - 1].lo = 0;
        if (rec->present != 0) {
            u8 mask = rec->mask;
            int b;

            for (b = 0; b < 8; b++) {
                if ((1 << b) & mask) {
                    width = b + 1;
                }
            }
            data_0204c590[i - 1].lo = width;
            data_0204c590[i - 1].hi = start;
            start += width;
        }
        DispatchByNodeKind(&rec);
    }
    ResSlot_Release_2(0x13);
}
#endif
