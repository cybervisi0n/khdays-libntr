/* Start the ov159 leap: reseed the countdown from the owner's frame rate,
 * select animation two, build a Q12 velocity from the stored heading, then
 * install the per-frame leap handler. */

#include "twl/code16.h"


#include "game/enemy_common.h"

static inline int StartLeapMotion_Mul(int a, int b)
{
    return (int)(((long long)a * b + 0x800) >> 12);
}

static inline unsigned short FX_RadToIdx(int rad)
{
    return (unsigned short)((0x28BE60DB9391LL * rad + 0x80000000000LL) >> 44);
}

typedef struct Ov159MoveState {
    Actor *pOwner;
    unsigned char pad04[4];
    void *pTarget;
    int nHeading;
    int nTargetHeading;
    int nCountdown;
    unsigned char pad18[0x18];
    struct {
        int x;
        int y;
        int z;
    } vVelocity;
    int nPhaseTimer;
    int nProgress;
} Ov159MoveState;

typedef struct Ov159ActionNode {
    void *pOwner;
    Ov159MoveState *pState;
    void *apHandlers[6];
    signed char nHandlerSlot;
    unsigned char pad21[3];
} Ov159ActionNode;

extern void SetIndexedSlot(int *node, int slot, int value);
extern void Ov159_StepLeapMotion(Ov159ActionNode *node);
extern const short data_0203d210[];

void Ov159_StartLeapMotion(Ov159ActionNode *node)
{
    Ov159MoveState *state = node->pState;

    state->nCountdown = *(int *)((char *)node->pOwner + 0x2c) * 30 / 10;
    if (state->nProgress >= 0x200) {
        return;
    }
    Ov107_PostTagUpdate(state->pOwner, 2, 0);
    state->vVelocity.x = StartLeapMotion_Mul(
        data_0203d210[(FX_RadToIdx(state->nHeading) >> 4) * 2], 0x300);
    state->vVelocity.y = 0x400;
    {
        int nCos = data_0203d210[(FX_RadToIdx(state->nHeading) >> 4) * 2 + 1];
        int nNextHandler = (int)Ov159_StepLeapMotion;
        Ov159ActionNode *pNextNode = node;
        state->vVelocity.z = StartLeapMotion_Mul(nCos, 0x300);
        state->nPhaseTimer = 0;
        SetIndexedSlot((int *)pNextNode, (unsigned short)pNextNode->nHandlerSlot, nNextHandler);
    }
}

