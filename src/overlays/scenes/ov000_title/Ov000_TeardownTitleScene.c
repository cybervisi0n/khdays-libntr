extern char *NNSi_FndGetCurrentRootHeap(void);
#ifndef SDK_BUILD_LINUX
extern void TP_RequestAutoSamplingStopAsync(void);
extern void TP_WaitBusy(int a);
extern void TP_CheckError(int a);
#endif
extern void Obj_Release(char *p);
extern void ConstReturn1_2(char *p);
extern void NNSi_FndFreeFromDefaultHeap(void *p);
#ifdef SDK_BUILD_LINUX
#include "logo_linux.h"
#else
extern void ReleaseField74AndCleanup(char *p);
#endif
extern int GetLanguage(void);
extern void GameState_SetField(int id, int a, unsigned int b);
extern void *data_ov000_0205ac20;

/* Title teardown: stops the two sound channels, releases the layout and the animation block
 * (unless the "keep" flag is set), frees the scratch buffer and reports the exit reason. */
void Ov000_TeardownTitleScene(void) {
    char *heap = NNSi_FndGetCurrentRootHeap();
    TP_RequestAutoSamplingStopAsync();
    TP_WaitBusy(4);
    TP_CheckError(4);
#ifndef SDK_BUILD_LINUX
    if (*(int *)(heap + 0x4000 + 0xc40) == 0) {
        Obj_Release(heap + 0x1b0);
    }
    ConstReturn1_2(heap + 0x3e8 + 0x4800);
#endif
#ifdef SDK_BUILD_LINUX
    Ov000LogoState *logo = (Ov000LogoState *)heap;
    if (logo->cellArchive != NULL) {
        NNSi_FndFreeFromDefaultHeap(logo->cellArchive);
    }
    if (logo->tilesArchive != NULL) {
        NNSi_FndFreeFromDefaultHeap(logo->tilesArchive);
    }
    if (logo->model.resList != NULL) {
        ReleaseField74AndCleanup(&logo->model);
    }
#else
    NNSi_FndFreeFromDefaultHeap(*(void **)(heap + 0x14c));
    ReleaseField74AndCleanup(heap + 0xc);
#endif
    GameState_SetField(0x2011, 3, (unsigned short)GetLanguage());
    data_ov000_0205ac20 = 0;
}
