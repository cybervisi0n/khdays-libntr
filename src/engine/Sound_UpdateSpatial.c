/*
 * Sound_UpdateSpatial - recompute a sound slot's volume and pan from its 3D
 * position relative to the listener, then push both to its audio channel.
 *
 * With base = *gSoundMgr (the listener/world state): unless the slot's
 * "no-spatialise" flag (flags & 4, at snd+0x14) is set, take delta = position
 * (snd+8) - listener (base+0xb44cc) and dist = |delta|. Volume (unless flag 2
 * forces 0x7f): full (base+0xb46f4) when dist <= near (base+0xb46ec), 0 beyond
 * far (base+0xb46f0), else linearly attenuated by FX_Inv over the near..far band.
 * Pan comes from the dot product of delta with the listener's right vector
 * (base+0xb44d8) scaled by FX_Inv(dot, dist). Track mask 0xffff.
 *
 * The `(flags & 4)` test is written non-inverted (the zero-volume case first) so
 * mwcc predicates it as `movne` instead of a separate tail block.
 */

#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_cp.h"
#include "nnsys/snd/player.h"

extern unsigned char *gSoundMgr;







void Sound_UpdateSpatial(int param_1)
{
    int base = (int)gSoundMgr;
    int delta[3];
    int vol;

    if ((*(unsigned short *)(param_1 + 0x14) & 4) != 0) {
        vol = 0;
    } else {
        int dist;
        VEC_Subtract((const VecFx32 *)(param_1 + 8), (const VecFx32 *)(base + 0xb44cc), (VecFx32 *)delta);
        dist = VEC_Mag((const VecFx32 *)delta);
        if ((*(unsigned short *)(param_1 + 0x14) & 2) == 0) {
            int near = *(int *)(base + 0xb46ec);
            if (dist <= near) {
                vol = *(short *)(base + 0xb46f4);
            } else if (dist < *(int *)(base + 0xb46f0)) {
                int t = FX_Div(dist - near, *(int *)(base + 0xb46f0) - near);
                vol = (0x1000 - t) * (int)*(short *)(base + 0xb46f4) >> 0xc;
            } else {
                vol = 0;
            }
        } else {
            vol = 0x7f;
        }
        {
            int dot = VEC_DotProduct((const VecFx32 *)delta, (const VecFx32 *)(base + 0xb44d8));
            int p = FX_Div(dot, dist);
            NNS_SndPlayerSetTrackPan((struct NNSSndHandle *)(param_1 + 0x1c), 0xffff, (p << 7) >> 0xc);
        }
    }
    NNS_SndPlayerSetTrackVolume((struct NNSSndHandle *)(param_1 + 0x1c), 0xffff, vol);
}
