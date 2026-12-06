/* Area r1h, /GS file 3: scene load 0x000576F0 (pairs with r1h_SceneRelease 0x00057C70).
   Names inferred. */
#include "r1h.h"

typedef struct R1hStageRange { uint32_t base; uint32_t count; } R1hStageRange;
typedef struct R1hCamSet { void *buf; int32_t count; void *cur; } R1hCamSet;
typedef struct R1hSceneBlk { uint8_t u00[0x10]; void *p10; } R1hSceneBlk;

extern const R1hStageRange r1h_stageRanges26C2D0[13]; /* first file id and stage count per area */
extern const char *r1h_camClp2DD174[4];   /* default camera clip names */
extern R1hCamSet r1h_camSets3E14B4[4];    /* 0x003E14B4, inside r1h_list3E1270 */
extern int32_t   r1h_g3E14EC;             /* 0x003E14EC */
extern int32_t   r1h_g3E14F4;             /* 0x003E14F4 */
extern const char r1h_fmtWorld26C6E0[];   /* "host0:data/world/%02x%02x" */
extern const char r1h_fmtCnfg26C6D0[];    /* "%s/bg/cnfg.txt" */
extern const char r1h_fmtBgList26C6BC[];  /* "%s/bg/bg_list.txt" */
extern const char r1h_fmtCamera26C6AC[];  /* "%s/bg/camera/%s" */
extern const char r1h_fmtLgt26C688[];     /* "%s/bg/camera/test.lgt" */
extern const char r1h_strTestClp266F9C[]; /* "test.clp" */
extern const char r1h_strTalkClp266F90[]; /* "talk.clp" */
extern const char r1h_strEventClp26C6A0[]; /* "event.clp" */
extern const char r1h_strBossClp266F84[]; /* "boss.clp" */
extern const char r1h_strTestFlt26C67C[]; /* "test.flt" */
extern const char r1h_strTalkFlt26C670[]; /* "talk.flt" */
extern const char r1h_strEventFlt26C664[]; /* "event.flt" */
extern const char r1h_strBossFlt26C658[]; /* "boss.flt" */
extern const char r1h_srcScene26C634[];   /* "\Project\nightmareXbox\app\scene" */

void  sub_00053710(int a);
void  sub_00053740(void);
int   sub_0007E070(char *buf, int size, const char *fmt, ...);
int   sub_0004F680(int id);
void *sub_00053AB0(int size, int a, int line);
void  sub_000A3780(void);
void  sub_0003E1C0(void);
void  sub_0003CFE0(void);
void  sub_00037B70(void);
void  sub_00074DE0(void);
void  sub_00075140(void);
void  sub_00075410(void);
void  sub_0004F700(int id);
void  sub_0004F730(int f);
void  sub_0004F720(void);
void  sub_00079FD0(const char *path);
void  sub_0007A030(R1hWorld *w, int a);
void  sub_00079DA0(R1hWorld *w);
void  sub_00079B40(R1hWorld *w);
void  sub_00079EF0(R1hWorld *w);
void  sub_0007D230(R1hWorld *w, const char *path);
void  sub_0007AD20(R1hWorld *w, int a);
void *sub_00037570(const char *path, int a);
void  sub_00018710(void *l, int i, void *data);
void  sub_000195F0(void *ent);
void  sub_0001AB00(void *l, int a, int b, int c, int d);
void  sub_0003E200(int i, void *data);
void  sub_0003D020(int i, void *data);
void  sub_00037BB0(int i, void *data);
void  sub_000873D0(uint32_t area, uint32_t stage);
void  sub_00087530(int i, uint32_t area, uint32_t stage);
void  sub_000E05B0(void);
void  sub_000D9050(void);
void  sub_000E0010(void);
void  sub_000E0070(void);
void  sub_000E0700(void);
void  sub_000E0150(void);
void  sub_00166040(void);
void  sub_000AA3F0(uint32_t area, uint32_t stage);
void  sub_00034A30(void *a, void *b);
void *sub_000538A0(int a, const char *src, int line);
void  sub_000341C0(void *blk);
void  sub_00036660(void *blk, uint32_t area, uint32_t stage);
void  sub_000341E0(void *blk);
void  sub_00053970(int a);
void  sub_0005C3E0(void *blk);
void  sub_0005C7D0(void *blk, uint32_t area, uint32_t stage);
void  sub_0005CCD0(void *blk, int a);
void  sub_0003ABE0(void *blk);
void  sub_0003AC00(void *blk, uint32_t area, uint32_t stage);
void  sub_0003AF10(void *blk);
void  sub_000A5470(void);

/* 0x000576F0: load stage <stage> of area <area>: read the stage's world file, set up the
   background (cnfg.txt, bg_list.txt), the camera clips (filling empty camera sets with
   64 default entries), lights and filters, the event/talk/quiz data, then allocate and
   load the scene, sound and hit-map blocks. Returns 0. */
