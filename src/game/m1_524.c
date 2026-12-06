/* Area m1, file 524: main character model setup. Names inferred. */
#include <stdint.h>

typedef struct M1Part524 {                /* 0x150 bytes */
    uint8_t  unk000[4];
    int32_t  f04;                     /* +0x004 */
    int32_t  f08;                     /* +0x008 */
    uint8_t  unk00C[0x30 - 0xC];
    void    *anim30;                  /* +0x030 */
    uint8_t  unk034[0x12C - 0x34];
    int32_t  f12C, f130;              /* +0x12C */
    uint8_t  unk134[4];
    int32_t  f138;                    /* +0x138 */
    uint8_t  unk13C[0x14C - 0x13C];
    int32_t  n14C;                    /* +0x14C */
} M1Part524;

typedef struct M1Set524 { uint8_t unk00[8]; M1Part524 *parts08; } M1Set524;
typedef struct M1Ctx524 { uint8_t unk000[0x44]; void *zone44; uint8_t unk048[0x1E8 - 0x48]; void *list1E8; } M1Ctx524;
typedef struct M1Rig524 { uint32_t flags00; } M1Rig524;
typedef struct M1Model524 { uint8_t unk00[0x60]; float pos60[4]; } M1Model524;

extern M1Ctx524 *a80_ctx42C8E4;
extern M1Set524 *r1e_g42C854;
extern M1Part524 *abc_p42C8E0;
extern M1Rig524 *g_42C8EC;
extern M1Set524 *r1b_g42C8F8;
extern M1Part524 *r1e_g42C8D8;
extern M1Set524 *r1e_g42C8F4;
extern M1Set524 *abc_partSet;
extern M1Model524 *aab_player;
extern float m3_gauge41FFC8, m3_gauge41FFBC;
extern uint32_t abc_flags418B40;
extern uint8_t g_stats[];
extern char m1_pathJa3_276D7C[], m1_pathJa2_276D54[], m1_pathRubberPk276E40[], m1_pathJh1_276E18[],
    m1_pathJh2_276DF0[], m1_pathRubber276DC4[];
void  a50_PushHeap(int h);
void  a50_PopHeap(void);
M1Set524 *sub_0001F210(int a, int b);
void  r1b_TableVisit(M1Set524 *s);
void  sub_000BBF40(int v);
void  sub_0004F700(int v);
void  sub_0004F720(void);
void  r1d_LoadPack(M1Part524 *p, const char *path);
M1Rig524 *rbk_RigNew0D42F0(void);
void  r2b_LoadShadow(M1Rig524 *r, const char *path);
void  rbk_RigParams0D56C0(M1Rig524 *r, float a, float b, float c, float d, float e, float f, float g, float h);
void  sub_00036A70(M1Part524 *p);
void  sub_00036790(M1Part524 *p);
void  a5b_SeqStartRec(M1Part524 *p);
void  r1_EntAcquireLocked(int a, int b, int c);
void  r1e_PartValues(int *a, int *b, M1Part524 *p);
M1Set524 *sub_00022260(int a, int b, int c, int d);
void  r1b_ListAppend(void *list, M1Set524 *s, int v);
void  m1_ChainCopy22380(M1Part524 *dst, M1Part524 *src, M1Ctx524 *c);
void  r1i_UnitsAttach(M1Ctx524 *c, M1Part524 *p, int n, int a, int b);
void  m1_JackInit0BCCA0(M1Ctx524 *c, M1Set524 *s, M1Part524 *p);
void  sub_00084850(void *zone, int id, void (*fn)(void));
void  abc_ZoneGather(void);
void  sub_000F5D40(float *d, const float *s);
int   sub_0001DAF0(M1Part524 *p, int id);
void  r2b_HookStop(M1Rig524 *r, M1Ctx524 *c, int v);
void  r2b_SetFlagByKind(M1Rig524 *r, int v);
void  sub_000D6F80(M1Rig524 *r, void *anim);
void  sub_000D5CA0(void *anim, const char *path);
void  aab_SetAnim832D0(void *anim, int v);
void  a1b_SetSub14(M1Model524 *m, int v);
void  sub_000C9460(void);
void  sub_000C9830(void);
void  sub_000C9970(void);
void  r2d_LightSetInit(void *s);
void  rtc_ActorHideNode(M1Rig524 *r);

/* 0x000BD0B0: build the main character: body set (3 parts, two packs), rubber rig with its shadow and parameters,
   part links (the first live part starts its records, later ones copy its three values), unit set sized from the
   part values, chain copy, units, init, zone hook 0xBCFC0, head set (two packs), player at the origin, rig hook,
   rubber animation and the lights. */
