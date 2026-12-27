#ifndef GAME_VBLANK_H
#define GAME_VBLANK_H

typedef struct unk_struct_RegisterNamedTask VBlankCallbackEntry;

struct unk_struct_RegisterNamedTask {
    int active;
    char name[16];
    void (*callback)(void);
    VBlankCallbackEntry *next;
    VBlankCallbackEntry *previous;
};
extern VBlankCallbackEntry data_027e0090[4];
extern VBlankCallbackEntry *data_027e008c;
#endif
