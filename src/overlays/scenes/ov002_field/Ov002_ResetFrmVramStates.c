/* Resets the frame texture and palette VRAM managers. */

#include "nnsys/gfd/VramManager/gfd_FramePlttVramMan.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"





void Ov002_ResetFrmVramStates(int arg0) {
    (void)arg0;
    NNS_GfdResetFrmTexVramState();
    NNS_GfdResetFrmPlttVramState();
}
