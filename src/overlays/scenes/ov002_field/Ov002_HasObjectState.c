#include "game/ov002.h"
/* Whether the object state block exists. */



int Ov002_HasObjectState(void) {
    return data_ov002_0207fa18.state != 0;
}
