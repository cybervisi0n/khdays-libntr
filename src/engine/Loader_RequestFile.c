/* Queues a file load: takes a free request, opens the file (a packed-archive handle or a path in
 * the current language), sets up LZ decompression for compressed files or allocates the buffer
 * otherwise, and posts the request to the loader thread; returns the destination buffer. */

#include "nitro/types.h"
#include "game/engine.h"
#include "game/file_loader.h"
#include "nitro/fs/file.h"
#include "nitro/os/common/message.h"


extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(void *file, u32 id);
extern char *Msg_BuildLangPath(char *name);



extern const unsigned char data_02041c48[128];

static inline int Loader_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

void *Loader_RequestFile(const void *data, int id)
{
    FSFile file;
    LoaderRequest *self;
    int flag;

    self = Loader_PopFreeRequest();
    if (self == 0) {
        return 0;
    }

    FS_InitFile(&file);
    FSi_WaitForCardThread();

    if ((u32)data & 0x80000000) {
        Archive_OpenSubfileByHandle(&file, (u32)data);
        flag = (int)Archive_SubfileIsCompressed((u32)data);
    } else {
        int len = strlen((const char *)data);
        FS_OpenFile(&file, Msg_BuildLangPath((char *)data));

        flag = 0;
        if (((const char *)data)[len - 2] == '.' &&
            Loader_ToUpper(((const char *)data)[len - 1]) == 'Z') {
            flag = 1;
        }
    }

    self->u.file.archive = file.arc;
    self->u.file.imageTop = file.prop.file.top;
    self->u.file.imageBottom = file.prop.file.bottom;

    if (flag != 0) {
        Loader_SetupLZDecompress(self, &file, 0, 0, gFileLoader.heap, id);
        self->type = 1;
    } else {
        self->size = self->u.file.imageBottom - self->u.file.imageTop;
        self->dest = ExpHeap_AllocOrDefault(self->size, 0x20, gFileLoader.heap);
        self->type = 0;
    }

    gFileLoader.heap = 0;
    FS_CloseFile(&file);
    OS_SendMessage(&data_0204bc1c, (OSMessage)self, 1);
    return self->dest;
}
