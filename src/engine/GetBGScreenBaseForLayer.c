/* Returns the screen base of a background layer through the layer's callback in the table, or 0
 * when it has none. */

#ifdef SDK_PORT
#include "game/background_layers.h"

void *GetBGScreenBaseForLayer(int index) {
    if ((unsigned int)index >= 8) {
        return 0;
    }
    return gBackgroundLayers[index].screenBase();
}
#else
extern char data_02041fd4[];

void *GetBGScreenBaseForLayer(int index) {
    void *(*callback)(void) = *(void *(**)(void))(data_02041fd4 + index * 0x18);

    if (callback == 0) {
        return 0;
    }

    return callback();
}
#endif
