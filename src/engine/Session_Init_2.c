/* Binds the session work, lays out the packet slots, clears the counters, installs the message
 * queue and the mode's send hook; returns the idle step. */

#include "nitro/types.h"

#include "game/session.h"

extern PacketCtx *NNSi_FndGetCurrentRootHeap(void);
extern u32 Session_GetLinkMode(void);
extern void Session_LayoutPacketSlots(u32 linkMode);
extern void MsgQueue_Init(void);
extern int Ov105_WM_SetPortCallback(unsigned short port, void (*callback)(void *), void *arg);
extern void SubmitEntryIfActive(int arg0);
extern void DrawTileIfReady(int arg0);
extern void EffectList_StepIfIdle(void);


void (*Session_Init_2(void))(void)
{
    PacketCtx *p;
    u32 r;
    int i;

    p = NNSi_FndGetCurrentRootHeap();
    data_0204c22c = p;
    Session_LayoutPacketSlots(Session_GetLinkMode());
    p->request = 0;
    p->state = 0;
    for (i = 0; i < 20; i++) {
        p->handlers[i] = 0;
    }
    MsgQueue_Init();
    r = Session_GetLinkMode();
    switch (r) {
    case 2:
        Ov105_WM_SetPortCallback(12, (void (*)(void *))SubmitEntryIfActive, 0);
        break;
    case 3:
        Ov105_WM_SetPortCallback(12, (void (*)(void *))DrawTileIfReady, 0);
        break;
    }
    p->moviePlaying = 0;
    return EffectList_StepIfIdle;
}
