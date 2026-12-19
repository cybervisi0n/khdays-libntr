/* Whether the entry's action can trigger at the value: the entry is not disabled (+0x23), the value
 * lies in its range (+6..+8), and the game-state flag its kind names (+0x15) is set when it has
 * one. */

#include "game/engine.h"
#include "game/ov008_mission_list.h"

int Ov004_CanTriggerActionInRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value) {
    int kind;

    if (record->nKind != 0) return 0;
    if (record->nFirstDay > value) return 0;
    if (record->nLastDay < value) return 0;

    kind = record->b15;
    if (kind != 0) {
        int enabled;
        kind--;
        kind = (int)((char *)0 + kind);
        kind = (unsigned int)(kind << 0x10) >> 0xf;
        kind += 0x379f;
        enabled = (unsigned int)GameState_GetField(kind, 2) >= 1;
        if (enabled == 0) return 0;
    }

    return 1;
}
