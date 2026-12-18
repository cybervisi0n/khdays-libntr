/* Recomputes the node's world collision sphere and its AABB from the local sphere. Returns the box.
 */

#include "nitro/fx/fx_vec.h"



extern int SphereToAABB(int *aabb, int *sphere);

int Ov107_UpdateCollisionSphere(int node) {
    VEC_Add((const VecFx32 *)((int *)(node + 0xb0)), (const VecFx32 *)((int *)(node + 100)), (VecFx32 *)((int *)(node + 0x74)));
    *(int *)(node + 0x80) = *(int *)(node + 0x70);
    return SphereToAABB((int *)(node + 0x84), (int *)(node + 0x74));
}
