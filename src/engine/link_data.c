/* Storage for game state and data still missing from the decompilation.
 * Unrecovered tables are zero-initialized placeholders. The surrounding code
 * still contains DS offsets and needs a separate host-layout pass.
 */
#include <nitro.h>
#include "game/actor_record.h"
#include "game/boot_state.h"
#include "game/object_system.h"
#include "game/scene_control.h"
#include "nnsys/gfd/VramTransferMan/gfd_VramTransferManager.h"

#ifdef SDK_CW
#define LINK_DATA_ALIGN(size) ATTRIBUTE_ALIGN(size)
#else
#define LINK_DATA_ALIGN(size) _Alignas(size)
#endif

typedef struct VBlankCallbackEntry VBlankCallbackEntry;

struct VBlankCallbackEntry {
    int active;
    char name[16];
    void (*callback)(void);
    VBlankCallbackEntry *next;
    VBlankCallbackEntry *previous;
};

const u8 data_02041c48[128] = {0};
int data_020422b8;
struct unk_struct_main data_020442a0;
int data_02047390;
LINK_DATA_ALIGN(8) u8 data_0204739c[0x44];
MtxFx43 data_020473e0;
MtxFx33 data_02047428;
VecFx32 data_0204744c;
VecFx32 data_02047458;
VecFx32 data_020475ac[2];
VecFx32 data_020475b8;
VecFx32 data_020475c4;
void (*data_0204bc08)(const void *, u32, u32);
void (*data_0204bc0c)(void);
OSMessageQueue data_0204bc1c;
OSMessage data_0204bc3c[32];
OSThread data_0204bcbc;
LINK_DATA_ALIGN(8) struct unk_struct_Scene_ClearPending data_0204bda4;
LINK_DATA_ALIGN(8) u8 data_0204bdbc[0x48];
u32 data_0204be04;
void *data_0204be08[2];
u16 data_0204be10;
void *data_0204be14;
u64 data_0204be1c;
NNSGfdVramTransferTask data_0204be24[32];
LINK_DATA_ALIGN(8) u32 data_0204c168[10];
LINK_DATA_ALIGN(8) u32 data_0204c174[6];
LINK_DATA_ALIGN(8) u8 data_0204c1c4[0x30];
void *data_0204c1f4;
LINK_DATA_ALIGN(8) u8 data_0204c1f8[0x14];
void *data_0204c20c[2];
u8 data_0204c214[2];
void *data_0204c228;
void *data_0204c22c;
void *data_0204c238;
LINK_DATA_ALIGN(8) u8 data_0204c240[0x30];
LINK_DATA_ALIGN(8) u8 data_0204c248[0xc];
LINK_DATA_ALIGN(8) u8 data_0204c254[0x1c];
LINK_DATA_ALIGN(8) u8 data_0204c270[0x8];
LINK_DATA_ALIGN(8) u8 data_0204c278[0x58];
int data_0204c2d0;
LINK_DATA_ALIGN(8) u8 data_0204c2f0[0x10];
LINK_DATA_ALIGN(8) u8 data_0204c300[0x2c];
LINK_DATA_ALIGN(8) u8 data_0204c32c[0x14];
LINK_DATA_ALIGN(8) u8 data_0204c340[0x98];
LINK_DATA_ALIGN(8) u8 data_0204c3d8[0x44];
LINK_DATA_ALIGN(8) u8 data_0204c41c[0xbc];
LINK_DATA_ALIGN(8) u8 data_0204c4d8[0x24];
u8 data_0204c4f1;
u8 data_0204c4f2;
u8 data_0204c4f3;
int data_0204c4fc;
LINK_DATA_ALIGN(8) u8 data_0204c500[0x90];
LINK_DATA_ALIGN(8) u8 data_0204c590[0xec];
LINK_DATA_ALIGN(8) u8 data_0204c67c[0x4];
LINK_DATA_ALIGN(8) u8 data_0204c680[0x10];
int data_0204c690;
LINK_DATA_ALIGN(8) u8 data_0204c6a0[0x14];
LINK_DATA_ALIGN(8) u8 data_0204c6b4[0x60];
LINK_DATA_ALIGN(8) u8 data_0204c714[0x1e];
LINK_DATA_ALIGN(8) u8 data_0204c732[0x4a];
LINK_DATA_ALIGN(8) u8 data_0204c77c[0x8];
LINK_DATA_ALIGN(8) u8 data_0204c784[0x20];
LINK_DATA_ALIGN(8) u8 data_0204c7a4[0x14];
LINK_DATA_ALIGN(8) u8 data_0204c7b8[0x60];
LINK_DATA_ALIGN(8) u8 data_0204c818[0x280];
LINK_DATA_ALIGN(8) u8 data_0204ca98[0x10];
int data_0204caa8;
int data_0204caac;
LINK_DATA_ALIGN(8) u8 data_027e0060[0x4];
u16 data_027e0064;
u16 data_027e0068;
u8 data_027e0080;
int data_027e0088;
VBlankCallbackEntry *data_027e008c;
VBlankCallbackEntry data_027e0090[4];

