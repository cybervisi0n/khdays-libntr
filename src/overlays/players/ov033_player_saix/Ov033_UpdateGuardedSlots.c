/* Advances the character's effect block: drops the guard state when the owner leaves it, advances
 * the main effect (copying the owner's matrix) until its tracks finish, and ticks the six secondary
 * slots. */

#include "nitro/mi/memory.h"


extern int Ov022_IsState9Or6WithFlag200(int a);
extern unsigned short Sequence_UpdateTracks(int a, int b);
extern void Ov033_ClearStateIfReadyWhenActive(int a, int b);

typedef struct {
    char pad0[0x464];
    unsigned long long flags;
    char pad46c[0x2aba - 0x46c];
    short f2aba;
} Self;

void Ov033_UpdateGuardedSlots(Self *self, int *node) {
    int i;
    char *p;
    if (node[0] == 2 && (self->flags & 0x10000ULL) == 0) {
        if (Ov022_IsState9Or6WithFlag200((int)self + 0x2f8 + 0x2000) == 0) node[0] = 0;
    }
    if (node[0] == 1) {
        MI_Copy48B((const void *)((const void *)((int)self + 0x158 + 0x400)), (void *)((void *)((int)node + 0x8c)));
        if (Sequence_UpdateTracks((int)node + 0xc, self->f2aba) != 0) {
            node[0] = 2;
        }
    }
    for (i = 0, p = (char *)node + 0x118; i < 6; i++, p += 0x110) {
        Ov033_ClearStateIfReadyWhenActive((int)p, self->f2aba);
    }
}
