/* Posts a type-3 request (two ids and two arguments) to the loader thread. */

#include "game/file_loader.h"

void Loader_PostTypedRequest(u16 id, u16 waveId, NNSSndHeapHandle heap, u8 *state)
{
    LoaderRequest *request = Loader_PopFreeRequest();

    if (request == 0)
        return;

    request->type = 3;
    request->u.snd.dataId = id;
    request->u.snd.waveId = waveId;
    request->u.snd.heap = heap;
    request->u.snd.pState = state;
    OS_SendMessage(&data_0204bc1c, (OSMessage)request, 1);
}
