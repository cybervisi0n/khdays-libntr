#ifndef GAME_OV025_WIDGET_H
#define GAME_OV025_WIDGET_H

#include "nitro/types.h"

typedef struct unk_struct_ov025_widget_point {
    s32 nX;
    s32 nY;
} UiLayoutPos;

struct unk_struct_ov025_widget {
    u8 field00[0x2c];
    UiLayoutPos basePosition;
};

void Ov025_Widget_SetPoint(int unusedContext, struct unk_struct_ov025_widget *widget,
                           const UiLayoutPos *position);

#endif
