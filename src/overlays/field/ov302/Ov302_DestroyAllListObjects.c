/* (Codex) iterates the NNS list at obj+0x18 via NNS_FndGetNextListObject; for each:
 * Ov302_FreeWorkBuffers(o), NNS_FndRemoveListObject, and if nonzero NNSi_FndFreeFromDefaultHeap(o).
 */

#include "game/ov302.h"


extern void NNSi_FndFreeFromDefaultHeap(void *ptr);

void Ov302_DestroyAllListObjects(struct unk_struct_ov302 *query) {
    struct unk_struct_ov008_mission_list_entry *object = NNS_FndGetNextListObject(&query->entries, 0);
    struct unk_struct_ov008_mission_list_entry *next;

    if (object == 0) return;

    do {
        next = NNS_FndGetNextListObject(&query->entries, object);
        Ov302_FreeWorkBuffers(object);
        NNS_FndRemoveListObject(&query->entries, object);
        if (object != 0) {
            NNSi_FndFreeFromDefaultHeap(object);
        }
        object = next;
    } while (next != 0);
}
