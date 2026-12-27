/* Returns the local player's index in the active wireless session, or 0 outside a session. */

extern int Session_IsActive(void *p);
#include "game/session.h"

unsigned int Session_GetLocalPlayerIndex(void)
{
    SessionCtx *p = data_0204c228;
    if (p != 0 && Session_IsActive(&data_0204c228) != 0) {
        return p->selfPos;
    }
    return 0;
}
