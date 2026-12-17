/* Tracks the nearest target; queues action 4 on the check interval, or once the gap reaches 0x3000.
 */

#include "nitro/fx/fx_cp.h"


#include "nitro/types.h"
#include "game/ai_task.h"

typedef struct State {
    char *pActor;          /* 0x00 */
    char *pTarget;         /* 0x04 */
    char pad08[0x0c];
    int nSpeed;            /* 0x14 */
    int nCheckInterval;    /* 0x18 */
    char pad1c[0x24];
    int nCheckTimer;       /* 0x40 */
} State;

typedef struct Scene {
    char pad00[0x2c];
    int nDelta;            /* 0x2c */
} Scene;

typedef struct Node {
    AI_TASK_FIELDS(State)
} Node;

extern char *Ov107_FindNearestObject(char *actor, int *pDistSq);

extern void SetIndexedSlot(Node *node, int slot, void *next);

extern int data_ov293_020d3660[];

void Ov293_AiWaitNearTargetTick(Node *node)
{
    State *st;
    char *actor;
    char *target;
    int gap;

    st = node->pState;
    st->nSpeed = ((Scene *)node->pList)->nDelta * 30 / 5;
    target = st->pTarget = Ov107_FindNearestObject(st->pActor, &gap);
    if (target == 0) {
        return;
    }

    actor = st->pActor;
    gap = FX_Sqrt(gap) - (*(int *)(target + 0x80) + *(int *)(actor + 0x80));

    if (data_ov293_020d3660[2] == 0) {
        st->nCheckTimer += ((Scene *)node->pList)->nDelta;
        if (st->nCheckTimer < st->nCheckInterval) {
            return;
        }
        st->nCheckTimer = 0;
        *(u8 *)(st->pActor + 0x1c7) = 4;
        SetIndexedSlot(node, node->slot, 0);
        return;
    }

    if (gap < 0x3000) {
        return;
    }
    *(u8 *)(st->pActor + 0x1c7) = 4;
    SetIndexedSlot(node, node->slot, 0);
}
