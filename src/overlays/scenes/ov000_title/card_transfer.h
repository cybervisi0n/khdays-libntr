#ifndef OV000_CARD_TRANSFER_H
#define OV000_CARD_TRANSFER_H

#include "nitro/os/common/thread.h"

#ifndef SDK_BUILD_LINUX
typedef struct unk_struct_ov000_card_thread {
    unsigned char osThread[0x2c0];
    int paramA;
    int paramC;
    int paramB;
    int result;
} Ov000CardThread;
#endif

typedef struct unk_struct_ov000_card_transfer {
    unsigned char blockCounter;
    unsigned char slot;
    unsigned char pad02[2];
    int resultCode;
#ifdef SDK_BUILD_LINUX
    BOOL resultReady;
#else
    Ov000CardThread *thread;
#endif
} Ov000CardTransfer;

#ifdef SDK_BUILD_LINUX
void Ov000_StartCardThread(int offset, void *buffer, int size);
#endif

#endif
