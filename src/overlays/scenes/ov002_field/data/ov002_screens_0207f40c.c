/* ov002 screen descriptors, 0x0207f40c-0x0207f420.
 *
 * 1 record of the shape Ov002_OpenPanelScreen takes: a class id whose high half
 * selects the group and whose low half is the index, the pair of handlers, the work
 * size the screen needs, and a word that is zero in every record.
 */

#include "game/class_descriptor.h"
#include "game/ov002.h"

extern void Ov002_InitLoadingScreen(void);
extern void Ov002_TearDownScreen(void);

GameClassDescriptor data_ov002_0207f40c = {
    0x3a, 14, Ov002_InitLoadingScreen, Ov002_TearDownScreen, sizeof(Ov002BlinkState), 0,
};
