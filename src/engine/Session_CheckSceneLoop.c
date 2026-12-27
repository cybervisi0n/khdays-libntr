/* When the session changed tick or the scene may be interrupted, runs the scene loop (unless
 * blocked); returns 0. */

#include "game/engine.h"

extern void *NNSi_FndGetCurrentRootHeap(void);
extern unsigned short WH_GetBitmap(void);

#include "game/session.h"

int Session_CheckSceneLoop(void)
{
    SessionCtx *obj = (SessionCtx *)NNSi_FndGetCurrentRootHeap();
    int flag = 0;

    if (Session_IsActive() != 0 && Session_IsReady() != 0) {
        if (obj->selfIndex != WH_GetBitmap())
            flag = 1;
    }
    if (Session_IsSceneInterruptible() != 0)
        flag = 1;

    if (flag != 0 && obj->syncDisabled == 0)
        Game_RunSceneLoop();

    return 0;
}
