/* FileLoader_LoadInto -- load a file into a caller buffer through the loader thread, MAIN. Twin of
 * Loader_RequestFile for a fixed destination: the file (an id with bit 31 set, or a path whose
 * language placeholder Msg_BuildLangPath expands) is opened; a ".?Z" name or a compressed id is
 * decompressed into `buffer` (Loader_SetupLZDecompress, failing if it exceeds `maxSize`), anything else is
 * read raw when it fits. On success the request goes to the loader queue and the byte count is
 * returned; 0 when no request slot is free, -1 when the data does not fit. */

#include "nitro/types.h"
#include "game/engine.h"

extern int *Loader_PopFreeRequest(void);

extern void FSi_WaitForCardThread(void);
extern int Archive_OpenSubfileByHandle(void *file, u32 id);
#include "nitro/fs/file.h"
#include "nitro/os/common/message.h"
#include <string.h>
extern char *Msg_BuildLangPath(char *name);

extern void *Loader_SetupLZDecompress(char *self, void *file, void *existing, int maxSize, int **heap, int id);


extern char data_0204bc1c[];
extern const unsigned char data_02041c48[128];

static inline int LoadInto_ToUpper(int c)
{
    return (c < 0 || c >= 128) ? c : data_02041c48[c];
}

int FileLoader_LoadInto(const void *data, void *buffer, int maxSize)
{
    u32 file[0x12]; /* FSFile: [2] = start offset, [9] = image base, [10] = field_10 */
    int *self;
    int flag;

    self = Loader_PopFreeRequest();
    if (self == 0) {
        return 0;
    }

    FS_InitFile((FSFile *)file);
    FSi_WaitForCardThread();

    if ((u32)data & 0x80000000) {
        Archive_OpenSubfileByHandle(file, (u32)data);
        flag = (int)Archive_SubfileIsCompressed((u32)data);
    } else {
        int len = strlen((const char *)data);
        FS_OpenFile((FSFile *)file, Msg_BuildLangPath((char *)data));

        flag = 0;
        if (((const char *)data)[len - 2] == '.' &&
            LoadInto_ToUpper(((const char *)data)[len - 1]) == 'Z') {
            flag = 1;
        }
    }

    self[2] = file[2];
    self[3] = file[9];
    self[4] = file[10];

    if (flag != 0) {
        if (Loader_SetupLZDecompress((char *)self, file, buffer, maxSize, 0, 0) == 0) {
            goto fail;
        }
        self[1] = 1;
    } else {
        self[11] = self[4] - self[3];
        self[10] = (int)buffer;
        self[1] = 0;
        if (self[11] > maxSize) {
            goto fail;
        }
    }

    FS_CloseFile((FSFile *)file);
    OS_SendMessage((OSMessageQueue *)data_0204bc1c, (OSMessage)self, 1);
    return self[11];

fail:
    FS_CloseFile((FSFile *)file);
    return -1;
}
