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

#include "game/file_loader.h"
#ifdef SDK_BUILD_LINUX
#include <stdlib.h>
extern BOOL Archive_DecodeLz(const u8 *src, u32 srcSize, u8 *dst, u32 dstSize, BOOL extended);
#endif


extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(void *file, u32 id);
#include "nitro/fs/file.h"
#include "nitro/os/common/printf.h"
#include <string.h>
extern char *Msg_BuildLangPath(char *name);

extern int func_02004484(void *context, void *src, int len);
   /* FS_ReadFile */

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
    FSFile file;
    int done;
    int flag;
    int len;
    LoaderStream *rd = gFileLoader.reader;

    FS_InitFile(&file);
    FSi_WaitForCardThread();

    if ((u32)data & 0x80000000) {
        Archive_OpenSubfileByHandle(&file, (u32)data);
        flag = (int)Archive_SubfileIsCompressed((u32)data);
    } else {
        int nameLen = strlen((const char *)data);
        FS_OpenFile(&file, Msg_BuildLangPath((char *)data));

        flag = 0;
        if (((const char *)data)[nameLen - 2] == '.' &&
            LoadSync_ToUpper(((const char *)data)[nameLen - 1]) == 'Z') {
            flag = 1;
        }
    }

    if (flag != 0) {
#ifdef SDK_BUILD_LINUX
        u32 bytes = FS_GetLength(&file);
        u8 *input = bytes >= 4 ? malloc(bytes) : NULL;
        len = -1;
        if (input && FS_ReadFile(&file, input, bytes) == (s32)bytes &&
            (input[0] == 0x10 || input[0] == 0x11)) {
            int decoded = input[1] | (input[2] << 8) | (input[3] << 16);
            if (decoded <= size && Archive_DecodeLz(input, bytes, buffer, decoded, input[0] == 0x11))
                len = decoded;
        }
        free(input);
#else
        Stream_StartUncomp(rd, &file, buffer, &size, 0, 0, &done);
        len = size;
        if (done == 0) {
            do {
                rd->readIdx ^= 1;
                rd->useIdx ^= 1;
                FS_WaitAsync(&file);
                rd->readLen[rd->readIdx] =
                    FS_ReadFileAsync(&file, rd->sector[rd->readIdx], 0x200);
                if (rd->readLen[rd->useIdx] != 0 &&
                    rd->readLen[rd->useIdx] == -1) {
                    OS_Terminate();
                }
            } while (func_02004484(&rd->uncomp, rd->sector[rd->useIdx],
                                   rd->readLen[rd->useIdx]) != 0);
        }
        FlushLoaded(buffer, len);
#endif
    } else {
        len = file.prop.file.bottom - file.prop.file.top;
        if (len > size) {
            len = -1;
        } else {
            FS_ReadFile(&file, buffer, len);
        }
    }
    FS_CloseFile(&file);
    return len;
}
