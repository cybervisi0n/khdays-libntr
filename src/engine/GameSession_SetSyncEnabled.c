/* GameSession_SetSyncEnabled -- GameSession_SetSyncEnabled, MAIN. Bit 0 of the shared session's +0x2c
 * halfword gates the member synchronisation used by the mission menus (ov006/ov008): enabling
 * clears it, disabling raises it. */

#include "nitro/types.h"

#include "game/session.h"

void GameSession_SetSyncEnabled(int enable)
{
    SessionCtx *session = data_0204c228;

    session->syncDisabled = enable ? 0 : 1;
}
