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
#ifdef SDK_BUILD_LINUX
#include <stdlib.h>
#endif
#include "nitro/types.h"
#include "nitro/fs/file.h"
#include "nitro/os/common/system.h"
#include "game/engine.h"

#include "game/file_loader.h"

extern const u8 data_02041c48[128];


extern void FSi_WaitForCardThread(void);
extern int NNSi_FndFreeFromDefaultHeap(void *block);
extern int Archive_OpenSubfileByHandle(FSFile *file, u32 id);
extern char *Msg_BuildLangPath(char *name);

extern int func_02004484(void *state, void *src, int len);



static inline int Archive_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

#ifdef SDK_BUILD_LINUX
static BOOL Archive_DecodeLz(const u8 *src, u32 srcSize, u8 *dst, u32 dstSize, BOOL extended)
{
    u32 read = 4;
    u32 written = 0;
    unsigned flags = 0;
    unsigned mask = 0;

    while (written < dstSize) {
        if (read == srcSize) {
            return FALSE;
        }
        if (mask == 0) {
            flags = src[read++];
            mask = 0x80;
            if (read == srcSize) {
                return FALSE;
            }
        }

        u32 first = src[read++];
        if ((flags & mask) == 0) {
            dst[written++] = (u8)first;
        } else {
            u32 length = (first >> 4) + (extended ? 1 : 3);
            u32 distanceHigh = first & 0xf;

            if (extended && first < 0x20) {
                BOOL longLength = first >= 0x10;
                if (srcSize - read < (longLength ? 3u : 2u)) {
                    return FALSE;
                }
                length = (distanceHigh << 4) | (src[read] >> 4);
                if (longLength) {
                    length = (length << 8) | ((src[read] & 0xf) << 4) | (src[read + 1] >> 4);
                    read++;
                }
                length += longLength ? 0x111 : 0x11;
                distanceHigh = src[read++] & 0xf;
            }
            if (read == srcSize) {
                return FALSE;
            }
            u32 distance = ((distanceHigh << 8) | src[read++]) + 1;
            if (distance > written || length > dstSize - written) {
                return FALSE;
            }
            while (length-- != 0) {
                dst[written] = dst[written - distance];
                written++;
            }
        }
        mask >>= 1;
    }
    return TRUE;
}

static void *Archive_LoadCompressed(FSFile *file, GameHeap *heap)
{
    u32 srcSize = FS_GetLength(file);
    u8 *src;
    void *output = NULL;

    if (srcSize < 4 || srcSize > INT32_MAX) {
        return NULL;
    }
    src = malloc(srcSize);
    if (src == NULL) {
        return NULL;
    }
    if (FS_ReadFile(file, src, srcSize) == (s32)srcSize && (src[0] == 0x10 || src[0] == 0x11)) {
        u32 size = (u32)src[1] | ((u32)src[2] << 8) | ((u32)src[3] << 16);
        if (size != 0) {
            output = ExpHeap_AllocOrDefault(size, 0x20, heap);
            if (output != NULL && !Archive_DecodeLz(src, srcSize, output, size, src[0] == 0x11)) {
                NNSi_FndFreeFromDefaultHeap(output);
                output = NULL;
            }
        }
    }
    free(src);
    return output;
}
#endif

void *Archive_LoadFile(char *name, u32 kind)
{
    FSFile file;
    u32 size;
#ifndef SDK_BUILD_LINUX
    int status;
#endif
    int opened;
    u32 compressed;
    void *buf;
    uintptr_t source = (uintptr_t)name;
#ifndef SDK_BUILD_LINUX
    LoaderStream *stream = gFileLoader.reader;
#endif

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
#ifdef SDK_BUILD_LINUX
        if (len >= 2 && name[len - 2] == '.' && (name[len - 1] == 'z' || name[len - 1] == 'Z')) {
#else
        if (name[len - 2] == '.' && Archive_ToUpper(name[len - 1]) == 'Z') {
#endif
            compressed = 1;
        }
    }
    if (opened == 0) {
        return 0;
    }
    if (compressed != 0) {
#ifdef SDK_BUILD_LINUX
        buf = Archive_LoadCompressed(&file, gFileLoader.heap);
#else
        buf = Stream_StartUncomp(stream, &file, 0, (int *)&size, gFileLoader.heap, kind, &status);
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
            } while (func_02004484(&stream->uncomp, stream->sector[stream->useIdx],
                                   stream->readLen[stream->useIdx]) != 0);
        }
        if (size >= 0x2400) {
            DC_FlushAll();
        } else {
            DC_FlushRange(buf, size);
        }
#endif
    } else {
        size = file.prop.file.bottom - file.prop.file.top;
        buf = ExpHeap_AllocOrDefault(size, 0x20, gFileLoader.heap);
        if (buf != 0) {
            FS_ReadFile(&file, buf, size);
        }
    }
    gFileLoader.heap = 0;
    FS_CloseFile(&file);
    return buf;
}
