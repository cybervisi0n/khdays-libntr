#ifndef OV000_LOGO_LINUX_H
#define OV000_LOGO_LINUX_H

#include "game/model_linux.h"
#include "nnsys/g2d/g2d_CellAnimation.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/fmt/g2d_Screen_data.h"

typedef struct unk_struct_ov000_logo_tiles {
    NNSG2dScreenData *screen;
    const void *characters;
    u32 characterSize;
    const void *palette;
    u32 paletteSize;
    GXTexFmt paletteFormat;
} Ov000LogoTiles;

typedef struct unk_struct_ov000_menu_cell {
    NNSG2dCellAnimation animation;
    NNSG2dFVec2 position;
    BOOL visible;
    BOOL ticking;
} Ov000MenuCell;

typedef struct unk_struct_ov000_logo_state {
    u8 scene[0x507c];
    ModelInst model;
    void *tilesArchive;
    Ov000LogoTiles tiles[8];
    void *cellArchive;
    Ov000MenuCell cells[10];
    GXOamAttr oam[128];
    struct unk_struct_RunClassConstructor *subMenu;
} Ov000LogoState;

BOOL Ov000_LoadMenuCells(Ov000LogoState *logo, u32 handle);
void Ov000_SetMenuCellFrame(void *manager, int cell, int frame);
void Ov000_StopMenuCell(void *manager, int cell);
void Ov000_ShowMenuCell(void *manager, int cell, int visible);
void Ov000_PositionMenuCell(void *manager, int cell, const void *position);
void Ov000_QueueLogoScreens(const void *scene, unsigned mainIndex, unsigned subIndex);
void Ov000_QueueLogoTiles(const Ov000LogoTiles *tiles, BOOL sub);
void Ov000_DrawTitleModel(void *scene);

#endif
