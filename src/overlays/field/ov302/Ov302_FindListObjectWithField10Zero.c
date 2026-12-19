/* (Codex) walks the NNS list at obj+0x18 from param2 via NNS_FndGetNextListObject, returning the
 * first object whose word at +0x10 is 0 (or 0 if none). */

#include "game/ov302.h"


struct unk_struct_ov008_mission_list_entry *Ov302_FindListObjectWithField10Zero(
    struct unk_struct_ov302 *query, struct unk_struct_ov008_mission_list_entry *object) {
    object = NNS_FndGetNextListObject(&query->entries, object);

    while (object != 0) {
        if (object->bHidden == 0) break;
        object = NNS_FndGetNextListObject(&query->entries, object);
    }

    return object;
}
