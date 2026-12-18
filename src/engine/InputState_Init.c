/* Clears the input state words and the 0x30-byte input buffer; returns 1. */

extern void INITi_CpuClear32_0x01ff86fc(unsigned int data, void *dst, unsigned int size);
extern unsigned short gPadHeld;
extern unsigned short gPadPrevious;
extern unsigned short gPadPressed;
extern int gPadPressTimes[];

int InputState_Init(void)
{
    gPadPrevious = 0;
    gPadPressed = 0;
    gPadHeld = 0;
    INITi_CpuClear32_0x01ff86fc(0, gPadPressTimes, 0x30);
    return 1;
}
