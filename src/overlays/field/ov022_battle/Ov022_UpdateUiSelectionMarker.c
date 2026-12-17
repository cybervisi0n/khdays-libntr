/* Animates the lock-on marker sprite through its states: tweens the corner markers towards the
 * point, then settles and holds it. */

#include "nitro/types.h"

typedef struct Ov022SelectionPoint {
    int x;
    int y;
} Ov022SelectionPoint;

typedef struct Ov022DisplayObject {
    char padding000[0x10];
    int pointX;
    int pointY;
} Ov022DisplayObject;

typedef struct Ov022StateFlags {
    u32 unknown0 : 2;
    u32 finished : 1;
    u32 unknown3 : 29;
} Ov022StateFlags;

typedef struct Ov022UiSubsystem {
    char padding000[0x120];
    Ov022DisplayObject * volatile displayObject;
    int state;
    char padding128[4];
    char tween[8];
    int tweenTarget;
    int tweenStart;
    char padding13c[8];
    Ov022StateFlags flags;
} Ov022UiSubsystem;

extern int func_ov022_02083f0c(void);
extern void Ov002_ResetViewToDefault(void);
extern void Tween_Sample(void *tween, int *value);
extern void Ov022_PlaceCornerMarkers(Ov022UiSubsystem *subsystem, int value,
                                const volatile Ov022SelectionPoint *point);
extern int Ov002_ResourceNodeCallback(Ov022DisplayObject *object);
extern void Tween_Configure(void *tween, int mode, int start, int target,
                          int duration);
extern void Tween_Start(void *tween);
extern void Ov002_ReaimActor(int object, int mode);

void Ov022_UpdateUiSelectionMarker(Ov022UiSubsystem *subsystem,
                         const volatile Ov022SelectionPoint *point)
{
    int value;
    int object = func_ov022_02083f0c();

    Ov002_ResetViewToDefault();
    switch (subsystem->state) {
    case 1:
    {
        Ov022DisplayObject *displayObject;
        int pointX;
        int pointY;

        Tween_Sample(subsystem->tween, &value);
        Ov022_PlaceCornerMarkers(subsystem, value, point);
        displayObject = subsystem->displayObject;
        pointX = point->x;
        pointY = point->y;
        displayObject->pointX = pointX;
        displayObject->pointY = pointY;
        Ov002_ResourceNodeCallback(subsystem->displayObject);
        if (subsystem->flags.finished) {
            Tween_Configure(subsystem->tween, 0, 0, 0x5000, 0x12c);
            Tween_Start(subsystem->tween);
            subsystem->state = 2;
        }
        break;
    }
    case 2:
    {
        Ov022DisplayObject *displayObject;
        int pointX;
        int pointY;

        Tween_Sample(subsystem->tween, &value);
        Ov022_PlaceCornerMarkers(subsystem, value, point);
        displayObject = subsystem->displayObject;
        pointX = point->x;
        pointY = point->y;
        displayObject->pointX = pointX;
        displayObject->pointY = pointY;
        Ov002_ResourceNodeCallback(subsystem->displayObject);
        if (subsystem->flags.finished) {
            Tween_Configure(subsystem->tween, 0, subsystem->tweenStart,
                          subsystem->tweenTarget, 0x12c);
            Tween_Start(subsystem->tween);
        }
        break;
    }
    }
    Ov002_ReaimActor((int)object, 0);
}
