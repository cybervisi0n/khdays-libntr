/* Stores a word into a global array. */

extern void *data_020425ec[];

void StoreGlobalArrayEntry(int index, void *value) {
    data_020425ec[index] = value;
}