int r1h_SceneLoad(uint32_t area, uint32_t stage)
{
    R1hCamSet *cs;
    const char *names[4];
    char path[0x80];
    char buf[0x100];
    int id, fb, i, j;
    void *d;


    void *s;
    char *q, *e;

    sub_00053710(3);
    if (area < 13 && r1h_stageRanges26C2D0[area].count > stage)
        id = r1h_stageRanges26C2D0[area].base + stage;
    else
        id = -1;
    sub_0007E070(path, 0x7F, r1h_fmtWorld26C6E0, area, stage);
    id = id < 0 ? fb : id;    /* the original reads an uninitialised local here (cmovl from a dead slot) */
    sub_000512D0(id, sub_00053AB0(sub_0004F680(id), 0, 0x25E));
    r1h_world42C8E4->snd208 = id;
    sub_000A3780();
    sub_00053740();
    sub_00053710(3);
    sub_0003E1C0();
    sub_0003CFE0();
    sub_00037B70();
    sub_00074DE0();
    sub_00075140();
    sub_00075410();
    sub_0004F700(r1h_world42C8E4->snd208);
    sub_0004F730(1);
    sub_0007E070(buf, 0x100, r1h_fmtCnfg26C6D0, path);
    sub_00079FD0(buf);
    sub_0007A030(r1h_world42C8E4, 0);
    sub_00079DA0(r1h_world42C8E4);
    sub_00079B40(r1h_world42C8E4);
    sub_00079EF0(r1h_world42C8E4);
    r1h_world42C8E4->area20C = area;
    r1h_world42C8E4->stage210 = stage;
    sub_0007E070(buf, 0x100, r1h_fmtBgList26C6BC, path);
    sub_0007D230(r1h_world42C8E4, buf);
    sub_0007AD20(r1h_world42C8E4, 0);
    cs = r1h_camSets3E14B4;
    for (i = 0; i < 4; i++, cs++) {
        sub_0007E070(buf, 0x100, r1h_fmtCamera26C6AC, path, r1h_camClp2DD174[i]);
        d = sub_00037570(buf, 0x40);
        if (d) {
            sub_00018710(r1h_list3E1270, i, d);
        } else {
            q = (char *)sub_00053AB0(0x15800, 0, 0x2CF);
            e = q;
            for (j = 0x40; j; j--) {
                sub_000195F0(e);
                e += 0x560;
            }
            cs->buf = q;
            cs->cur = q;
            cs->count = 0x40;
        }
    }
    sub_00019000(r1h_list3E1270, 1);
    sub_0001AB00(r1h_list3E1270, 1, 0, 0, 0);
    r1h_g3E14EC = -1;
    r1h_g3E14F4 = -1;
    names[0] = r1h_strTestClp266F9C;
    names[1] = r1h_strTalkClp266F90;
    names[2] = r1h_strEventClp26C6A0;
    names[3] = r1h_strBossClp266F84;
    for (i = 0; i < 4; i++) {
        sub_0007E070(buf, 0x100, r1h_fmtCamera26C6AC, path, names[i]);
        d = sub_00037570(buf, 0x40);
        if (d)
            sub_0003E200(i, d);
    }
    sub_0007E070(buf, 0x100, r1h_fmtLgt26C688, path);
    d = sub_00037570(buf, 0x40);
    if (d)
        sub_0003D020(0, d);
    names[0] = r1h_strTestFlt26C67C;
    names[1] = r1h_strTalkFlt26C670;
    names[2] = r1h_strEventFlt26C664;
    names[3] = r1h_strBossFlt26C658;
    for (i = 0; i < 4; i++) {
        sub_0007E070(buf, 0x100, r1h_fmtCamera26C6AC, path, names[i]);
        d = sub_00037570(buf, 0x40);
        if (d)
            sub_00037BB0(i, d);
    }
    sub_000873D0(area, stage);
    for (i = 0; i < 6; i++)
        sub_00087530(i, area, stage);
    sub_000E05B0();
    sub_000D9050();
    sub_000E0010();
    sub_000E0070();
    sub_000E0700();
    sub_000E0150();
    sub_00166040();
    sub_000AA3F0(area, stage);
    sub_00034A30(sub_000847F0(r1h_world42C8E4->p44, 0x10), sub_000847F0(r1h_world42C8E4->p44, 0xA));
    r1h_world42C8E4->p1EC = sub_00053AB0(0x14, 0, 0x345);
    r1h_world42C8E4->p1EC->p10 = sub_000538A0(3, r1h_srcScene26C634, 0x346);
    sub_000341C0(r1h_world42C8E4->p1EC);
    sub_00036660(r1h_world42C8E4->p1EC, area, stage);
    sub_000341E0(r1h_world42C8E4->p1EC);
    sub_00053970(3);
    r1h_world42C8E4->p1F0 = sub_00053AB0(0x20, 0, 0x352);
    s = sub_000538A0(3, r1h_srcScene26C634, 0x353);
    sub_0005C3E0(r1h_world42C8E4->p1F0);
    sub_0005C7D0(r1h_world42C8E4->p1F0, area, stage);
    sub_0005CCD0(r1h_world42C8E4->p1F0, 0);
    r1h_world42C8E4->p1F0->p18 = s;
    sub_00053970(3);
    r1h_world42C8E4->p1F4 = sub_00053AB0(0x14, 0, 0x35E);
    sub_0003ABE0(r1h_world42C8E4->p1F4);
    sub_0003AC00(r1h_world42C8E4->p1F4, area, stage);
    sub_0003AF10(r1h_world42C8E4->p1F4);
    sub_000A5470();
    sub_00039820(1);
    sub_0004F730(0);
    sub_0004F720();
    sub_00053740();
    return 0;
}
