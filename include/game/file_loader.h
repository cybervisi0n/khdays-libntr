#ifndef GAME_FILE_LOADER_H
#define GAME_FILE_LOADER_H

#include "game/heap.h"
#include "nitro/fs/file.h"
#include "nitro/mi/uncomp_stream.h"
#include "nitro/os/common/message.h"
#include "nitro/os/common/thread.h"
#include "nnsys/snd/heap.h"

typedef struct LoaderRequest {
    struct LoaderRequest *next;
    int type;
    union {
        struct {
            FSArchive *archive;
            u32 imageTop;
            u32 imageBottom;
        } file;
        struct {
            u16 dataId;
            u16 waveId;
            NNSSndHeapHandle heap;
            u8 *pState;
        } snd;
    } u;
    MIUncompContextLZ uncomp;
    char *dest;
    int size;
} LoaderRequest;

typedef struct LoaderBlockFlags {
    u8 cur : 1;
    u8 prev : 1;
    u8 first : 1;
} LoaderBlockFlags;

typedef struct LoaderReader {
    char block[2][0x200];
    FSFile file;
    LoaderRequest *request;
    OSThreadQueue idleQueue;
    int len[2];
    LoaderBlockFlags flags;
} LoaderReader;

typedef struct LoaderStream {
    u8 sector[2][0x200];
    MIUncompContextLZ uncomp;
    u8 readIdx;
    u8 useIdx;
    int readLen[2];
} LoaderStream;

typedef struct FileLoader {
    LoaderStream *reader;
    LoaderReader *reader2;
    void *work;
    void *hookA;
    void *hookB;
    GameHeap *heap;
    LoaderRequest *freeList;
    LoaderRequest *pool;
    char reserved[0x1c];
    int hold;
} FileLoader;

extern FileLoader gFileLoader;
extern OSMessageQueue data_0204bc1c;
extern OSMessage data_0204bc3c[32];
extern OSThread data_0204bcbc;

LoaderRequest *Loader_PopFreeRequest(void);
void FileLoader_FreeRequest(LoaderRequest *request);
void *Stream_StartUncomp(LoaderStream *reader, FSFile *file, void *dest, int *size,
                         GameHeap *heap, int kind, int *done);
void *Loader_SetupLZDecompress(LoaderRequest *self, FSFile *file, void *existing, int maxSize, GameHeap *heap, int id);

#endif
