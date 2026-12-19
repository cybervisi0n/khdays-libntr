/* Posts a type-2 request (id and two arguments) to the loader thread. */

#include "game/file_loader.h"

void Loader_PostIdRequest(u16 id, NNSSndHeapHandle heap, u8 *state)
{
    LoaderRequest *request = Loader_PopFreeRequest();

    if (request == 0)
        return;

    request->type = 2;
    request->u.snd.dataId = id;
    request->u.snd.heap = heap;
    request->u.snd.pState = state;
    OS_SendMessage(&data_0204bc1c, (OSMessage)request, 1);
}
