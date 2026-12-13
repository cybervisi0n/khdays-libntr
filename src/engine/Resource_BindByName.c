#pragma thumb on
#include "nitro/mi/memory.h"
#include "nnsys/g2d/g2d_Font.h"
extern int Archive_LoadFile(char *name, int kind);

/* Zero a 0xc-byte handle, bind the Archive_LoadFile(name,0xe) resource at handle[2],
 * then run NNS_G2dFontInitUTF16 on it. */
void Resource_BindByName(void *pHandle, void *pName) {
    unsigned int *handle = (unsigned int *)pHandle;
    char *name = (char *)pName;
    MI_CpuFill8(handle, 0, 0xc);
    handle[2] = Archive_LoadFile(name, 0xe);
    NNS_G2dFontInitUTF16((NNSG2dFont *)handle, (void *)handle[2]);
}
