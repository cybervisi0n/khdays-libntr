/* Removes and frees every entry of the menu's list. */


#include <stdint.h>
#include "nnsys/fnd/list.h"
extern void Ov025_ListRemoveAndFree();
extern int data_ov025_020b5744;

void Ov025_DestroyAllRegistryEntries(void) {
    intptr_t e = (intptr_t)NNS_FndGetNextListObject((void *)(*(int *)((char *)&data_ov025_020b5744 + 4) + 0x9660), 0);
    if (e != 0) {
        do {
            intptr_t next = (intptr_t)NNS_FndGetNextListObject((void *)(*(int *)((char *)&data_ov025_020b5744 + 4) + 0x9660), (void *)(intptr_t)e);
            Ov025_ListRemoveAndFree(e);
            e = next;
        } while (e != 0);
    }
}
