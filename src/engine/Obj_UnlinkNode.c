/*
 * Obj_UnlinkNode - remove a node from the object registry: a global doubly-linked list
 * (gObjSystem, head at +0xc) and a hash bucket table (gObjKeyBuckets, indexed by the node's
 * 16-bit key at node+0x10). If the node is the list head, advance the head to node->next (+0xc). If
 * it heads its hash bucket, replace the bucket with node->next when that successor shares the key,
 * else clear the bucket. Finally splice it out of the doubly-linked list (prev at +8, next at +0xc).
 *
 * ARM. Matching notes: the inner replace/clear is written positive (`if (next != 0 && next->key ==
 * key) bucket = next; else bucket = 0;`) so mwcc predicates the single replace store instead of
 * branching both arms; and the bucket-head test caches the loaded bucket value in a local
 * (`bkt = tbl[key]; if (bkt == node)`) so it lands in the register the compare reads first.
 */

#include "game/object_system.h"

void Obj_UnlinkNode(struct unk_struct_RunClassConstructor *node)
{
    unsigned int key;
    struct unk_struct_RunClassConstructor *next;
    struct unk_struct_RunClassConstructor *bkt;

    key = node->classId;
    if (gObjSystem.head == node) {
        gObjSystem.head = node->next;
    }
    bkt = gObjKeyBuckets[key];
    if (bkt == node) {
        next = node->next;
        if (next != 0 && next->classId == key) {
            gObjKeyBuckets[key] = next;
        } else {
            gObjKeyBuckets[key] = 0;
        }
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
}
