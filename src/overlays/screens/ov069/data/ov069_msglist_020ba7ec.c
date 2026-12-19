/* ov069 .rodata 0x020ba7ec-0x020ba7f8: message-list initialiser. */

#include "game/ov302.h"

extern char gOv069UiCmMslPath_2;  /* "UI/cm/msl_&.msi.z" */

/* Read by Ov069_TallyMissionRecords. */
const struct unk_struct_ov302_init data_ov069_020ba7ec = { &gOv069UiCmMslPath_2, 0, 4 };
