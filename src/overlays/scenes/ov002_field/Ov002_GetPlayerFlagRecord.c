/* 0x14-byte player flag record idx. */

#include "game/ov002.h"

Ov002PlayerFlag *Ov002_GetPlayerFlagRecord(int arg0) {
    return &data_ov002_0207f9a0[arg0];
}
