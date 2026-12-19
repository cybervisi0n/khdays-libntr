/* Requests a scene: stores the pending scene id (+0x10) and the argument its class is
 * instantiated with (+0x14) in the scene-control record. Scene_AdvanceToPending switches to it
 * once the current scene has ended. */

#include "game/scene_control.h"

void Scene_RequestPending(int arg0, int arg1) {
    data_0204bda4.control.pendId = arg0;
    data_0204bda4.control.pendArg = arg1;
}
