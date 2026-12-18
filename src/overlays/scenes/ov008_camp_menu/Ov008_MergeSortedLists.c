/* Merges two sorted lists into the destination list with the comparison function. */

#include "nnsys/fnd/list.h"

#include "nitro/types.h"

typedef int (*NNSFndCompare)(void *left, void *right);




void Ov008_MergeSortedLists(NNSFndList *destination, NNSFndList *leftList,
                            NNSFndList *rightList, NNSFndCompare compare)
{
    void *left;
    void *right;

    while (1) {
        left = NNS_FndGetNextListObject(leftList, 0);
        right = NNS_FndGetNextListObject(rightList, 0);
        if (left == 0) {
            right = NNS_FndGetNextListObject(rightList, 0);
            if (right != 0) {
                *(void **)((char *)destination->tailObject +
                           destination->offset + offsetof(NNSFndLink, nextObject)) = right;
                *(void **)((char *)right + rightList->offset) =
                    destination->tailObject;
                destination->tailObject = rightList->tailObject;
                destination->numObjects =
                    (u16)(destination->numObjects + rightList->numObjects);
            }
            break;
        } else if (right == 0) {
            left = NNS_FndGetNextListObject(leftList, 0);
            if (left != 0) {
                *(void **)((char *)destination->tailObject +
                           destination->offset + offsetof(NNSFndLink, nextObject)) = left;
                *(void **)((char *)left + leftList->offset) =
                    destination->tailObject;
                destination->tailObject = leftList->tailObject;
                destination->numObjects =
                    (u16)(destination->numObjects + leftList->numObjects);
            }
            break;
        } else if (compare(left, right) != 0) {
            NNS_FndRemoveListObject(rightList, right);
            NNS_FndAppendListObject(destination, right);
        } else {
            NNS_FndRemoveListObject(leftList, left);
            NNS_FndAppendListObject(destination, left);
        }
    }
}
