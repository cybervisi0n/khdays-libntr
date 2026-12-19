/* Runs callback C of table entry index with three arguments, if set. */

#ifdef SDK_PORT
#include "game/background_layers.h"

void Callbacks_RunTableEntryC(int index, const void *src, int offset, int size) {
    if ((unsigned int)index < 8) {
        gBackgroundLayers[index].uploadPalette(src, offset, size);
    }
}
#else
extern char data_02041fe0[];

void Callbacks_RunTableEntryC(int index, int arg1, int arg2, int arg3) {
    void (*callback)(int arg1, int arg2, int arg3);

    callback = *(void (**)(int, int, int))(data_02041fe0 + index * 0x18);
    if (callback != 0) {
        callback(arg1, arg2, arg3);
    }
}
#endif
