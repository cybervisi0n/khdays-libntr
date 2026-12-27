#ifndef OV004_CALENDAR_H
#define OV004_CALENDAR_H

#include "nitro/types.h"

typedef struct unk_struct_ov004_scene {
    struct unk_struct_RunClassConstructor *task;
    int selectedDay;
} Ov004SceneState;

extern Ov004SceneState *data_ov004_02051380;

#ifdef SDK_BUILD_LINUX
#include "game/model_linux.h"
typedef ModelInst Ov004DigitGlyph;
typedef struct unk_struct_ov004_calendar {
    ModelInst digitGlyphs[10];
    int digitDrawCount;
    ModelInst *digitDrawGlyphs[6];
    VecFx32 digitDrawPositions[6];
    u16 digitDrawColors[6];
    int transitionPhase;
    u64 lastTick;
    int fadeLevel;
    int transitionComplete;
    int startValueFx12, valueDeltaFx12, currentValueFx12, targetValueFx12;
    int tweenStepFx16, tweenDone, tweenProgressFx16;
    int sourceSlotState;
} Ov004Context;

extern Ov004Context *data_ov004_02051384;
#endif

#endif