void m1_JackBuildBD0B0(void)
{
    M1Ctx524 *c = a80_ctx42C8E4;
    int off, maxB = 0, maxA = 0;
    M1Part524 *p, *first;
    int a, b;
    float v[4];
    a50_PushHeap(1);
    r1e_g42C854 = sub_0001F210(3, 5);
    abc_p42C8E0 = r1e_g42C854->parts08;
    r1b_TableVisit(r1e_g42C854);
    a50_PopHeap();
    sub_000BBF40(0);
    a50_PushHeap(1);
    sub_0004F700(0x5F);
    r1d_LoadPack(&abc_p42C8E0[1], m1_pathJa3_276D7C);
    r1d_LoadPack(&abc_p42C8E0[2], m1_pathJa2_276D54);
    sub_0004F720();
    a50_PopHeap();
    a50_PushHeap(1);
    sub_0004F700(0x5F);
    g_42C8EC = rbk_RigNew0D42F0();
    r2b_LoadShadow(g_42C8EC, m1_pathRubberPk276E40);
    rbk_RigParams0D56C0(g_42C8EC, 0.2f, 0.5f, 0.03f, 1.0f, 0.5f, 0.3f, 0.75f, 1.0f);
    abc_p42C8E0[2].f04 = 1;
    abc_p42C8E0[1].f04 = 1;
    abc_p42C8E0[0].f04 = 1;
    abc_p42C8E0[0].f08 = 0;
    abc_p42C8E0[1].f08 = 1;
    abc_p42C8E0[2].f08 = 2;
    abc_p42C8E0[0].anim30 = abc_p42C8E0[2].anim30;
    abc_p42C8E0[1].anim30 = abc_p42C8E0[2].anim30;
    first = 0;
    for (off = 0; off < 0x3F0; off += 0x150) {
        p = (M1Part524 *)((uint8_t *)r1e_g42C854->parts08 + off);
        if (!p)
            continue;
        if (!first) {
            sub_00036A70(p);
            sub_00036790(p);
            a5b_SeqStartRec(p);
            first = p;
        } else {
            p->f12C = first->f12C;
            p->f130 = first->f130;
            p->f138 = first->f138;
        }
    }
    r1_EntAcquireLocked(1, 1, 0xFF);
    for (off = 0; off < 0x3F0; off += 0x150) {
        r1e_PartValues(&a, &b, (M1Part524 *)((uint8_t *)abc_p42C8E0 + off));
        if (a > maxA)
            maxA = a;
        if (b > maxB)
            maxB = b;
    }
    r1b_g42C8F8 = sub_00022260(1, 5, maxA + 8, maxB);
    r1e_g42C8D8 = r1b_g42C8F8->parts08;
    r1b_ListAppend(c->list1E8, r1b_g42C8F8, 1);
    m1_ChainCopy22380(r1e_g42C8D8, r1e_g42C854->parts08, c);
    r1i_UnitsAttach(c, r1e_g42C8D8, r1e_g42C8D8->n14C, 5, 0x11);
    m1_JackInit0BCCA0(c, r1e_g42C854, r1e_g42C8D8);
    sub_00084850(a80_ctx42C8E4->zone44, 9, abc_ZoneGather);
    r1e_g42C8F4 = sub_0001F210(2, 0);
    r1b_TableVisit(r1e_g42C8F4);
    r1d_LoadPack(&r1e_g42C8F4->parts08[0], m1_pathJh1_276E18);
    r1d_LoadPack(&r1e_g42C8F4->parts08[1], m1_pathJh2_276DF0);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    abc_partSet = r1e_g42C8F4;
    sub_000F5D40(aab_player->pos60, v);
    m3_gauge41FFC8 = 0.0f;
    m3_gauge41FFBC = 0.0f;
    r2b_HookStop(g_42C8EC, c, sub_0001DAF0(r1e_g42C8D8, 0x1F));
    r2b_SetFlagByKind(g_42C8EC, 0);
    sub_000D6F80(g_42C8EC, r1e_g42C8D8->anim30);
    sub_000D5CA0(r1e_g42C8D8->anim30, m1_pathRubber276DC4);
    aab_SetAnim832D0(r1e_g42C8D8->anim30, -1);
    a1b_SetSub14(aab_player, 0);
    sub_000C9460();
    sub_000C9830();
    sub_000C9970();
    r2d_LightSetInit(g_stats);
    sub_0004F720();
    g_42C8EC->flags00 |= 1;
    rtc_ActorHideNode(g_42C8EC);
    abc_flags418B40 |= 1;
    sub_0004F720();
    a50_PopHeap();
}
