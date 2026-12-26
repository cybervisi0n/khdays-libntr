/* Scene step that cross-fades a menu level change, then hands control back to the menu loop.
 *
 * What the two s8 fields are was settled by reading Ov000_TickMenuLoop (the menu root loop this
 * returns to): it uses +0x4c2d as the current menu DEPTH and indexes the per-level selection array
 * at +0x4c2e with it. So +0x4c2c is a PENDING depth delta -- a push or a pop that has been
 * requested but not applied. This function applies it at step 4, i.e. exactly at the midpoint of
 * the fade, so the level swap happens while the screen is covered.
 *
 * The fade itself is two symmetric halves over 8 frames, alpha = frame * 4:
 *   frames 1..4  EVA = 16-alpha, EVB = alpha    (out)
 *   frames 5..7  EVA = alpha-16, EVB = 32-alpha (back in)
 * 0x04001050 is engine B's REG_BLDALPHA; masks 16/2 select OBJ as first target and BG1 as second.
 *
 * The terminal 0x79 is not arbitrary: the menu loop thresholds the same counter at 0x3c and 0x5d,
 * so 0x79 lands it past both, in the fully-lit steady state.
 */

#include "menu_context.h"
#include "nitro/gx/g2.h"

typedef void (*OverlayCallback)(void);

extern Ov000MenuContext *NNSi_FndGetCurrentRootHeap(void);
#ifdef SDK_BUILD_LINUX
extern void Ov000_DrawTitleModel(void *scene);
#define TITLE_SUB_BLEND(a, b, c, d) G2S_SetBlendAlpha(a, b, c, d)
#else
#define TITLE_SUB_BLEND(a, b, c, d) G2x_SetBlendAlpha_(0x04001050, a, b, c, d)
#endif
extern void Ov000_RefreshMenuLayout(void);
extern void Ov000_RegisterLogoObjects(void);
extern void Scene_DrawNode(void *object);
extern void Ov000_TickMenuLoop(void);

OverlayCallback Ov000_TickMenuLevelChange(void) {
    OverlayCallback next = 0;
    Ov000MenuContext *context = NNSi_FndGetCurrentRootHeap();
    int alpha;

    context->counter++;
    if (context->counter == 4) {
        context->page += context->pendingPage;
        context->pendingPage = 0;
    }

    if (context->counter <= 4) {
        alpha = context->counter << 2;
        TITLE_SUB_BLEND(16, 2, 16 - alpha, alpha);
    } else if (context->counter < 8) {
        alpha = context->counter << 2;
        TITLE_SUB_BLEND(16, 2, alpha - 16, 32 - alpha);
    } else {
        context->counter = 0x79;
        next = Ov000_TickMenuLoop;
    }

    Ov000_RefreshMenuLayout();
    Ov000_RegisterLogoObjects();
#ifdef SDK_BUILD_LINUX
    Ov000_DrawTitleModel(context);
#else
    Scene_DrawNode(context->node);
#endif
    return next;
}
