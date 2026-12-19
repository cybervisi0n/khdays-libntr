/* Sets the orbit angle, recomputes the camera position and re-aims. */



#include "game/object_system.h"
#include "nitro/fx/fx.h"

typedef struct {
    int radius;
    int angle;
    int verticalTargetOffset;
} Ov002OrbitParams;

typedef struct {
    char pad00[0x14];
    VecFx32 base;                  /* +0x14 */
    VecFx32 position;              /* +0x20 */
    char pad2c[0x28];
    Ov002OrbitParams orbit;         /* +0x54 */
    int verticalOffset;            /* +0x60 */
    VecFx32 computed;              /* +0x64 */
    char pad70[0x10];
    int appliedAngle;              /* +0x80 */
} Ov002MotionState;


extern const short data_0203d210[];

extern int Ov002_TickCameraTransition(struct unk_struct_RunClassConstructor *actor);
extern void Ov002_ReaimActor(struct unk_struct_RunClassConstructor *actor, int reaim);

static inline int Local_FX_Mul(int a, int b)
{
    return (int)(((long long)a * b + 0x800) >> 12);
}

static inline void VEC_Copy(VecFx32 *destination, const VecFx32 *source)
{
    *destination = *source;
}

void Ov002_Camera_SetOrbitAngle(struct unk_struct_RunClassConstructor *actor, int angle)
{
    int tableIndex;
    Ov002MotionState *motion;
    int computedX;
    int computedY;
    int computedZ;
    int cosOffset;

    motion = actor->aux;
    motion->orbit.angle = angle;
    tableIndex = (motion->orbit.angle >> 4) * 2;
    cosOffset = Local_FX_Mul(data_0203d210[tableIndex + 1], motion->orbit.radius);
    computedX = motion->base.x +
                Local_FX_Mul(data_0203d210[tableIndex], motion->orbit.radius);
    computedZ = motion->base.z + cosOffset;
    computedY = motion->base.y + motion->orbit.verticalTargetOffset;
    motion->computed.x = computedX;
    motion->computed.y = computedY;
    motion->computed.z = computedZ;
    motion->appliedAngle = motion->orbit.angle;
    VEC_Copy(&motion->position, &motion->computed);

    Ov002_TickCameraTransition(actor);
    Ov002_ReaimActor(actor, 1);
}
