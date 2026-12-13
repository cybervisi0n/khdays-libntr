/* FileLoader_LoadSync -- load a file into a caller buffer synchronously, MAIN. The file (an id with bit 31
 * set, or a path whose language placeholder Msg_BuildLangPath expands) is opened. A ".?Z" name or a
 * compressed id is decompressed straight into `buffer` through the streaming reader gFileLoader[0]:
 * Stream_StartUncomp starts it, then the two 0x200-byte halves swap, the next block is queued with
 * FS_ReadFileAsync and the finished one is fed to the uncompressor (func_02004484) until it reports
 * the end (a failed read terminates the thread); the data cache is then flushed (all of it past
 * 0x2400 bytes). Anything else is read raw when it fits in `size`. Returns the byte count, or -1
 * when the data does not fit. */

#include "nitro/types.h"
#include "game/engine.h"

typedef struct FSFile FSFile;


extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(void *file, u32 id);
#include "nitro/fs/file.h"
#include "nitro/os/common/printf.h"
#include <string.h>
extern char *Msg_BuildLangPath(char *name);

extern void *Stream_StartUncomp(char *rd, FSFile *file, void *dest, int *pSize, int **heap, int unused,
                           int *pDone);



extern int func_02004484(void *context, void *src, int len);
   /* FS_ReadFile */

extern char *gFileLoader[];
extern const unsigned char data_02041c48[128];

static inline int LoadSync_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

static inline void FlushLoaded(void *buffer, u32 size)
{
    if (size >= 0x2400) {
        DC_FlushAll();
    } else {
        DC_FlushRange(buffer, size);
    }
}

int FileLoader_LoadSync(const void *data, void *buffer, int size)
{
    u32 file[0x12];
    int done;
    int flag;
    int len;
    char *rd = gFileLoader[0];

    FS_InitFile((FSFile *)file);
    FSi_WaitForCardThread();

    if ((u32)data & 0x80000000) {
        Archive_OpenSubfileByHandle(file, (u32)data);
        flag = (int)Archive_SubfileIsCompressed((u32)data);
    } else {
        int nameLen = strlen((const char *)data);
        FS_OpenFile((FSFile *)file, Msg_BuildLangPath((char *)data));

        flag = 0;
        if (((const char *)data)[nameLen - 2] == '.' &&
            LoadSync_ToUpper(((const char *)data)[nameLen - 1]) == 'Z') {
            flag = 1;
        }
    }

    if (flag != 0) {
        Stream_StartUncomp(rd, (FSFile *)file, buffer, &size, 0, 0, &done);
        len = size;
        if (done == 0) {
            do {
                *(unsigned char *)(rd + 0x414) ^= 1;
                *(unsigned char *)(rd + 0x415) ^= 1;
                FS_WaitAsync((FSFile *)file);
                ((int *)(rd + 0x418))[*(unsigned char *)(rd + 0x414)] =
                    FS_ReadFileAsync((FSFile *)file, rd + (*(unsigned char *)(rd + 0x414) << 9), 0x200);
                if (((int *)(rd + 0x418))[*(unsigned char *)(rd + 0x415)] != 0 &&
                    ((int *)(rd + 0x418))[*(unsigned char *)(rd + 0x415)] == -1) {
                    OS_Terminate();
                }
            } while (func_02004484(rd + 0x400, rd + (*(unsigned char *)(rd + 0x415) << 9),
                                   ((int *)(rd + 0x418))[*(unsigned char *)(rd + 0x415)]) != 0);
        }
        FlushLoaded(buffer, len);
    } else {
        len = file[10] - file[9];
        if (len > size) {
            len = -1;
        } else {
            FS_ReadFile((FSFile *)file, buffer, len);
        }
    }
    FS_CloseFile((FSFile *)file);
    return len;
}
