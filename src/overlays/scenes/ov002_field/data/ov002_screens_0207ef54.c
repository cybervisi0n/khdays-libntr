/* ov002 screen descriptors, 0x0207ef54-0x0207ef68.
 *
 * 1 record of the shape Ov002_OpenPanelScreen takes: a class id whose high half
 * selects the group and whose low half is the index, the pair of handlers, the work
 * size the screen needs, and a word that is zero in every record.
 */

#include "game/class_descriptor.h"

extern void Ov002_ConstructGameplayScene(void);
extern void Ov002_ShutDownMissionScene(void);

GameClassDescriptor gOv002FieldSceneClass = {
    8, 15, Ov002_ConstructGameplayScene, Ov002_ShutDownMissionScene, 36292, 0,
};
