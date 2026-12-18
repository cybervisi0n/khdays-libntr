/* Adds amt and ORs flag into the list node with this key; appends a new 28-byte node when none
 * exists. */

#include "nnsys/fnd/list.h"


extern void *NNSi_FndAllocFromDefaultExpHeap();

typedef struct Node {
    int field0;
    int field4;
    int field8;
    int field12;
} Node;

typedef struct Obj {
    int pad0[8];
    int list32;
} Obj;

void Ov000_AccumulateKeyed(Obj *obj, int key, int amt, int flag) {
    Node *node;

    node = (Node *)NNS_FndGetNextListObject((NNSFndList *)(long)(&obj->list32), (void *)(long)(0));
    if (node != 0) {
        for (;;) {
            if (node->field0 == key) {
                node->field4 += amt;
                node->field8 |= flag;
                break;
            }
            node = (Node *)NNS_FndGetNextListObject((NNSFndList *)(long)(&obj->list32), (void *)(long)(node));
            if (node == 0) {
                break;
            }
        }
    }

    if (node != 0) {
        return;
    }

    node = (Node *)NNSi_FndAllocFromDefaultExpHeap(28);
    node->field0 = key;
    node->field4 = amt;
    node->field8 = flag;
    node->field12 = 0;
    NNS_FndAppendListObject((NNSFndList *)(long)(&obj->list32), (void *)(long)(node));
}
