/*
 * Ov209_PickBestFacingNode -- x3. Pick the node in the owner's list that best faces the owner's forward
 * axis. fwd = transform(self+0xa0, data_02042258). Walk the list at state+0xa8 (state = self[1]);
 * for each visible node (hw60.lo bit0 set), dir = normalise(node(+0xb0) - self(+0xb0)) and score it by
 * dot(dir, fwd); keep the highest. Return the best node (0 if none); if out != 0, write the best score
 * to *out.
 */

#include "nitro/fx/fx_vec.h"

struct hw60 { unsigned short lo : 8, hi : 8; };
extern void Vec3TransformViaTempMtx(void *out, void *src, void *w);
extern int  List_First(int list);
extern int  List_Next(int list);



extern int  data_02042258;

int Ov209_PickBestFacingNode(int self, int *out) {
    int best = 0x80000001;
    int bestnode = 0;
    int state = *(int *)(self + 4);
    VecFx32 fwd;
    VecFx32 v;
    int it, node;

    Vec3TransformViaTempMtx(&fwd, (void *)(self + 0xa0), &data_02042258);
    it = List_First(state + 0xa8);
    node = it == 0 ? 0 : *(int *)it;
    while (node != 0) {
        if (((struct hw60 *)(node + 0x60))->lo & 1) {
            int dot;
            VEC_Subtract((const VecFx32 *)(node + 0xb0), (const VecFx32 *)(self + 0xb0), (VecFx32 *)&v);
            VEC_Normalize((const VecFx32 *)&v, (VecFx32 *)&v);
            dot = VEC_DotProduct((const VecFx32 *)&v, (const VecFx32 *)&fwd);
            if (dot > best) {
                best = dot;
                bestnode = node;
            }
        }
        it = List_Next(state + 0xa8);
        node = it == 0 ? 0 : *(int *)it;
    }
    if (bestnode != 0) {
        if (out != 0) {
            *out = best;
        }
        return bestnode;
    }
    return 0;
}
