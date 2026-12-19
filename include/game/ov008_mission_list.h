#ifndef GAME_OV008_MISSION_LIST_H
#define GAME_OV008_MISSION_LIST_H

#include "nitro/types.h"
#include "nnsys/fnd/list.h"

/* A record of the missions' list, led by its size. */
struct unk_struct_ov008_mission_list_record {
    u16 nSize;                /* 0x00 */
    u16 nFileNumber;          /* 0x02: the mission's file (mi/mi/<number>), the room key */
    u16 nMissionNumber;       /* 0x04 */
    u16 nFirstDay;            /* 0x06 */
    u16 nLastDay;             /* 0x08 */
    u16 nCategory;            /* 0x0a: the world */
    u16 nHidden;              /* 0x0c: 1 for a record the list does not count */
    u16 nShownNumber;         /* 0x0e: the number the row shows */
    u16 nTier;                /* 0x10 */
    u16 nBackPayload;         /* 0x12 */
    u8  bSpecial;             /* 0x14 */
    u8  b15;                  /* 0x15 */
    u8  nFlags;               /* 0x16 */
    u8  nCompletionWeight;    /* 0x17 */
    u16 nTimeLimit;           /* 0x18: in seconds */
    u16 nEnemies;             /* 0x1a */
    u16 nInfoFlags;           /* 0x1c */
    u16 nStatA;               /* 0x1e */
    u16 nStatB;               /* 0x20 */
    u8  nStatC;               /* 0x22 */
    u8  nKind;                /* 0x23: 0 the story's row, 4 Mission Mode's, 1/2 its badges */
    u16 nStatD;               /* 0x24 */
    u16 nStatE;               /* 0x26 */
    u16 nRewardKind;          /* 0x28 */
    u16 w2a;                  /* 0x2a */
    u16 w2c;                  /* 0x2c */
    u16 w2e;                  /* 0x2e */
};

typedef int (*MissionListRecordFilter)(const struct unk_struct_ov008_mission_list_record *record,
                                       unsigned int value);

/* The list's node of a record. */
struct unk_struct_ov008_mission_list_entry {
    u16 nFileNumber;          /* 0x00 */
    u16 missionId;            /* 0x02 */
    u16 nCategory;            /* 0x04 */
    u16 nShownNumber;         /* 0x06 */
    u16 nTier;                /* 0x08 */
    u16 nBackPayload;         /* 0x0a */
    u8  bSpecial;             /* 0x0c */
    u8  b0d;                  /* 0x0d */
    u8  pad_0e[2];
    int bHidden;              /* 0x10 */
    u8  nFlags;               /* 0x14 */
    u8  completionWeight;     /* 0x15 */
    u8  pad_16[2];
    int nKind;                /* 0x18 */
    int nFirstDay;            /* 0x1c */
    u16 nTimeLimit;           /* 0x20 */
    u16 nEnemies;             /* 0x22 */
    u16 nInfoFlags;           /* 0x24 */
    u8  nStatA;               /* 0x26 */
    u8  nStatB;               /* 0x27 */
    u8  nStatC;               /* 0x28 */
    u8  pad_29;
    u16 nStatD;               /* 0x2a */
    u16 nStatE;               /* 0x2c */
    u16 nRewardKind;          /* 0x2e */
    int n30;                  /* 0x30 */
    int n34;                  /* 0x34 */
    int n38;                  /* 0x38 */
    short *pName;             /* 0x3c */
    short *pBriefing;         /* 0x40 */
    short *pObjective;        /* 0x44 */
    short *pDescFormat;       /* 0x48 */
    NNSFndLink link;
    u8 reserved54[4];
};

#endif
