/* Area r6g, /GS file 1: background object preloader (0x000A4C10). Names inferred. */
#include "r6g.h"

/* Background object list returned by 0x87550: a count and 0x20-byte entries. */
typedef struct R6gBgoEnt { int32_t id00; uint8_t unk04[0x20 - 4]; } R6gBgoEnt;
typedef struct R6gBgoList { uint8_t unk00[8]; int32_t count08; uint8_t unk0C[4]; R6gBgoEnt ent10[1]; } R6gBgoList;
typedef struct R6gBgoMdl { uint8_t unk000[4]; int32_t state04; int32_t id08; uint8_t unk00C[0x150 - 0xC]; } R6gBgoMdl;

extern R6gBgoMdl *r6g_bgoMdl3ED52C;      /* 0x003ED52C (same pool as r6g_entMdlA3ED52C) */
extern uint32_t   r6g_texGroup42402C;    /* 0x0042402C saved texture group */
extern const char *const r6g_bgoNames2E2958[]; /* 0x002E2958 per id, 0 = none */
extern const char r6g_fmtBgo273A8C[];    /* "host0:data/world/%02x%02x/bgobj/bgo%s_pk" */
R6gBgoList *sub_00087550(int kind);
void  sub_000DFD40(int *chapter, int *stage);
int   a6b_Printf3(char *buf, int size, const char *fmt, ...);
int   sub_00022630(void *o, const void *path);
void  sub_00036A70(void *o);
void  sub_00036790(void *o);
void  a5b_SeqStartRec(void *o);

static R6gBgoMdl *r6g_BgoFind(int id)
{
    int j;
    for (j = 0; j < 16; j++)
        if (r6g_entIds423FEC[j] == id)
            return &r6g_bgoMdl3ED52C[j];
    return 0;
}

/* 0x000A4C10: load the background object packs of the current stage (up to 16) into
   the model pool under texture group 0x8000; ids already loaded or without a pack name
   are skipped. */
void r6g_BgoPreload(void)
{
    char name[0x100];
    int chapter, stage;
    R6gBgoList *l;
    R6gBgoEnt *e;
    int i;
    if (r6g_entMode423FE4 == -1)
        return;
    r6g_texGroup42402C = sub_001BA0D0();
    sub_001BA0B0(0x8000);
    l = sub_00087550(3);
    if (l) {
        e = l->ent10;
        for (i = 0; i < l->count08; i++, e++) {
            if (r6g_entCount423FE8 >= 16)
                break;
            if (r6g_BgoFind(e->id00))
                continue;
            if (!r6g_bgoNames2E2958[e->id00])
                continue;
            sub_000DFD40(&chapter, &stage);
            a6b_Printf3(name, 0x100, r6g_fmtBgo273A8C, chapter, stage, r6g_bgoNames2E2958[e->id00]);
            if (sub_00022630(&r6g_bgoMdl3ED52C[r6g_entCount423FE8], name) != 1)
                continue;
            r6g_bgoMdl3ED52C[r6g_entCount423FE8].state04 = 0xC;
            r6g_bgoMdl3ED52C[r6g_entCount423FE8].id08 = e->id00;
            sub_00036A70(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
            sub_00036790(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
            a5b_SeqStartRec(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
            r6g_entIds423FEC[r6g_entCount423FE8] = e->id00;
            r6g_entCount423FE8++;
        }
    }
    sub_001BA0B0((uint16_t)r6g_texGroup42402C);
}

extern const char r6g_fmtRoomBgo273A60[];   /* "host0:data/world/xroom/bgobj/bgo%s_pk.txt" */

/* 0x000A49F0: load the shared-room background object packs with ids first..0xFC
   into the model pool (at most 2 entries) under texture group 0x8000; ids already
   loaded or without a pack name are skipped.  regargs: first=ECX */
void r6g_RoomBgoLoad(int first)
{
    char name[0x100];
    int i;
    r6g_texGroup42402C = (uint16_t)sub_001BA0D0();
    sub_001BA0B0(0x8000);
    for (i = first; i < 0xFD; i++) {
        if (r6g_entCount423FE8 >= 2)
            break;
        if (r6g_BgoFind(i))
            continue;
        if (!r6g_bgoNames2E2958[i])
            continue;
        a6b_Printf3(name, 0x100, r6g_fmtRoomBgo273A60, r6g_bgoNames2E2958[i]);
        if (sub_00022630(&r6g_bgoMdl3ED52C[r6g_entCount423FE8], name) != 1)
            continue;
        r6g_bgoMdl3ED52C[r6g_entCount423FE8].state04 = 0xC;
        r6g_bgoMdl3ED52C[r6g_entCount423FE8].id08 = i;
        sub_00036A70(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
        sub_00036790(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
        a5b_SeqStartRec(&r6g_bgoMdl3ED52C[r6g_entCount423FE8]);
        r6g_entIds423FEC[r6g_entCount423FE8] = i;
        r6g_entCount423FE8++;
    }
    sub_001BA0B0((uint16_t)r6g_texGroup42402C);
}
