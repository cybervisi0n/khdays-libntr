/* Pops a free request slot from the loader's free list, or NULL. */

#include "game/file_loader.h"

LoaderRequest *Loader_PopFreeRequest(void)
{
    LoaderRequest *request = gFileLoader.freeList;

    if (request != 0) {
        gFileLoader.freeList = request->next;
        request->next = 0;
    }
    return request;
}