void VBlank_ResetState(void)
{
    data_027e0088 = 0;
    data_027e008c = NULL;
    MI_CpuClear8(data_027e0090, sizeof(data_027e0090));
}

LINK_DATA_ALIGN(16) u8 data_027e0350[0x240];
void *data_027e06e0;
LINK_DATA_ALIGN(8) u8 data_027e06e4[0x100];
struct unk_struct_Actor_GetRecord data_027e0764;
LINK_DATA_ALIGN(8) u8 data_027e07fc[0x100];

void *data_ov000_0205ac20;
void *data_ov000_0205ac24;
void *data_ov000_0205ac28;
#ifdef SDK_BUILD_LINUX
#include "../overlays/scenes/ov000_title/card_transfer.h"
Ov000CardTransfer data_ov000_0205ac2c;
#else
LINK_DATA_ALIGN(8) u8 data_ov000_0205ac2c[0xc];
#endif
int data_ov000_0205ac38;
int data_ov000_0205ac3c;

const u16 data_ov002_0207e9f4_default[16] = {0};
const VecFx32 data_ov002_0207ef80_offsets[8] = {0};
int data_ov002_0207f600;
int data_ov002_0207f608;
int data_ov002_0207f60c;
int data_ov002_0207f610;
int data_ov002_0207f614;
void *data_ov002_0207f618;
void *data_ov002_0207f61c;
void *data_ov002_0207f620;
int data_ov002_0207f624;
int data_ov002_0207f628;
LINK_DATA_ALIGN(8) u8 data_ov002_0207f62c[0x8];
void *data_ov002_0207f634;
int data_ov002_0207f638;
LINK_DATA_ALIGN(8) u8 data_ov002_0207f63c[0x60];
LINK_DATA_ALIGN(8) u8 data_ov002_0207f69c[0x300];
int data_ov002_0207f99c;
LINK_DATA_ALIGN(8) u8 data_ov002_0207f9a0[0x4];
LINK_DATA_ALIGN(8) u8 data_ov002_0207f9a4[0x4];
LINK_DATA_ALIGN(8) u8 data_ov002_0207f9a8[0x8];
int data_ov002_0207f9b0;
int data_ov002_0207f9f0;
void *data_ov002_0207f9f4;
int data_ov002_0207f9f8;
void *data_ov002_0207f9fc;
int data_ov002_0207fa00;
void *data_ov002_0207fa04;
void *data_ov002_0207fa08;
int data_ov002_0207fa0c;
void *data_ov002_0207fa10;
int data_ov002_0207fa14;
LINK_DATA_ALIGN(8) u8 data_ov002_0207fa18[0x8];
LINK_DATA_ALIGN(8) u8 data_ov002_0207fa20[0x8];
LINK_DATA_ALIGN(8) u8 data_ov002_0207fa28[0x100];

LINK_DATA_ALIGN(8) u8 data_ov003_0204f9a0[0x100];

void *data_ov004_02051380;
void *data_ov004_02051384;

int data_ov005_0205b800;
LINK_DATA_ALIGN(8) u8 data_ov005_0205b804[0x4];
void *data_ov005_0205b808;
void *data_ov005_0205b80c;
void *data_ov005_0205b810;
LINK_DATA_ALIGN(8) u8 data_ov005_0205b814[0x24];
LINK_DATA_ALIGN(8) u8 data_ov005_0205b838[0x24];
LINK_DATA_ALIGN(8) u8 data_ov005_0205b85c[0x74];
int data_ov005_0205b8d0;

