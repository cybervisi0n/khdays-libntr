#include "game/ov002.h"
#include "nitro/os/common/tick.h"





extern unsigned long long func_02020368(unsigned long long dividend, unsigned long long divisor);
extern void Ov002_DrawTileCursor2x2(int nPhase);
extern void Ov002_UploadHudTileRow(void);

/* Flip the blink phase once the interval has elapsed, then remember the tick
 * and drain any pending work. */
void Ov002_TickBlink(void)
{
    unsigned long long nNow;
    Ov002BlinkState *pBlink;

    nNow = OS_GetTick();
    pBlink = data_ov002_0207fa18.state;

    if (func_02020368((nNow - pBlink->nLastTick) << 6, 0x82ea) > 0x12c) {
        pBlink->nPhase ^= 1;
        Ov002_DrawTileCursor2x2(data_ov002_0207fa18.state->nPhase);
        pBlink = data_ov002_0207fa18.state;
        pBlink->nLastTick = nNow;
    }

    if (pBlink->pTileData != 0) {
        Ov002_UploadHudTileRow();
    }
}
