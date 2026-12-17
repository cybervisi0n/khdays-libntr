/* Wind-up tick of the ov230 actor: the +0x4c clock runs up at the frame rate and the +0x490 bone's
 * offset, turned by the +0x40 heading, is kept in +0x10; a hit found by 020d2d90 clears +8. Once the
 * +4 rig is idle pose 0xd plays, move 0xa starts (020d3028) and brain slot +0x20 runs 020d4198. */

#include "nitro/fx/fx_mtx33.h"


#include "nitro/fx/fx.h"
#include "game/enemy_common.h"

extern int Ov230_ContactCheck(int *state);
extern void Ov230_startAnim(int owner, int anim);
extern void SetIndexedSlot(int *node, int slot, void *cb);
extern void Ov230_SwingTick(void);
extern const short data_0203d210[];

#define ANG2IDX(a) ((unsigned short)(((long long)(a) * 0x28be60db9391LL + 0x80000000000LL) >> 44) >> 4)

void Ov230_WindUpTick(int *node)
{
    int *state = (int *)node[1];
    MtxFx33 rot;

    state[0x13] += *(int *)(node[0] + 0x2c);
    {
        int idx = ANG2IDX(state[0x10]) * 2;

        MTX_RotY33_(&rot, data_0203d210[idx], data_0203d210[idx + 1]);
    }
    MTX_MultVec33((const VecFx32 *)((VecFx32 *)(*(int *)(*state + 0x490) + 0x2c)), &rot, (VecFx32 *)(state + 4));
    if (Ov230_ContactCheck(state) != 0) {
        state[2] = 0;
    }
    if (*(unsigned char *)(state[1] + 0xad) != 0) {
        return;
    }
    Ov107_PostTagUpdate((Actor *)(*state), 0xd, 0);
    Ov230_startAnim(*state, 0xa);
    SetIndexedSlot(node, *(signed char *)((char *)node + 0x20), Ov230_SwingTick);
}
