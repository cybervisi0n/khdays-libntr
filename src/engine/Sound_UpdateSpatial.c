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

#include "game/sound_context.h"

void Sound_UpdateSpatial(SoundNode *node)
{
    SoundCtx *ctx = gSoundMgr;
    int delta[3];
    int vol;

    if ((node->flags & 4) != 0) {
        vol = 0;
    } else {
        int dist;
        VEC_Subtract(&node->position, &ctx->listener, (VecFx32 *)delta);
        dist = VEC_Mag((const VecFx32 *)delta);
        if ((node->flags & 2) == 0) {
            int near = ctx->volumeA;
            if (dist <= near) {
                vol = (short)ctx->level;
            } else if (dist < ctx->volumeB) {
                int t = FX_Div(dist - near, ctx->volumeB - near);
                vol = (0x1000 - t) * (int)(short)ctx->level >> 0xc;
            } else {
                vol = 0;
            }
        } else {
            vol = 0x7f;
        }
        {
            int dot = VEC_DotProduct((const VecFx32 *)delta, &ctx->listenerRight);
            int p = FX_Div(dot, dist);
            NNS_SndPlayerSetTrackPan(&node->handle, 0xffff, (p << 7) >> 0xc);
        }
    }
    NNS_SndPlayerSetTrackVolume(&node->handle, 0xffff, vol);
}
