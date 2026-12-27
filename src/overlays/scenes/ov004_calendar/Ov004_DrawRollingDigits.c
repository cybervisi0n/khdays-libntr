#ifdef SDK_BUILD_LINUX
#include "calendar.h"
#include "nnsys/g3d/glbstate.h"
#include "nnsys/g3d/sbc.h"

void Ov004_DrawRollingDigits(void)
{
    Ov004Context *ctx = data_ov004_02051384;
    VecFx32 target = {0, 0, 0}, eye = {0, 0, 100 * FX32_ONE}, up = {0, FX32_ONE, 0};
    NNS_G3dGlbOrtho(0x3b33, -0x3b33, -0x4d9a, 0x4d9a, FX32_ONE, 1000 * FX32_ONE);
    NNS_G3dGlbLookAt(&eye, &up, &target);
    for (int i = 0; i < ctx->digitDrawCount; ++i) {
        ModelInst *glyph = ctx->digitDrawGlyphs[i];
        if (!glyph->resMdl) continue;
        glyph->scale.x = glyph->scale.y = glyph->scale.z = 0x5e3;
        NNS_G3dGlbSetBaseRot(&glyph->rot);
        NNS_G3dGlbSetBaseTrans(&ctx->digitDrawPositions[i]);
        NNS_G3dGlbSetBaseScale(&glyph->scale);
        NNS_G3dGlbFlush();
        NNS_G3dDraw(&glyph->renderObj);
    }
}
#else
/* Draws the calendar's rolling day digits. */

#include "nitro/types.h"
#include "nitro/fx/fx.h"

typedef struct {
    unsigned char opaque000[0xa4];
    VecFx32 position;
    VecFx32 scale;
    unsigned char opaque0bc[0x48];
    u16 color;
    u16 opaque106;
} Ov004DigitGlyph;
typedef struct {
    int projection[4];
    int farPlane;
    VecFx32 target, pos, up;
} CamActor;
typedef struct {
    Ov004DigitGlyph digitGlyphs[10];
    int digitDrawCount;
    Ov004DigitGlyph *digitDrawGlyphs[6];
    VecFx32 digitDrawPositions[6];
    u16 digitDrawColors[6];
    CamActor digitCamera;
} Ov004Context;
extern Ov004Context *data_ov004_02051384;
extern void Camera_CommitMatricesEx(CamActor *actor, int top, int bottom, int left, int right);
extern void Widget_SetTagWord(Ov004DigitGlyph *glyph, u16 color);
extern void Scene_DrawNode(Ov004DigitGlyph *glyph);

void Ov004_DrawRollingDigits(void)
{
    int i;
    Ov004DigitGlyph *glyph;
    Camera_CommitMatricesEx(&data_ov004_02051384->digitCamera, 0x3b33, -0x3b33, -0x4d9a, 0x4d9a);
    for (i = 0; i < data_ov004_02051384->digitDrawCount; i++) {
        glyph = data_ov004_02051384->digitDrawGlyphs[i];
        glyph->scale.x = glyph->scale.y = glyph->scale.z = 0x5e3;
        data_ov004_02051384->digitDrawGlyphs[i]->position = data_ov004_02051384->digitDrawPositions[i];
        Widget_SetTagWord(data_ov004_02051384->digitDrawGlyphs[i], data_ov004_02051384->digitDrawColors[i]);
        Scene_DrawNode(data_ov004_02051384->digitDrawGlyphs[i]);
    }
}


#endif
