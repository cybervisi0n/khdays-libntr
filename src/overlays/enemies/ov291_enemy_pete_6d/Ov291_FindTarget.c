#include "stubs.h"

/* Target finder of the ov291 enemy: walks the owner's +0xa8 actor list for live (+0x40 bit 1),
 * enabled (+0x60 bit 0) actors within 0x3800 of the +0x388 item's +0x40 point in height and,
 * flattened, within 0xa000 beyond their +0x80 radius; beyond 0x1800 the target must also lie
 * ahead of the item's +0x30 orientation (dot >= 0.5). With scene collision (+0x7c) the ray from
 * the actor's +0x74 position to the target must be clear both as a 0x300 sphere cast and as a
 * line (a hit whose +8 is zero rejects it). The last candidate wins. */

#include "nitro/fx/fx_vec.h"

struct flags16 { unsigned short lo : 8; unsigned short hi : 8; };

extern void Vec3TransformViaTempMtx(int *out, int *node, void *basis);
extern int *List_First(int list);
extern int *List_Next(int list);

extern int Collision_CastSphereEx(void *collision, int *position, int *direction, int radius, void *ignore);
extern int Collision_CastRay(void *collision, int *position, int *direction);


extern int data_02042258;

int Ov291_FindTarget(int self) {
    int best = 0;
    int mgr = *(int *)(self + 4);
    int dir[3];
    int aim[3];
    int *pe;
    int e;
    int zero;

    pe = List_First(mgr + 0xa8);
    e = (pe == 0) ? 0 : *pe;
    while (e != 0) {
        zero = 0;
        if (((*(int *)(e + 0x40) << 0x1e) >> 0x1f) != 0 &&
            (((struct flags16 *)(e + 0x60))->lo & 1) != 0) {
            int dist;
            int y;
            Vec3TransformViaTempMtx(aim, (int *)(*(int *)(self + 0x388) + 0x30), &data_02042258);
            VEC_Subtract((const VecFx32 *)((int *)(e + 0x74)), (const VecFx32 *)((int *)(*(int *)(self + 0x388) + 0x40)), (VecFx32 *)dir);
            y = dir[1];
            if (y < 0) {
                y = -y;
            }
            if (y <= 0x3800) {
                dir[1] = zero;
                dist = VEC_NormalizeRet((const VecFx32 *)dir, (VecFx32 *)dir) - *(int *)(e + 0x80);
                if (dist <= 0xa000 && (dist < 0x1800 || VEC_DotProduct((const VecFx32 *)aim, (const VecFx32 *)dir) >= 0x800)) {
                    int hit;
                    if (*(int *)(mgr + 0x7c) != 0) {
                        VEC_Subtract((const VecFx32 *)((int *)(e + 0x74)), (const VecFx32 *)((int *)(self + 0x74)), (VecFx32 *)dir);
                        hit = Collision_CastSphereEx(*(void **)(mgr + 0x7c), (int *)(self + 0x74), dir, 0x300, 0);
                        if (hit != 0 && *(int *)(hit + 8) == 0) {
                            goto next;
                        }
                        hit = Collision_CastRay(*(void **)(mgr + 0x7c), (int *)(self + 0x74), dir);
                        if (hit != 0 && *(int *)(hit + 8) == 0) {
                            goto next;
                        }
                    }
                    best = e;
                }
            }
        }
next:
        pe = List_Next(mgr + 0xa8);
        e = (pe == 0) ? 0 : *pe;
    }
    return best;
}
