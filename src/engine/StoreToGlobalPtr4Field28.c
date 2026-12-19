/* Stores the value into a field of the context object a global points to. */

#include "game/object_system.h"

void StoreToGlobalPtr4Field28(int arg0) {
    gObjSystem.current->field28 = arg0;
}
