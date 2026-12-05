/* Whether list index of the context has any item. */



int Ov008_ListHasItems(void *context, int index)
{
    int result = 0;

    if (NNS_FndGetNextListObject((char *)context + 0x304 + index * 12, result) != 0) {
        result = 1;
    }

    return result;
}
