/*
 * Archive_LoadFile - load a whole card file into a fresh heap buffer.
 *
 * `name` is either a path (expanded through Msg_BuildLangPath) or, with bit 31
 * set, a packed sub-file id opened directly. A file is compressed when the
 * id says so, or when the path ends in ".z"/".Z" (folded through MSL's
 * toupper). Compressed data is streamed through the loader's two 0x200-byte
 * sectors: each turn flips both sector indices, waits for the previous read,
 * queues the next one, and decompresses the sector that just landed until
 * func_02004484 reports it is done. Uncompressed data is read straight into
 * a buffer of the file's length. Either way the pending heap override is
 * cleared, the file closed and the buffer (or 0 on an open failure) returned.
 */

#include <stdint.h>
#include "nitro/types.h"
#include "nitro/fs/file.h"
#include "nitro/os/common/system.h"
#include "game/engine.h"

typedef struct {
    u8 sector[2][0x200];
    char decompState[0x14];        /* 0x400 */
    u8 readIdx;                    /* 0x414: sector the next read lands in */
    u8 useIdx;                     /* 0x415: sector being decompressed */
    char pad416[2];
    int readLen[2];                /* 0x418: result of each sector's read */
} LoadStream;

/* Loader globals: [0] the streaming context, [5] a one-shot heap override. */
extern int *gFileLoader[];
extern const u8 data_02041c48[128];


extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(FSFile *file, u32 id);
extern char *Msg_BuildLangPath(char *name);

extern void *Stream_StartUncomp(LoadStream *stream, FSFile *file, int a, u32 *outSize,
                           int *heap, u32 kind, int *outStatus);



extern int func_02004484(void *state, void *src, int len);



static inline int Archive_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

void *Archive_LoadFile(char *name, u32 kind)
{
    FSFile file;
    u32 size;
    int status;
    int opened;
    u32 compressed;
    void *buf;
    uintptr_t source = (uintptr_t)name;
    LoadStream *stream = (LoadStream *)gFileLoader[0];

    FS_InitFile(&file);
    FSi_WaitForCardThread();
#ifdef SDK_64BIT
    /* Handles can arrive as a zero- or sign-extended 32-bit value. */
    if ((source <= UINT32_MAX || source == (uintptr_t)(intptr_t)(s32)source) &&
        (source & 0x80000000u)) {
#else
    if (source & 0x80000000u) {
#endif
        opened = Archive_OpenSubfileByHandle(&file, (u32)source);
        compressed = Archive_SubfileIsCompressed((u32)source);
    } else {
        int len = strlen(name);
        opened = FS_OpenFile(&file, Msg_BuildLangPath(name));
        compressed = 0;
        if (name[len - 2] == '.' && Archive_ToUpper(name[len - 1]) == 'Z') {
            compressed = 1;
        }
    }
    if (opened == 0) {
        return 0;
    }
    if (compressed != 0) {
        buf = Stream_StartUncomp(stream, &file, 0, &size, gFileLoader[5], kind, &status);
        if (status == 0) {
            do {
                stream->readIdx ^= 1;
                stream->useIdx ^= 1;
                FS_WaitAsync(&file);
                stream->readLen[stream->readIdx] =
                    FS_ReadFileAsync(&file, stream->sector[stream->readIdx], 0x200);
                if (stream->readLen[stream->useIdx] != 0 &&
                    stream->readLen[stream->useIdx] == -1) {
                    OS_Terminate();
                }
            } while (func_02004484(stream->decompState, stream->sector[stream->useIdx],
                                   stream->readLen[stream->useIdx]) != 0);
        }
        if (size >= 0x2400) {
            DC_FlushAll();
        } else {
            DC_FlushRange(buf, size);
        }
    } else {
        size = file.prop.file.bottom - file.prop.file.top;
        buf = ExpHeap_AllocOrDefault(size, 0x20, (GameHeap *)gFileLoader[5]);
        if (buf != 0) {
            FS_ReadFile(&file, buf, size);
        }
    }
    gFileLoader[5] = 0;
    FS_CloseFile(&file);
    return buf;
}
