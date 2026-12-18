/* Clear the pause callbacks, their arguments and the display flags. */
extern void (*gPauseHooks[3])(void *);
extern void *gPauseHookArgs[3];
extern unsigned char gPauseMode[];

int Callbacks_Init(void)
{
    for (int i = 0; i < 3; ++i) {
        gPauseHooks[i] = 0;
        gPauseHookArgs[i] = 0;
    }
    gPauseMode[0] = 0;
    gPauseMode[1] = 0;
    return 1;
}
