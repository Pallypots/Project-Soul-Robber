/* Area m1, file 771: scripted curve-walk event (0x000B4D40). Names inferred. */
#include "oogie.h"
#include "m1_curve.h"

typedef struct M1Vec4_771 { float x, y, z, w; } M1Vec4_771;

typedef struct M1EvState771 {
    uint32_t flags;         /* +0x00 bit 0: running */
    int32_t  step;          /* +0x04 */
} M1EvState771;

typedef struct M1Pl771 {
    uint8_t    pad00[0x60];
    M1Vec4_771 pos60;       /* +0x60 */
    float      f70;         /* +0x70 */
    float      f74;         /* +0x74 */
    float      f78;         /* +0x78 */
} M1Pl771;

extern M1Pl771   *m1_pl771;              /* 0x00420E98 */
extern uint8_t    ae0_obj3E1270[];          /* 0x003E1270 camera object */
extern int32_t    rbh_g3E14EC;              /* 0x003E14EC */
extern int32_t    m1_camSave3ED9BC;         /* 0x003ED9BC */
extern M1Vec4_771 m1_evPos3ED9AC;           /* 0x003ED9AC */
extern float      a50_frameUnits;           /* 0x0042C858 */
extern int32_t    r2b_g41FFA0;              /* 0x0041FFA0 */

void  sub_000DFD40(int *cmd, int *ev);
void *m1_SlotObj0A42A0(int i);
void  sub_00019000(void *cam, int mode);
void  sub_0001AB00(void *cam, int a, int b, int c, int d);
void  sub_000A4340(int a, int b);
int   sub_000A4370(int a);
void  PlayerObj_SetFlags(PlayerStats *p, uint32_t lo, uint32_t hi);
void  sub_000CF330(PlayerStats *p, const M1Vec4_771 *at, float dist);
int   sub_00145780(void *o, float t);
int   sub_001457C0(void *o, float t0, float t1);
void  sub_0019B9E0(void);
void  sub_0019B9F0(void);
void  a19_VecOp(M1Vec4_771 *d, const M1Vec4_771 *s);
void  sub_001ADCD0(M1Vec4_771 *d, const M1Vec4_771 *a, const M1Vec4_771 *b, float t);
void  m1_PlAct0CF490(PlayerStats *p, int act);
void  r2d_PlayerPlace(PlayerStats *p, const M1Vec4_771 *pos);
void  sub_000D3540(void);
void  r2b_ClearEffects(void);
void  sub_000D1930(PlayerStats *p);
void  sub_000BCB90(void);
void  sub_000BCBE0(void);
void  sub_000BCC90(void);
int   sub_00057E90(void);
int   af0_GetVar3EDD18(void);
void  sub_00058540(void (*fn)(void *), int arg);
void  r6b_FwdBCBC0(void *p);
void  sub_000CF0D0(void);
void  aab_Effect494D0(int id, M1Vec4_771 *pos, int a);
int   abc_TimerDone(PlayerStats *p);

#define P (&m1_paths424040[0])

/* Build the path from a to b through the point 70% of the way from b to a, and start it at rate 1/18. */
#define PATH_SETUP()                                            \
    sub_001ADCD0(&mid, &b, &a, 0.7f);                           \
    KEYS3(0, x);                                                \
    KEYS3(1, y);                                                \
    KEYS3(2, z);                                                \
    P->t = 0.0f;                                                \
    P->dt = a50_frameUnits * 0.055555552f
#define KEYS3(k, f)                                             \
    sub_00062050(&P->c[k], P->buf[k], 3);                       \
    P->c[k].v[0] = a.f;                                         \
    P->c[k].v[1] = mid.f;                                       \
    P->c[k].v[2] = b.f;                                         \
    P->c[k].t[0] = 0.0f;                                        \
    P->c[k].t[1] = 0.5f;                                        \
    P->c[k].t[2] = 1.0f;                                        \
    sub_00061C50(&P->c[k], 3)

/* Advance the path (clamped at 1) and place the player on it. */
#define PATH_STEP()                                             \
    P->t = P->dt + P->t;                                        \
    if (P->t > 1.0f)                                            \
        P->t = 1.0f;                                            \
    pos.x = sub_00062080(&P->c[0], P->t);                       \
    pos.y = sub_00062080(&P->c[1], P->t);                       \
    pos.z = sub_00062080(&P->c[2], P->t);                       \
    pos.w = 1.0f;                                               \
    r2d_PlayerPlace(&g_stats, &pos)

/* 0xB4D40: event script. cmd 0 clears, 1 starts at step 10, 3 clears and
   ends. Otherwise runs one step: 10 sets up the camera and faces mark A,
   11 waits for the slot-0 animation, 20/21 walk the player along a curve
   to mark A while fading in, 30..36 run the in-between scene calls, 40/41
   walk to mark B fading out with an effect, 50..60 restore the camera and
   99 ends. Returns 0 when finished, 1 while running. */
