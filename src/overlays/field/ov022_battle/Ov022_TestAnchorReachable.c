/* Whether the actor's target is reachable from its anchor: above it by at least 0.5, within 1.5
 * horizontally, and the actor is not in state 1. */

#include "nitro/fx/fx_vec.h"


#include "nitro/fx/fx.h"

struct AnchorBlock_02095dc8 {
    unsigned char pad000[0x400];
    VecFx32 anchor400;
};

struct Obj_02095dc8 {
    unsigned char pad000[0x8c];
    struct AnchorBlock_02095dc8 anchor08c;
};

extern _Bool Ov022_ValidateTargetRef(const struct Obj_02095dc8 *obj);
extern const VecFx32 *func_ov022_020ad0c0(const struct Obj_02095dc8 *obj);

extern int Ov022_GetByte2770(const struct Obj_02095dc8 *obj);

int Ov022_TestAnchorReachable(const struct Obj_02095dc8 *arg0) {
    const VecFx32 *anchor;
    int result = 0;
    VecFx32 stack;
    anchor = &arg0->anchor08c.anchor400;
    if (Ov022_ValidateTargetRef(arg0)) {
        const VecFx32 *p;
        p = func_ov022_020ad0c0(arg0);
        VEC_Subtract(p, anchor, &stack);
        stack.y = result;
        if (p->y - anchor->y >= 0x2000) {
            if (VEC_Mag(&stack) <= 0x6000) {
                if (Ov022_GetByte2770(arg0) != 1) {
                    result = 1;
                }
            }
        }
    }
    return result;
}
