#ifndef GAME_TILE_TEXT_H
#define GAME_TILE_TEXT_H

#include "nnsys/g2d/g2d_CharCanvas.h"

typedef struct FontResource {
    NNSG2dFont font;
    void *data;
} FontResource;

typedef struct TileTextFrame {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u16 charBase;
    u16 palette;
    u16 field_0c;
    u16 field_0e;
} TileTextFrame;

typedef struct TileTextRenderer {
    FontResource *res;
    NNSG2dCharCanvas canvas;
    void *contextCanvas;
    FontResource *contextFont;
    u32 field_24;
    u32 field_28;
    void *pixels;
    int mode;
    u32 size;
    u16 charBase;
    u16 width;
    u16 height;
    u8 tileBytes;
    u8 layer;
} TileTextRenderer;

#endif
