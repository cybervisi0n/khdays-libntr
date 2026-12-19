/* Scan the count-prefixed candidate array `param_2` for the best entry whose
 * level window brackets `value` (or that starts above it), preferring the
 * lowest window start; if one is found, instantiate it via Ov302_CreateEncounterRecord
 * and append to the list at param_1+0x18. Returns 1 if an entry was appended. */

#include "game/ov302.h"

int Ov302_SelectAndSpawnEncounter(struct unk_struct_ov302 *query, const u16 *list, unsigned int value) {
    int i;
    int ret;
    const struct unk_struct_ov008_mission_list_record *best;
    const u16 *bestsub;
    int count;
    unsigned int stride;

    ret = 0;
    bestsub = 0;
    best = 0;
    i = 0;

    count = *list++;
    if (count > 0) {
        do {
            const struct unk_struct_ov008_mission_list_record *record =
                (const struct unk_struct_ov008_mission_list_record *)list;

            unsigned int v = record->nFirstDay;
            if (((v <= value + 1 && value + 1 <= record->nLastDay) || value < v) &&
                (best == 0 || v < best->nFirstDay)) {
                bestsub = list + sizeof(*record) / sizeof(*list);
                best = record;
            }
            stride = *list;
            i = i + 1;
            list = (const u16 *)((const u8 *)list + stride);
        } while (i < count);
    }
    if (best != 0) {
        void *rec = Ov302_CreateEncounterRecord(best, bestsub);
        NNS_FndAppendListObject(&query->entries, rec);
        ret = 1;
    }
    return ret;
}
