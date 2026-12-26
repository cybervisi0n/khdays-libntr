/* Loads the title's cell resource and creates the ten logo objects at their positions. */

#include "nitro/types.h"
#include "game/archive.h"

extern void *NNSi_FndGetCurrentRootHeap(void);

#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#include "nitro/gx/gx_load.h"
#include "nnsys/g2d/g2d_Load.h"
#include "nnsys/g2d/load/g2d_NAN_load.h"
#include "nnsys/g2d/load/g2d_NCE_load.h"

extern void *Archive_LoadFile(const char *key, u32 mode);
extern void *Archive_GetMember(void *file, int section, int index);

BOOL Ov000_LoadMenuCells(Ov000LogoState *logo, u32 handle)
{
    if (logo->cellArchive == NULL) {
        logo->cellArchive = Archive_LoadFile((const char *)(uintptr_t)handle, 0xe);
    }
    if (logo->cellArchive == NULL) {
        return FALSE;
    }
    void *characters = Archive_GetMember(logo->cellArchive, 1, 0);
    void *palette = Archive_GetMember(logo->cellArchive, 0, 0);
    void *cellFile = Archive_GetMember(logo->cellArchive, 3, 0);
    void *animFile = Archive_GetMember(logo->cellArchive, 5, 0);
    const NNSG2dBinaryBlockHeader *charBlock = characters != NULL
        ? NNS_G2dFindBinaryBlock(characters, NNS_G2D_BINBLK_SIG_CHARACTERDATA) : NULL;
    const NNSG2dBinaryBlockHeader *paletteBlock = palette != NULL
        ? NNS_G2dFindBinaryBlock(palette, NNS_G2D_BINBLK_SIG_PALETTEDATA) : NULL;
    NNSG2dCellDataBank *cellBank;
    NNSG2dAnimBankData *animBank;
    if (charBlock == NULL || paletteBlock == NULL || cellFile == NULL || animFile == NULL ||
        !NNS_G2dGetUnpackedCellBank(cellFile, &cellBank) ||
        !NNS_G2dGetUnpackedAnimBank(animFile, &animBank)) {
        return FALSE;
    }

    const WIN_NNSG2dCharacterData *characterData = (const void *)(charBlock + 1);
    const WIN_NNSG2dPaletteData *paletteData = (const void *)(paletteBlock + 1);
    GXS_SetOBJVRamModeChar(characterData->mappingType);
    GXS_LoadOBJ((const u8 *)characterData + characterData->pRawData, 0, characterData->szByte);
    const void *colors = (const u8 *)paletteData + paletteData->pRawData;
    if (paletteData->bExtendedPlt) {
        GX_SetBankForSubOBJExtPltt(GX_VRAM_SUB_OBJEXTPLTT_0_I);
        reg_GXS_DB_DISPCNT |= REG_GXS_DB_DISPCNT_O_MASK;
        GXS_BeginLoadOBJExtPltt();
        GXS_LoadOBJExtPltt(colors, 0, paletteData->szByte);
        GXS_EndLoadOBJExtPltt();
    } else {
        GXS_LoadOBJPltt(colors, 0, paletteData->szByte);
    }

    static const fx32 positions[] = {
        0x84000, 0x74000, 0x90000, 0x74000, 0x90000,
        0x58000, 0x74000, 0x90000, 0x74000, 0x90000
    };
    int *indices = (void *)(logo->scene + 0x4c04);
    for (unsigned i = 0; i < sizeof(logo->cells) / sizeof(*logo->cells); ++i) {
        const NNSG2dAnimSequence *sequence = NNS_G2dGetAnimSequenceByIdx(animBank, i);
        if (sequence == NULL) {
            return FALSE;
        }
        NNS_G2dInitCellAnimation(&logo->cells[i].animation, sequence, cellBank);
        logo->cells[i].ticking = i == 0;
        logo->cells[i].visible = TRUE;
        logo->cells[i].position.x = i == 0 ? 0x8000 : 0;
        logo->cells[i].position.y = positions[i];
        indices[i] = i;
    }
    return TRUE;
}

void Ov000_Title_CreateLogoObjects(void)
{
    Ov000LogoState *logo = NNSi_FndGetCurrentRootHeap();
    const u32 *scene = (const void *)logo->scene;
    const void *container = Archive_DecodeHeader(scene[2] != 0 ? scene[2] : scene[1]);
    if (logo->cellArchive != NULL || container != NULL) {
        u32 handle = container != NULL ? ARCHIVE_HANDLE(container, scene[2] != 0 ? 1 : 2) : 0;
        Ov000_LoadMenuCells(logo, handle);
    }
}

