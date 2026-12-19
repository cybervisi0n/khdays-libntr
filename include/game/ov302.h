#ifndef GAME_OV302_H
#define GAME_OV302_H

#include "game/ov008_mission_list.h"

struct unk_struct_ov302_init {
    char *archive;
    int value;
    unsigned int selector;
};

struct unk_struct_ov302 {
    struct unk_struct_ov302_resource {
        void *buffer;
        u32 count;
        void *entries;
    } resource;
    unsigned int selector;
    u16 count;
    const u16 *records;
    NNSFndList entries;
};

void Ov302_InitObjectWithList(struct unk_struct_ov302 *query, const struct unk_struct_ov302_init *init);
void Ov302_QueryFieldBySelector(struct unk_struct_ov302 *query, unsigned int mode, unsigned int value);
void Ov302_DestroyListAndBuffers(struct unk_struct_ov302 *query);
void Ov302_DestroyAllListObjects(struct unk_struct_ov302 *query);
u16 Ov302_GetId10(const struct unk_struct_ov302 *query);
struct unk_struct_ov008_mission_list_entry *Ov302_FindListObjectWithField10Zero(
    struct unk_struct_ov302 *query, struct unk_struct_ov008_mission_list_entry *entry);
struct unk_struct_ov008_mission_list_entry *Ov302_CreateEncounterRecord(const struct unk_struct_ov008_mission_list_record *record, const u16 *text);
void Ov302_FreeWorkBuffers(struct unk_struct_ov008_mission_list_entry *entry);
u16 *Ov302_DupWideString(const u16 **end, const u16 *text);
int Ov302_ParseRecordListAppendMatches(struct unk_struct_ov302 *query, const u16 *list,
                                      unsigned int value, MissionListRecordFilter filter);
int Ov302_AppendEligibleRecords(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendRecordsBelowMax(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendRecordsInRange(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendRecordsKind4Id10(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendRecordsKindNonZero(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendRecordsKindZero(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_AppendTriggerableInRange(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);
int Ov302_SelectAndSpawnEncounter(struct unk_struct_ov302 *query, const u16 *list, unsigned int value);

int Ov302_IsMissionModeRowListed(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_RecordFilter_BelowMax(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_RecordFilter_InRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_RecordFilter_TutorialRow(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_RecordFilter_MissionModeEntry(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_RecordFilter_StoryRow(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);
int Ov302_CanTriggerActionInRange(const struct unk_struct_ov008_mission_list_record *record, unsigned int value);

#endif
