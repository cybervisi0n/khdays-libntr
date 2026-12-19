#ifndef GAME_BACKGROUND_LAYERS_H
#define GAME_BACKGROUND_LAYERS_H

#include "nitro/types.h"

typedef void (*BackgroundUpload)(const void *src, u32 offset, u32 size);

typedef struct BackgroundLayer {
    void *(*screenBase)(void);
    BackgroundUpload uploadScreen;
    BackgroundUpload uploadCharacters;
    BackgroundUpload uploadPalette;
} BackgroundLayer;

extern const BackgroundLayer gBackgroundLayers[8];

#endif