int m1_EvWalkB4D40(int cmd, M1EvState771 *st)
{
    int ev;
    M1Vec4_771 pos, a2, mid, a, b;
    M1Vec4_771 markA = { 40.559f, -15.022f, -6.68f, 1.0f };
    M1Vec4_771 markB = { 22.612f, 0.818f, -7.192f, 1.0f };
    void *obj;
    M1Pl771 *pl;

    if (cmd == 0) {
        st->flags = 0;
        st->step = 0;
        return 1;
    }
    if (cmd == 1) {
        st->flags |= 1;
        st->step = 10;
        return 1;
    }
    if (cmd == 3) {
        st->flags = 0;
        st->step = 0;
        return 0;
    }
    if (st->flags & 1) {
        sub_000DFD40(&cmd, &ev);
        while (*(volatile int *)&cmd != 0)
            ;
        {
            int e = ev;
            while (*(volatile int *)&e != 3 && *(volatile int *)&e != 4 &&
                   *(volatile int *)&e != 5)
                ;
        }
    }
    obj = m1_SlotObj0A42A0(0);
    if (st->step >= 30 && *(volatile int32_t *)&st->step < 40)
        r2d_PlayerPlace(&g_stats, &m1_evPos3ED9AC);
    switch (st->step) {
    case 10:
        m1_camSave3ED9BC = rbh_g3E14EC;
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, 0, 0);
        sub_000A4340(0, 2);
        PlayerObj_SetFlags(&g_stats, 0x3800000, 0);
        sub_000CF330(&g_stats, &markA, a50_frameUnits * 10.0f);
        st->step++;
        return 1;
    case 11:
        if (!sub_00145780(obj, 4.0f))
            break;
        sub_000A4340(0, 3);
        st->step = 20;
        return 1;
    case 20:
        sub_0019B9E0();
        a19_VecOp(&a, &m1_pl771->pos60);
        a19_VecOp(&b, &markA);
        PATH_SETUP();
        sub_000A4340(0, 4);
        m1_PlAct0CF490(&g_stats, 0x68);
        st->step++;
        break;
    case 21:
        PATH_STEP();
        pl = m1_pl771;
        pl->f78 = pl->f74 = pl->f70 = 1.0f - P->t;
        if (!sub_001457C0(obj, 10.0f, 3.4028235e38f))
            break;
        if (P->t != 1.0f)
            break;
        a19_VecOp(&m1_evPos3ED9AC, &pos);
        sub_000CF330(&g_stats, &markB, a50_frameUnits);
        sub_000D3540();
        r2b_ClearEffects();
        sub_000D1930(&g_stats);
        pl->f78 = pl->f74 = pl->f70 = 0.0f;
        st->step = 30;
        return 1;
    case 30:
        sub_000A4340(0, 1);
        st->step++;
        return 1;
    case 31:
        sub_000BCB90();
        goto fade;
    case 32:
        m1_pl771->f78 = m1_pl771->f74 = m1_pl771->f70 = 0.01f;
        if (sub_00057E90())
            break;
        sub_00058540(r6b_FwdBCBC0, af0_GetVar3EDD18());
        st->step++;
        return 1;
    case 33:
        if (sub_00057E90())
            break;
        m1_pl771->f78 = m1_pl771->f74 = m1_pl771->f70 = 0.01f;
        sub_0019B9F0();
        st->step++;
        return 1;
    case 34:
        sub_000BCBE0();
        goto fade;
    case 35:
        sub_000BCC90();
    fade:
        m1_pl771->f78 = m1_pl771->f74 = m1_pl771->f70 = 0.01f;
        st->step++;
        return 1;
    case 36:
        if (!sub_000A4370(0))
            break;
        st->step = 40;
        return 1;
    case 40:
        a19_VecOp(&a, &markA);
        a19_VecOp(&b, &markB);
        PATH_SETUP();
        sub_000A4340(0, 2);
        sub_000CF0D0();
        m1_PlAct0CF490(&g_stats, 0x5F);
        st->step++;
        break;
    case 41:
        PATH_STEP();
        aab_Effect494D0(0x26B, &m1_pl771->pos60, 0);
        pl = m1_pl771;
        pl->f78 = pl->f74 = pl->f70 = P->t;
        if (!sub_001457C0(obj, 5.0f, 3.4028235e38f))
            break;
        if (P->t != 1.0f)
            break;
        pl->f78 = pl->f74 = pl->f70 = 1.0f;
        sub_000D1930(&g_stats);
        sub_000A4340(0, 3);
        st->step = 50;
        return 1;
    case 50:
        sub_000A4340(0, 4);
        st->step++;
        return 1;
    case 51:
        if (!sub_00145780(obj, 10.0f))
            break;
        sub_000A4340(0, 0);
        st->step = 60;
        return 1;
    case 60:
        if (!abc_TimerDone(&g_stats))
            break;
        r2b_g41FFA0 = 0;
        sub_0001AB00(ae0_obj3E1270, 3, 0, m1_camSave3ED9BC, 0);
        sub_00019000(ae0_obj3E1270, 1);
        st->step = 99;
        return 1;
    case 99:
        st->flags = 0;
        st->step = 0;
        return 0;
    }
    return 1;
}
