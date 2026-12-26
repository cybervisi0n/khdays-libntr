/* Ov000_ResetPartyMemberAndLayout -- open the logo confirm dialog, ov000. Resets the input
 * (Session_GetLocalPlayerIndex), builds the prompt box (PartyMember_ResetWithKind) and shows it anchored to the
 * save work buffer (gGameState + 0xee0) via Ov000_RunTransientLayoutPass. */

#include "game/engine.h"

extern void Ov000_RunTransientLayoutPass(int, void *anchor);
extern char *gGameState;
#ifdef SDK_BUILD_LINUX
extern void PlayRecord_FoldEmptyFrame(int player);
#endif
void Ov000_ResetPartyMemberAndLayout(int arg) {
    Session_GetLocalPlayerIndex();
    PartyMember_ResetWithKind(0, 0, arg, 0);
#ifdef SDK_BUILD_LINUX
    const u16 *cells = (const void *)(gGameState + 0xee0);
    unsigned i = 0;
    while (i < 3 * 40 && cells[i] == 0) {
        ++i;
    }
    if (i == 3 * 40) {
        PlayRecord_FoldEmptyFrame(0);
        return;
    }
#endif
    Ov000_RunTransientLayoutPass(0, gGameState + 0xee0);
}