int data_ov006_020565e0;
LINK_DATA_ALIGN(8) u8 data_ov006_020565e4[0x1c];
LINK_DATA_ALIGN(8) u8 data_ov006_02056600[0x60];
void *data_ov006_02056660;
int data_ov006_02056664;
int data_ov006_02056668;

int data_ov007_0204d420;

void *data_ov009_020563e0;
LINK_DATA_ALIGN(8) u8 data_ov009_020563e4[0x10];
LINK_DATA_ALIGN(8) u8 data_ov009_020563ec[0x8];
int data_ov009_020563f4;
LINK_DATA_ALIGN(8) u8 data_ov009_020563f8[0x100];

int data_ov012_0205cb20;
LINK_DATA_ALIGN(8) u8 data_ov012_0205cb24[0x100];

int data_ov018_0207fa60;

void *data_ov021_02080f40;

LINK_DATA_ALIGN(8) u8 data_ov022_020b2e60[0xc];
u8 data_ov022_020b2e6c;
int data_ov022_020b2e74;
LINK_DATA_ALIGN(8) u8 data_ov022_020b2e78[0x8];
LINK_DATA_ALIGN(8) u8 data_ov022_020b2e80[0x20];
int data_ov022_020b2ea0;
int data_ov022_020b2ea4;
int data_ov022_020b2ea8;
int data_ov022_020b2eac;
u8 data_ov022_020b2eb0;
u8 data_ov022_020b2eb4;
int data_ov022_020b2eb8;
LINK_DATA_ALIGN(8) u8 data_ov022_020b2ec0[0x100];

int data_ov023_0208a780;
LINK_DATA_ALIGN(8) u8 data_ov023_0208a784[0x8];
int data_ov023_0208a78c;
LINK_DATA_ALIGN(8) u8 data_ov023_0208a790[0x10];
LINK_DATA_ALIGN(8) u8 data_ov023_0208a7a0[0x38];
int data_ov023_0208a7c0;

#ifndef SDK_ARM9
LINK_DATA_ALIGN(8) u8 data_ov024_0208c8c4[0x1000];
#endif
LINK_DATA_ALIGN(8) u8 data_ov024_02093a20[0x8];
LINK_DATA_ALIGN(8) u8 data_ov024_02093a28[0x4];
LINK_DATA_ALIGN(8) u8 data_ov024_02093a2c[0x10];
LINK_DATA_ALIGN(8) u8 data_ov024_02093a3c[0x18];
LINK_DATA_ALIGN(32) u8 data_ov024_02093a48[0x8100];
u32 data_ov024_0209bb30[7];

int data_ov025_020b5740;
LINK_DATA_ALIGN(8) u8 data_ov025_020b5744[0x10];
LINK_DATA_ALIGN(8) u8 data_ov025_020b574c[0x8];
int data_ov025_020b5754;
LINK_DATA_ALIGN(8) u8 data_ov025_020b5758[0x4];
int data_ov025_020b575c;
LINK_DATA_ALIGN(8) u8 data_ov025_020b5760[0x100];

int data_ov026_02091360;
int data_ov026_02091364;
void *data_ov026_02091368;
void *data_ov026_0209136c;

void *data_ov030_020b5a00;

void *data_ov031_020b4dc0;

void *data_ov032_020b58c0;

void *data_ov033_020b4b80;

void *data_ov034_020b5660;

void *data_ov035_020b4ca0;

void *data_ov036_020b4f40;

void *data_ov037_020b4e20;

void *data_ov038_020b4ca0;

void *data_ov039_020b5600;

void *data_ov040_020b4b20;

void *data_ov041_020b4d00;

void *data_ov042_020b4800;

void *data_ov043_020b58e0;

void *data_ov044_020b5620;

void *data_ov045_020b4c20;

void *data_ov046_020b4b40;

void *data_ov047_020b4380;

void *data_ov048_020b4b80;

void *data_ov049_020b4d00;

void *data_ov050_020b75c0;

void *data_ov051_020b7380;

void *data_ov052_020b80c0;

