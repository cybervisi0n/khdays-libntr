/* True when the GameSession singleton pointer (data_0204c228) is non-null. Session_Destroy clears
 * that pointer. */

#include "game/session.h"

int Session_Exists(void) {
    return data_0204c228 != 0;
}
