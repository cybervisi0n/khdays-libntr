// Walk the variable-length record list (count-prefixed, each record self-sized).
// For every record the predicate accepts, build a node and append it to this+0x18,
// counting the ones whose slot (entry->bHidden) is still free. Returns that count.
#include "game/ov302.h"

int Ov302_ParseRecordListAppendMatches(struct unk_struct_ov302 *query, const u16 *list,
                                      unsigned int value, MissionListRecordFilter filter)
{
    int i;
    unsigned short matched = 0;
    int count = *list++;
    i = 0;
    if (count > 0) {
        do {
            const struct unk_struct_ov008_mission_list_record *record =
                (const struct unk_struct_ov008_mission_list_record *)list;

            if (filter(record, value) != 0) {
                struct unk_struct_ov008_mission_list_entry *entry = Ov302_CreateEncounterRecord(
                    record, list + sizeof(*record) / sizeof(*list));
                NNS_FndAppendListObject(&query->entries, entry);
                if (entry->bHidden == 0) {
                    matched++;
                }
            }
            i++;
            list = (const u16 *)((const u8 *)list + *list);
        } while (i < count);
    }
    return matched;
}
