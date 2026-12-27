/* ov002 screen descriptors, 0x0207f010-0x0207f024.
 *
 * 1 record of the shape Ov002_OpenPanelScreen takes: a class id whose high half
 * selects the group and whose low half is the index, the pair of handlers, the work
 * size the screen needs, and a word that is zero in every record.
 */

#include "game/class_descriptor.h"

extern void Ov002_CreateEventContext(void);
extern void Ov002_DestroyEventContext(void);

GameClassDescriptor data_ov002_0207f010 = {
    8, 15, Ov002_CreateEventContext, Ov002_DestroyEventContext, 588, 0,
};
