#include "game/ov002.h"
#include "game/object_system.h"
extern GameClassDescriptor data_ov002_0207f40c;

void Ov002_LazyInitClass(void) {
    if (!data_ov002_0207fa18.task)
        data_ov002_0207fa18.task = InstantiateClass(&data_ov002_0207f40c, 0);
}