void *data_ov053_020b7e60;

void *data_ov054_020b74a0;

void *data_ov055_020b7740;

void *data_ov056_020b7620;

void *data_ov057_020b74a0;

void *data_ov058_020b7e00;

void *data_ov059_020b7320;

void *data_ov060_020b7500;

void *data_ov061_020b7000;

void *data_ov062_020b80e0;

void *data_ov063_020b7e20;

void *data_ov064_020b7420;

void *data_ov065_020b7340;

void *data_ov066_020b6b80;

void *data_ov067_020b7380;

void *data_ov068_020b7500;

void *data_ov070_020b9ca0;

void *data_ov071_020b9a60;

void *data_ov072_020ba7a0;

void *data_ov073_020ba540;

void *data_ov074_020b9b80;

void *data_ov075_020b9e20;

void *data_ov076_020b9d00;

void *data_ov077_020b9b80;

void *data_ov078_020ba4e0;

void *data_ov079_020b9a00;

void *data_ov080_020b9be0;

void *data_ov081_020b96e0;

void *data_ov082_020ba500;

void *data_ov083_020b9b00;

void *data_ov084_020b9a20;

void *data_ov085_020b9260;

void *data_ov086_020b9a60;

void *data_ov087_020b9be0;

void *data_ov088_020bc360;

void *data_ov089_020bc120;

void *data_ov090_020bcc00;

void *data_ov091_020bc240;

void *data_ov092_020bc4e0;

void *data_ov093_020bc3c0;

void *data_ov094_020bc240;

void *data_ov095_020bcba0;

void *data_ov096_020bc0c0;

void *data_ov097_020bc2a0;

void *data_ov098_020bbda0;

void *data_ov099_020bcbc0;

void *data_ov100_020bc1c0;

void *data_ov101_020bc0e0;

void *data_ov102_020bb920;

void *data_ov103_020bc120;

void *data_ov104_020bc2a0;

u16 data_ov105_020bfa20;
LINK_DATA_ALIGN(8) u8 data_ov105_020c0520[0x80];
LINK_DATA_ALIGN(8) u8 data_ov105_020c0540[0x20];
LINK_DATA_ALIGN(8) u8 data_ov105_020c0560[0xc0];
LINK_DATA_ALIGN(8) u8 data_ov105_020c0580[0x40];
LINK_DATA_ALIGN(8) u8 data_ov105_020c05c0[0x100];

void *data_ov106_020b8b60;
int data_ov106_020b8b64;
int data_ov106_020b8b68;

LINK_DATA_ALIGN(8) u8 data_ov107_020cb628[0x8];
int data_ov107_020cbb00;
int data_ov107_020cbb04;
LINK_DATA_ALIGN(8) u8 data_ov107_020cbb08[0x18];
LINK_DATA_ALIGN(8) u8 data_ov107_020cbb20[0x78];
LINK_DATA_ALIGN(8) u8 data_ov107_020cbb98[0x108];
LINK_DATA_ALIGN(8) u8 data_ov107_020cbca0[0x100];

int data_ov108_020cbf40;

int data_ov109_020cdd60;

int data_ov110_020cfb80;

int data_ov111_020d19a0;

int data_ov112_020d37c0;

int data_ov113_020d55e0;

LINK_DATA_ALIGN(8) u8 data_ov237_020d1ce0[0x100];

LINK_DATA_ALIGN(8) u8 data_ov293_020d3660[0x100];

void *gEntityMgr;
void *gGameState;
int gMasterBrightness;
u16 gMissionNumber;
void *gMsgQueue;
LINK_DATA_ALIGN(8) struct unk_struct_RunClassConstructor *gObjKeyBuckets[64];
LINK_DATA_ALIGN(8) struct unk_struct_Obj_InitSystem gObjSystem;
void *gOv107ActorManager;
u16 gPadHeld;
u32 gPadPressTimes[12];
u16 gPadPressed;
LINK_DATA_ALIGN(8) u8 gPartyMembers[4][0x104];
void *gPartyState[3];
u8 gPauseAllowed;
void *gPauseHookArgs[3];
void (*gPauseHooks[3])(void *);
u32 gPauseMode;
int gSleepBlockCount;
void *gSoundMgr;
