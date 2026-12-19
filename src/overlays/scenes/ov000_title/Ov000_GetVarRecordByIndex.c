/* Returns the record with the given index from a list of length-prefixed variable-size records
 * (count at +4, first record at +8), or NULL when the index is out of range. */

#include "message_archive.h"

const void *Ov000_GetVarRecordByIndex(const Ov000MessageArchive *archive, int idx) {
    unsigned int count = archive->count;
    const u8 *p = archive->firstRecord;
    int i;
    if ((unsigned int)idx >= count) {
        return 0;
    }
    for (i = 0; i < idx; i++) {
        p += *(const int *)p;
    }
    return p + 4;
}
