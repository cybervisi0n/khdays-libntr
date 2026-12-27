/* Registers a named frame task: fills a free entry of the four-entry task table with the name and
 * callback and links it at the end of the task chain (with interrupts masked). */



#include "game/vblank.h"
#include "nitro/os/common/interrupt.h"
#include <string.h>

void RegisterNamedTask(int unused, const char *name, void (*callback)(void)) {
    VBlankCallbackEntry *tail = data_027e008c;
    VBlankCallbackEntry *slot = data_027e0090;
    while (tail && tail->next) tail = tail->next;
    while (slot < data_027e0090 + 4 && slot->active) ++slot;
    if (slot == data_027e0090 + 4) return;
    strncpy(slot->name, name, sizeof(slot->name) - 1);
    slot->name[sizeof(slot->name) - 1] = 0;
    slot->active = 1;
    slot->callback = callback;
    slot->next = 0;
    OS_DisableIrqMask(1);
    slot->previous = tail;
    if (tail) tail->next = slot;
    else data_027e008c = slot;
    OS_EnableIrqMask(1);
}
