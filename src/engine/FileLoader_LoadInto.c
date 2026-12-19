/* FileLoader_LoadInto -- load a file into a caller buffer through the loader thread, MAIN. Twin of
 * Loader_RequestFile for a fixed destination: the file (an id with bit 31 set, or a path whose
 * language placeholder Msg_BuildLangPath expands) is opened; a ".?Z" name or a compressed id is
 * decompressed into `buffer` (Loader_SetupLZDecompress, failing if it exceeds `maxSize`), anything else is
 * read raw when it fits. On success the request goes to the loader queue and the byte count is
 * returned; 0 when no request slot is free, -1 when the data does not fit. */

#include "nitro/types.h"
#include "game/engine.h"
#include "game/file_loader.h"


extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(void *file, u32 id);
#include "nitro/fs/file.h"
#include "nitro/os/common/message.h"
#include <string.h>
extern char *Msg_BuildLangPath(char *name);



extern const unsigned char data_02041c48[128];

static inline int LoadInto_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

int FileLoader_LoadInto(const void *data, void *buffer, int maxSize)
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
            LoadInto_ToUpper(((const char *)data)[len - 1]) == 'Z') {
            flag = 1;
        }
    }

    self->u.file.archive = file.arc;
    self->u.file.imageTop = file.prop.file.top;
    self->u.file.imageBottom = file.prop.file.bottom;

    if (flag != 0) {
        if (Loader_SetupLZDecompress(self, &file, buffer, maxSize, 0, 0) == 0) {
            goto fail;
        }
        self->type = 1;
    } else {
        self->size = self->u.file.imageBottom - self->u.file.imageTop;
        self->dest = buffer;
        self->type = 0;
        if (self->size > maxSize) {
            goto fail;
        }
    }

    FS_CloseFile(&file);
    OS_SendMessage(&data_0204bc1c, (OSMessage)self, 1);
    return self->size;

fail:
    FS_CloseFile(&file);
    return -1;
}
