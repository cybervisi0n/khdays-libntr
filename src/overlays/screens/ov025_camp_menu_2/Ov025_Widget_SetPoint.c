#include "game/ov025_widget.h"

void Ov025_Widget_SetPoint(int unusedContext, struct unk_struct_ov025_widget *widget,
                           const UiLayoutPos *position)
{
    widget->basePosition = *position;
}