static Ov000MenuCell *GetMenuCell(int index)
{
    Ov000LogoState *logo = NNSi_FndGetCurrentRootHeap();
    return &logo->cells[index];
}

void Ov000_SetMenuCellFrame(void *manager, int cell, int frame)
{
    (void)manager;
    NNS_G2dSetCellAnimationCurrentFrame(&GetMenuCell(cell)->animation, frame);
}

void Ov000_StopMenuCell(void *manager, int cell)
{
    (void)manager;
    GetMenuCell(cell)->ticking = FALSE;
}

void Ov000_ShowMenuCell(void *manager, int cell, int visible)
{
    (void)manager;
    GetMenuCell(cell)->visible = visible;
}

void Ov000_PositionMenuCell(void *manager, int cell, const void *position)
{
    (void)manager;
    const int *coords = position;
    GetMenuCell(cell)->position.x = coords[0];
    GetMenuCell(cell)->position.y = coords[1];
}
#else
extern void ObjNode_InitFromDesc(void *mgr, void *desc);
extern void G2x_SetBlendAlpha_(int reg, int a, int b, int c, int d);
extern int VeneerTo_SlotTable_AddEntry(void *mgr, int index, int);
extern void Slot_ForwardToEntry(void *mgr, int obj, int);
extern void Slot_ClearFlagBit1(void *mgr, int obj);
extern void Slot_SetMode2Bit(void *mgr, int obj, int);
extern void Slot_SetPosition(void *mgr, int obj, int *params);

typedef struct Ov000ResourceDescriptor {
    unsigned int address;
    int kind;
    int reserved0;
    int reserved1;
} Ov000ResourceDescriptor;

typedef struct Ov000ObjectSlot {
    int handle;
} Ov000ObjectSlot;

typedef struct Ov000BootGridContext {
    int resourceFallback;
    int resourcePrimary;
    int resourceAlternate;
    u8 pad_000c[0x1a4];
    u8 objectManager[1];
    u8 pad_01b1[0x4a53];
    Ov000ObjectSlot objects[10];
} Ov000BootGridContext;

typedef struct Ov000ObjectPosition {
    int x;
    int y;
} Ov000ObjectPosition;

void Ov000_Title_CreateLogoObjects(void) {
    Ov000BootGridContext *context =
        (Ov000BootGridContext *)NNSi_FndGetCurrentRootHeap();
    unsigned int address;
    int i;
    int object;
    int mode = 0;
    int j;
    Ov000ResourceDescriptor descriptor;

    if (context->resourceAlternate != 0) {
        address =
            ARCHIVE_HANDLE(context->resourceAlternate, 1);
    } else {
        address =
            ARCHIVE_HANDLE(context->resourcePrimary, 2);
    }
    descriptor.address = address;
    descriptor.kind = 2;
    descriptor.reserved0 = 0;
    descriptor.reserved1 = 0;
    ObjNode_InitFromDesc(context->objectManager, &descriptor);

    G2x_SetBlendAlpha_(0x04001050, 0x10, 0x22, 0, 0x10);

    for (i = 0; i < 10; i++) {
        context->objects[i].handle =
            VeneerTo_SlotTable_AddEntry(context->objectManager, i, 0);
    }

    for (j = 0; j < 10; j++) {
        Ov000ObjectPosition position;
        object = context->objects[j].handle;
        int active = 1;

        switch (j) {
        case 0:
            position.x = 0x8000;
            position.y = 0x84000;
            mode = 1;
            break;
        case 5:
            position.x = 0;
            position.y = 0x58000;
            mode = 0;
            break;
        case 1:
        case 3:
        case 6:
        case 8:
            position.x = 0;
            position.y = 0x74000;
            mode = 0;
            break;
        case 2:
        case 4:
        case 7:
        case 9:
            position.x = 0;
            position.y = 0x90000;
            mode = 0;
            break;
        default:
            active = 0;
            break;
        }
        if (active) {
            Slot_ForwardToEntry(context->objectManager, object, 0);
            if (mode == 0) {
                Slot_ClearFlagBit1(context->objectManager, object);
            }
            Slot_SetMode2Bit(context->objectManager, object, 1);
            Slot_SetPosition(context->objectManager, object, (int *)&position);
        }
    }
}
#endif
