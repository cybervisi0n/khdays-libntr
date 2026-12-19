/* Per-frame command dispatcher for the object anchored at gSoundMgr, plus the tail
 * maintenance pass over its "active" SlotLink list (base+0xb46e8): each node is either
 * kept spatialised (Sound_UpdateSpatial) or unlinked (ScriptPool_FreeSlot) depending on
 * NNS_SndPlayerCountPlayingSeqByPlayerNo's verdict on the node's index field, then NNS_SndMain() runs.
 *
 * The dispatcher itself is a phase byte at +0xb46fc (0..4) selecting one of four blocks,
 * each of which in turn switches on a queued command id at +0xb479e (0..5) with its
 * parameter byte at +0xb479f. Field names beyond that are honestly unknown: field_6f6/
 * field_6f8/field_6fa are short state slots read/written across the four phases, field_7a0
 * is a value forwarded into SoundMgr_StopBgm/NNS_SndPlayerStopSeq and into the +0xb4700 countdown,
 * and +0xb44c4 is an opaque sub-object passed to several helpers.
 *
 * data_02042124 is a 48-byte slot-kind table living in .rodata (confirmed in
 * build/data_index.json), so the `const` on it is the honest declaration -- and it is also
 * load-bearing for codegen. Without it mwcc cannot prove the table cannot alias the stores
 * made through `base` (a plain char *), and the four temporaries in the cmdId==5 /
 * target>=0 block (table address, loaded kind, the 0xb46f6 offset, the -1 constant) colour
 * differently: the -1 takes r1 and the kind is pushed out to ip. With const, the kind lands
 * in r1 and the -1 in lr, as in the ROM. Nothing else in this function is sensitive to it. */

#include "game/engine.h"
#include "nnsys/snd/player.h"
#include "nnsys/snd/main.h"
#include "nnsys/snd/sndarc_player.h"

#include "game/sound_context.h"

extern int *SoundMgr_PeekQueued(int i);
extern const unsigned char data_02042124[48];

void SoundMgr_Update(void)
{
    SoundCtx *ctx = gSoundMgr;

    SoundMgr_ExpireRequests();

    switch (ctx->bgmState) {
    case 0:
        if (ctx->queueCount != 0) {
            SoundMgr_PopQueued();
            switch (ctx->command.type) {
            case 1:
            case 2:
            case 4:
            case 5:
                ctx->nextBgm = -1;
                if (ctx->command.type != 1) {
                    ctx->command.type = 2;
                }
                StoreU16FieldAndRefresh(ctx->command.parameter);
                break;
            case 0:
            case 3:
            default:
                ctx->command.type = 0;
                break;
            }
        }
        break;

    case 3:
        if (ctx->queueCount != 0) {
            short target = ctx->curBgm;
            unsigned char cmdId;
            unsigned char param;
            int targetKind;

            SoundMgr_PopQueued();
            cmdId = ctx->command.type;
            param = ctx->command.parameter;

            switch (cmdId) {
            case 0:
                break;
            case 1:
            case 2:
                ctx->nextBgm = -1;
                StoreU16FieldAndRefresh(param);
                break;
            case 3:
                ctx->nextBgm = -1;
                SoundMgr_StopBgm(ctx->command.duration);
                break;
            case 4:
                ctx->nextBgm = -1;
                if (target == param) {
                    break;
                }
                if (target >= 0) {
                    ctx->curBgm = -1;
                    NNS_SndPlayerStopSeq(&ctx->seHandle, ctx->command.duration);
                    ctx->bgmTimer = ctx->command.duration;
                    ctx->bgmState = 4;
                } else {
                    StoreU16FieldAndRefresh(param);
                }
                break;
            case 5:
                if (target == param) {
                    break;
                }
                if (target >= 0) {
                    targetKind = data_02042124[target];
                    ctx->curBgm = -1;
                    if (targetKind == 1 && data_02042124[param] == 2) {
                        ctx->nextBgm = target;
                        ctx->command.type = 4;
                        NNS_SndPlayerReadVariable(&ctx->seHandle, 0, (short *)&ctx->bgmFlags);
                    } else if (!(ctx->nextBgm >= 0 &&
                                 ctx->nextBgm == param &&
                                 data_02042124[param] == 1)) {
                        ctx->nextBgm = -1;
                        ctx->command.type = 4;
                    }
                    NNS_SndPlayerStopSeq(&ctx->seHandle, ctx->command.duration);
                    ctx->bgmTimer = ctx->command.duration;
                    ctx->bgmState = 4;
                } else {
                    ctx->nextBgm = -1;
                    ctx->command.type = 4;
                    StoreU16FieldAndRefresh(param);
                }
                break;
            }
        }
        break;

    case 2:
        switch (ctx->command.type) {
        case 0:
            SoundMgr_PopQueued();
            break;
        case 1: {
            if (SoundMgr_PeekQueued(0) == 0) {
                break;
            }
            SoundMgr_PopQueued();
            {
                unsigned char cmdId = ctx->command.type;
                if (cmdId == 2 || cmdId == 4) {
                    unsigned char param = ctx->command.parameter;
                    if (ctx->curBgm != param) {
                        StoreU16FieldAndRefresh(param);
                        break;
                    }
                }
                if (cmdId == 3) {
                    ctx->nextBgm = -1;
                    SoundMgr_StopBgm(ctx->command.duration);
                }
            }
            break;
        }
        case 2:
        case 4:
            NNS_SndArcPlayerStartSeq(&ctx->seHandle, ctx->curBgm);
            NNS_SndPlayerWriteVariable(&ctx->seHandle, 0, 0);
            NNS_SndPlayerMoveVolume(&ctx->seHandle, ctx->masterLevel, 0);
            ctx->command.type = 0;
            ctx->bgmState = 3;
            break;
        case 3:
            break;
        case 5:
            NNS_SndArcPlayerStartSeq(&ctx->seHandle, ctx->curBgm);
            NNS_SndPlayerWriteVariable(&ctx->seHandle, 0, *(short *)&ctx->bgmFlags);
            NNS_SndPlayerMoveVolume(&ctx->seHandle, ctx->masterLevel, 0x14);
            ctx->command.type = 0;
            ctx->bgmState = 3;
            break;
        }
        break;

    case 4: {
        int timer = ctx->bgmTimer;
        if (timer > 0) {
            ctx->bgmTimer = timer - 1;
        }
        if (ctx->bgmTimer != 0) {
            break;
        }
        {
            switch (ctx->command.type) {
            case 4:
            case 5:
                StoreU16FieldAndRefresh(ctx->command.parameter);
                break;
            default:
                ctx->command.type = 0;
                ctx->bgmState = 0;
                break;
            }
        }
        break;
    }
    }

    {
        SoundNode *node = ctx->activeNode;
        while (node != 0) {
            short idx = (short)node->id;
            SoundNode *next = node->next;
            if (NNS_SndPlayerCountPlayingSeqByPlayerNo(idx) == 0) {
                ScriptPool_FreeSlot(node);
            } else {
                Sound_UpdateSpatial(node);
            }
            node = next;
        }
    }
    NNS_SndMain();
}
