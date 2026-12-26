/* Ov000_RefreshMenuLayout -- rebuild the ov000 menu layout for the current page.
 *
 * Called every time the menu changes shape (from the boot/logo re-entry state
 * Ov000_ReentryState and from the page-change helpers).  Three passes over the ten
 * menu cells held in the scene heap:
 *
 *   1. reset cells 1..9 -- rewind each one to frame 0, commit it and make it visible;
 *      cell 0 is the cursor and is never reset here;
 *   2. hide the cells that do not belong to the current page.  Page 0 shows either the
 *      long list (cells 5,6,7) or the short one (cells 1,2) depending on
 *      extraOptionAvailable; the sub-page shows either cells 3,4 or the alternate pair
 *      8,9 depending on altLayout, and cell 4 also needs loadAvailable;
 *   3. highlight the row the cursor is on -- forward that cell to frame 1 -- and move
 *      cell 0 (the cursor) to the row's y.  The three rows sit at 6.5, 8.25 and 10.0 in
 *      fx32; x is always 0.5.
 *
 * CODEGEN NOTE -- three shapes are load-bearing.  The row dispatch must be a `switch`,
 * not an if/else-if chain: mwcc emits every `cmp`/`beq` up front for a switch and only
 * then the case bodies, which is what the ROM does, and the chain form comes out 12
 * bytes (one branch per dispatch) short.  Declaring `i` before `extraOptionAvailable`
 * is what colours the loop counter into r7 and the flag into r8.  And the position
 * fields have to be written x-then-y even though the ROM stores y first: mwcc emits
 * this pair of stack stores in reverse source order.
 */

#include "menu_context.h"

typedef struct OverlayVector {
    int x;
    int y;
} OverlayVector;



extern Ov000MenuContext *NNSi_FndGetCurrentRootHeap(void);
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#define Slot_ForwardToEntry Ov000_SetMenuCellFrame
#define Slot_ClearFlagBit1 Ov000_StopMenuCell
#define Slot_SetVisible Ov000_ShowMenuCell
#define Slot_SetPosition Ov000_PositionMenuCell
#else
extern void Slot_ForwardToEntry(void *mgr, int cell, int frame);
extern void Slot_ClearFlagBit1(void *mgr, int cell);
extern void Slot_SetVisible(void *mgr, int cell, int visible);
extern void Slot_SetPosition(void *mgr, int cell, const OverlayVector *position);
#endif

void Ov000_RefreshMenuLayout(void) {
    Ov000MenuContext *ctx;
    int i;
    int extraOptionAvailable;
    int page;
    int row;
    OverlayVector position;

    ctx = NNSi_FndGetCurrentRootHeap();
    extraOptionAvailable = NNSi_FndGetCurrentRootHeap()->extraOptionAvailable;

    for (i = 0; i < 10; i++) {
        if (i != 0) {
            Slot_ForwardToEntry(ctx->objectManager, ctx->cells[i], 0);
            Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[i]);
            Slot_SetVisible(ctx->objectManager, ctx->cells[i], 1);
        }
    }

    page = ctx->page;
    if (page == 0) {
        Slot_SetVisible(ctx->objectManager, ctx->cells[3], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[4], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[8], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[9], 0);
        if (extraOptionAvailable != 0) {
            Slot_SetVisible(ctx->objectManager, ctx->cells[1], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[2], 0);
        } else {
            Slot_SetVisible(ctx->objectManager, ctx->cells[5], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[6], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[7], 0);
        }
    } else if (page >= 1) {
        Slot_SetVisible(ctx->objectManager, ctx->cells[1], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[2], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[5], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[6], 0);
        Slot_SetVisible(ctx->objectManager, ctx->cells[7], 0);
        if (ctx->altLayout == 0) {
            if (ctx->loadAvailable == 0) {
                Slot_SetVisible(ctx->objectManager, ctx->cells[4], 0);
            }
            Slot_SetVisible(ctx->objectManager, ctx->cells[8], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[9], 0);
        } else {
            Slot_SetVisible(ctx->objectManager, ctx->cells[3], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[4], 0);
            Slot_SetVisible(ctx->objectManager, ctx->cells[8], 1);
            Slot_SetVisible(ctx->objectManager, ctx->cells[9], 1);
        }
    }

    page = ctx->page;
    if (page == 0) {
        if (extraOptionAvailable != 0) {
            row = ctx->cursorRow[page];
            switch (row) {
            case 0:
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[5], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[5]);
                position.x = 0x8000;
                position.y = 0x68000;
                Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
                break;
            case 1:
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[6], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[6]);
                position.x = 0x8000;
                position.y = 0x84000;
                Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
                break;
            case 2:
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[7], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[7]);
                position.x = 0x8000;
                position.y = 0xa0000;
                Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
                break;
            }
        } else {
            row = ctx->cursorRow[page];
            switch (row) {
            case 0:
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[1], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[1]);
                position.x = 0x8000;
                position.y = 0x84000;
                Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
                break;
            case 1:
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[2], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[2]);
                position.x = 0x8000;
                position.y = 0xa0000;
                Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
                break;
            }
        }
    } else if (page >= 1) {
        row = ctx->cursorRow[page];
        switch (row) {
        case 0:
            if (ctx->altLayout == 0) {
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[3], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[3]);
            } else {
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[8], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[8]);
            }
            position.x = 0x8000;
            position.y = 0x84000;
            Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
            break;
        case 1:
            if (ctx->altLayout == 0) {
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[4], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[4]);
            } else {
                Slot_ForwardToEntry(ctx->objectManager, ctx->cells[9], 1);
                Slot_ClearFlagBit1(ctx->objectManager, ctx->cells[9]);
            }
            position.x = 0x8000;
            position.y = 0xa0000;
            Slot_SetPosition(ctx->objectManager, ctx->cells[0], &position);
            break;
        }
    }
}
