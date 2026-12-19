/* Returns a sound handle entry to the free pool: unlinks it from the active list (fixing the tail)
 * and pushes it on the free list, marking it unused. */

#include "game/sound_context.h"

void ScriptPool_FreeSlot(void *ptr) {
    SoundNode *node = ptr;
    SoundCtx *ctx = gSoundMgr;

    {
        SoundNode *tail = ctx->activeNode;
        if (tail == node) {
            ctx->activeNode = tail->next;
        }
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    node->next = ctx->freeNode;
    node->prev = 0;
    if (ctx->freeNode != 0) {
        ctx->freeNode->prev = node;
    }
    ctx->freeNode = node;
    node->flags = 0;
}
