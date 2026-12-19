/* Walk a count-prefixed variable-stride record list (param_2: u16 count, then records
 * each advanced by their own leading u16 size). For every record whose predicate
 * param_4(rec, param_3) is nonzero, build a node via Ov009_BuildRecordNode and append it
 * to the list at param_1+0x18; return how many appended nodes had node[4]==0. */

#include "game/ov008_mission_list.h"

extern unsigned int *Ov009_BuildRecordNode(
    const struct unk_struct_ov008_mission_list_record *rec, short *sub);

unsigned short Ov009_WalkRecordsAppendMatching(int param_1, unsigned short *param_2, unsigned int param_3,
                                   MissionListRecordFilter param_4) {
    int i;
    unsigned short added = 0;
    int count = *param_2++;
    for (i = 0; i < count; i++) {
        if (param_4((const struct unk_struct_ov008_mission_list_record *)param_2, param_3)) {
            int *node = (int *)Ov009_BuildRecordNode(
                (const struct unk_struct_ov008_mission_list_record *)param_2, (short *)(param_2 + 0x18));
            NNS_FndAppendListObject((NNSFndList *)(void *)(param_1 + 0x18), (void *)node);
            if (node[4] == 0) {
                added++;
            }
        }
        param_2 = (unsigned short *)((char *)param_2 + *param_2);
    }
    return added;
}
