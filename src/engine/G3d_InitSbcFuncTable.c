#include <nnsys/g3d/sbc.h>

extern void func_02016284(unsigned seed);

/* Fill NitroSystem G3D's SBC command table (NNS_G3dFuncSbcTable, in DTCM) with the 14 handlers
 * in command order, NOP to PRJMAP -- the table NNSi_G3dDrawInternal dispatches each SBC byte
 * through -- then seed the PRNG (func_02016284) with 1. */
void G3d_InitSbcFuncTable(void) {
    NNS_G3dFuncSbcTable[0] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_NOP;
    NNS_G3dFuncSbcTable[1] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_RET;
    NNS_G3dFuncSbcTable[2] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_NODE;
    NNS_G3dFuncSbcTable[3] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_MTX;
    NNS_G3dFuncSbcTable[4] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_MAT;
    NNS_G3dFuncSbcTable[5] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_SHP;
    NNS_G3dFuncSbcTable[6] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_NODEDESC;
    NNS_G3dFuncSbcTable[7] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_BB;
    NNS_G3dFuncSbcTable[8] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_BBY;
    NNS_G3dFuncSbcTable[9] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_NODEMIX;
    NNS_G3dFuncSbcTable[10] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_CALLDL;
    NNS_G3dFuncSbcTable[11] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_POSSCALE;
    NNS_G3dFuncSbcTable[12] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_ENVMAP;
    NNS_G3dFuncSbcTable[13] = (NNSG3dFuncSbc)&NNSi_G3dFuncSbc_PRJMAP;
    func_02016284(1);
}
