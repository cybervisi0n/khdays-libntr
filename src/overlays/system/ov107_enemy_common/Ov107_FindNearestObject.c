/* Returns the nearest live object of the actor's manager (by squared distance minus their radii),
 * and that distance. */

#include "nitro/fx/fx_vec.h"


extern int *List_First(int list);
extern int *List_Next(int list);


struct flags16 { unsigned short lo : 8; unsigned short hi : 8; };

static inline int FX_SqSum3(int a, int b, int c) {
    long long sum = (long long)a * a + (long long)b * b + (long long)c * c;
    return (int)((sum + 0x800) >> 12);
}

static inline int FX_SqSum2(int a, int b) {
    long long sum = (long long)a * a + (long long)b * b;
    return (int)((sum + 0x800) >> 12);
}

char *Ov107_FindNearestObject(char *actor, int *pDistSq)
{
    int best = 0;
    int bestDiff = best - 0x80000001;
    int mgr = *(int *)(actor + 4);
    int *pe = List_First(mgr + 0xa8);
    int e = (pe == 0) ? 0 : *pe;

    while (e != 0) {
        if (((*(int *)(e + 0x40) << 0x1e) >> 0x1f) != 0 &&
            (((struct flags16 *)(e + 0x60))->lo & 1) != 0) {
            int delta[3];
            int distSq, radSq, diff;

            VEC_Subtract((const VecFx32 *)((int *)(e + 0x74)), (const VecFx32 *)((int *)(actor + 0x74)), (VecFx32 *)delta);
            distSq = FX_SqSum3(delta[0], delta[1], delta[2]);
            radSq = FX_SqSum2(*(int *)(actor + 0x80), *(int *)(e + 0x80));
            diff = distSq - radSq;
            if (diff < 0) diff = 0;
            if (diff < bestDiff) {
                bestDiff = diff;
                best = e;
            }
        }
        pe = List_Next(mgr + 0xa8);
        e = (pe == 0) ? 0 : *pe;
    }

    if (best != 0 && pDistSq != 0) {
        *pDistSq = bestDiff;
    }
    return (char *)best;
}
