/*
 * Obj_LinkNode - insert a node into the object registry, keeping the doubly-linked list
 * (gObjSystem, head at [3]; prev at +8, next at +0xc) ordered by the node's 16-bit key (+0x10)
 * and the hash bucket table (gObjKeyBuckets, 64 keys) pointing at the first node of each key.
 * An empty registry just takes the node. A node whose key already has nodes goes after the last of
 * them (the bucket keeps its head). Otherwise the node becomes its bucket's head and is linked
 * before the first node of the next used key and after the last node of the previous used key
 * (becoming the list head when there is none). Counterpart of Obj_UnlinkNode (Obj_UnlinkNode).
 * Codegen: built with `opt_common_subs off` (push/pop scoped) and `prev` declared first; with CSE on
 * (or another order) the next/prev/cur registers rotate.
 */

#include "game/object_system.h"

#pragma push
#pragma opt_common_subs off
void Obj_LinkNode(struct unk_struct_RunClassConstructor *node)
{
    unsigned int key = node->classId;
    struct unk_struct_RunClassConstructor *prev;
    struct unk_struct_RunClassConstructor *cur;
    struct unk_struct_RunClassConstructor *next;
    int k;

    if (gObjSystem.head == 0) {
        gObjSystem.head = node;
        node->prev = 0;
        node->next = 0;
        gObjKeyBuckets[key] = node;
        return;
    }
    next = 0;
    prev = 0;
    cur = gObjKeyBuckets[key];
    if (cur != 0) {
        while ((next = cur->next) != 0 && next->classId == key) {
            cur = next;
        }
        prev = cur;
        goto link;
    }
    for (k = key + 1; k < 0x40; k++) {
        if (gObjKeyBuckets[k] != 0) {
            next = gObjKeyBuckets[k];
            break;
        }
    }
    for (k = key - 1; k >= 0; k--) {
        cur = gObjKeyBuckets[k];
        if (cur != 0) {
            struct unk_struct_RunClassConstructor *nx;

            while ((nx = cur->next) != 0 && nx->classId == k) {
                cur = nx;
            }
            prev = cur;
            break;
        }
    }
    gObjKeyBuckets[key] = node;
link:
    node->next = next;
    node->prev = prev;
    if (next != 0) {
        next->prev = node;
    }
    if (prev != 0) {
        prev->next = node;
    } else {
        gObjSystem.head = node;
    }
}
#pragma pop
