/* Sorts an NNS FND list with a merge sort: splits it at the middle (slow/fast walk), sorts both
 * halves and merges them with the comparison. */

#include "nnsys/fnd/list.h"

#include "nitro/types.h"

typedef int (*NNSFndCompare)(void *left, void *right);

extern void Ov025_MergeSortedLists(NNSFndList *destination,
                                NNSFndList *leftList,
                                NNSFndList *rightList,
                                NNSFndCompare compare);

void Ov025_MergeSortList(NNSFndList *list, NNSFndCompare compare)
{
    void *slow;
    void *fast;
    u16 leftCount;
    NNSFndList leftList;
    NNSFndList rightList;

    slow = NNS_FndGetNextListObject(list, 0);
    if (slow == 0) {
        return;
    }
    fast = NNS_FndGetNextListObject(list, slow);
    if (fast == 0) {
        return;
    }

    fast = NNS_FndGetNextListObject(list, fast);
    leftCount = 1;
    while (fast != 0) {
        slow = NNS_FndGetNextListObject(list, slow);
        fast = NNS_FndGetNextListObject(list, fast);
        if (fast != 0) {
            fast = NNS_FndGetNextListObject(list, fast);
        }
        leftCount++;
    }

    leftList = *list;
    rightList = *list;

    rightList.headObject = NNS_FndGetNextListObject(list, slow);
    *(void **)((char *)rightList.headObject + rightList.offset) = 0;
    rightList.numObjects = (u16)(list->numObjects - leftCount);
    leftList.tailObject = slow;
    ((NNSFndLink *)((char *)slow + leftList.offset))->nextObject = 0;
    leftList.numObjects = leftCount;

    Ov025_MergeSortList(&leftList, compare);
    Ov025_MergeSortList(&rightList, compare);

    list->headObject = 0;
    list->tailObject = 0;
    list->numObjects = 0;
    Ov025_MergeSortedLists(list, &leftList, &rightList, compare);
}
