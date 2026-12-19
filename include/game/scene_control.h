#ifndef GAME_SCENE_CONTROL_H
#define GAME_SCENE_CONTROL_H

#include "game/object_system.h"

struct unk_struct_main_scene_table_0204252c {
    int overlayId;
    const GameClassDescriptor *classDesc;
};

struct unk_struct_Scene_AdvanceToPending {
    struct unk_struct_RunClassConstructor *obj;
    const struct unk_struct_main_scene_table_0204252c *entry;
    int curId;
    int pendId;
    int pendArg;
};

struct unk_struct_Scene_ClearPending {
    u16 field00;
    u16 reserved;
    struct unk_struct_Scene_AdvanceToPending control;
};

extern struct unk_struct_Scene_ClearPending data_0204bda4;
extern struct unk_struct_main_scene_table_0204252c gSceneTable[];

#ifdef SDK_ARM9
extern struct unk_struct_Scene_AdvanceToPending gSceneCtl;
#else
#define gSceneCtl (data_0204bda4.control)
#endif

#endif
