#include "game/ov302.h"

u16 Ov302_GetId10(const struct unk_struct_ov302 *query)
{
    return query->count;
}
