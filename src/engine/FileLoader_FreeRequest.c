/* Returns a finished load request to the file loader's free list (gFileLoader + 0x18). */

#include "game/file_loader.h"

void FileLoader_FreeRequest(LoaderRequest *request) {
    request->next = gFileLoader.freeList;
    gFileLoader.freeList = request;
}
