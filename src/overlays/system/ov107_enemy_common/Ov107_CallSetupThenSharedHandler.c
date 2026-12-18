/* Two-step teardown: FS_EndOverlay(param_1) then FS_UnloadOverlayImage(param_1). */

#include "nitro/fs/file.h"
#include "nitro/fs/overlay.h"



void Ov107_CallSetupThenSharedHandler(int param_1) {
    FS_EndOverlay((FSOverlayInfo *)param_1);
    FS_UnloadOverlayImage((FSOverlayInfo *)param_1);
}
