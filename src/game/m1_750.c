/* Area m1, file 750: stage switch object (0x98A50). Names inferred. */
#include <stdint.h>

typedef struct M1Basis750 { float row0[4], row1[4], row2[4], row3[4]; } M1Basis750;
typedef struct M1Owner750 {
    uint8_t     unk00[0x10];
    uint32_t    flags10;    /* +0x10  bit 0 = locked */
    uint8_t     unk14[0x20 - 0x14];
    M1Basis750 *basis;      /* +0x20 */
    uint8_t     unk24[0x60 - 0x24];
    float       pos[4];     /* +0x60 */
} M1Owner750;
typedef struct M1Switch750 {
    uint32_t    flags;      /* +0x00  bit 0 = active, 0x40 = gone, 0x400 = reset request */
    uint8_t     unk04[0x40 - 0x04];
    int32_t     step;       /* +0x40 */
    uint8_t     unk44[0x100 - 0x44];
    float       turn;       /* +0x100 turn time left */
    float       sparkWait;  /* +0x104 */
    float       held;       /* +0x108 */
    float       grace;      /* +0x10C */
    uint8_t     unk110[0x11C - 0x110];
    uint32_t    flags11C;   /* +0x11C bit 12 = keep the owner locked */
    M1Owner750 *owner;      /* +0x120 */
    uint8_t     unk124[0x14C - 0x124];
    int32_t     fx;         /* +0x14C */
    int32_t     fx2;        /* +0x150 */
    int32_t     voice;      /* +0x154 */
    uint8_t     unk158[0x260 - 0x158];
    uint8_t     show[4];    /* +0x260 */
} M1Switch750;

extern float m1_frameRate42C85C;
int   sub_000A44C0(M1Switch750 *o);
void  sub_000DFD40(int32_t *area, int32_t *stage);       /* current area and stage */
void  r6e_ActorShow(void *e, int v);
int   a80_ModeFlag1(void);
int   sub_00097A40(M1Switch750 *o);
void  sub_000A4010(M1Switch750 *o, int32_t step);
void  aab_Free33A40(int fx);
void  sub_00033A70(int fx);
int   sub_00036750(M1Owner750 *o, int k);
void  r1c_NodeChainRun(int h, int k);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_SndStop048250(int v);
void  m1_SndStop048250b(int v);                             /* alias: keeps the step-5 stop apart */
int   sub_000D9A70(int id);
void  aab_Hide1B3F0(void *o);
void  sub_000A41D0(void *o, int a);
int   sub_000CF6C0(void);
void  sub_000F5D40(float *d, const float *s);
void  sub_001ADBA0(float *d, const float *s, float k);
int   m1_FxAdd0C4DF0(M1Owner750 *unused, int kind, float c0, int arg, float c2, float c3, float c1,
                     const float *src, const float *v1, const float *v2);

/* 0x98A50: step the switch. Step 0 picks the turn time from the area and stage (the
   game hangs on an unknown one), 1 counts it down while held (giving a grace time to let
   go; 10 when the mode flag is set), 2 starts the turn sound and effect, 3 throws sparks
   every 0.1 s and repeats from 1 after 7.15 s, 5 stops it all, 6 waits for a release,
   10 locks the owner, 11 unlocks it once event 0x1C is set and 0x1C3 is not, 50
   removes the switch (99), 99 runs the end hook. 0x400 restarts at 50. While active,
   keep the owner locked during the stats event or when flag 0x1000 says so. */
void m1_Switch98A50(M1Switch750 *o) {
    M1Owner750 *ow = o->owner;
    float v1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float v3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float v2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int32_t area, stage;
    int n;
    volatile int32_t *vs;
    volatile int *vn;
    float t;

    if (o->flags & 0x400) {
        o->flags &= ~0x400u;
        o->step = 0x32;
    }
    switch (o->step) {
    case 0:
        n = sub_000A44C0(o);
        sub_000DFD40(&area, &stage);
        vs = &stage;     /* volatile views keep the hang-on-bad-value loops (cl drops them) */
        vn = &n;
        while (area != 1 && area != 5)
            ;
        if (area == 1) {
            while (*vs != 2 && *vs != 3)
                ;
            while (*vn < 4 || *vn > 0xC)
                ;
            if (n == 4 || n == 0xA)
                t = 0.0f;
            else if (n == 6 || n == 0xC)
                t = 2.95f;
            else if (n == 8)
                t = 5.9f;
            else
                goto keep;
        } else {
            while (*vs != 0)
                ;
            while (*vn < 0x10 || *vn > 0x14)
                ;
            if (n == 0x10)
                t = 0.0f;
            else if (n == 0x12)
                t = 2.95f;
            else if (n == 0x14)
                t = 5.9f;
            else
                goto keep;
        }
        o->turn = t;
    keep:
        o->flags11C &= ~0x1000u;
        o->held = 1.7f;
        o->grace = 0.0f;
        r6e_ActorShow(o->show, 0);
        o->step++;
        break;
    case 1:
        m1_SndStop048250(o->voice);
        o->voice = -1;
        o->turn -= m1_frameRate42C85C;
        o->held = m1_frameRate42C85C + o->held;
        if (0.0f >= o->turn)
            o->step++;
        if (a80_ModeFlag1() == 1) {
            o->step = 10;
            break;
        }
        if (sub_00097A40(o)) {
            o->grace = 1.0f;
            if (o->fx == 0 && o->step == 1 && o->held > 1.7f)
                o->fx = sub_00036750(o->owner, 1);
            break;
        }
    letgo:
        o->grace -= m1_frameRate42C85C;
        if (0.0f >= o->grace)
            o->step = 5;
        break;
    case 2:
        o->voice = sub_000494D0(0x32, ow->pos, 1);
        o->fx2 = sub_00036750(o->owner, 0);
        r1c_NodeChainRun(o->fx2, 0);
        sub_00033A70(o->fx);
        o->fx = 0;
        sub_000A4010(o, 1);
        o->turn = 1.7f;
        o->sparkWait = 0.0f;
        o->step++;
        /* fall through */
    case 3:
        o->sparkWait -= m1_frameRate42C85C;
        if (0.0f >= o->sparkWait) {
            o->sparkWait = 0.1f;
            sub_000F5D40(v1, ow->pos);
            v1[1] -= 10.0f;
            sub_001ADBA0(v2, ow->basis->row2, -1.0f);
            m1_FxAdd0C4DF0(ow, 0, 60.0f, 0, 8.0f, 0.1f, 2.0f, v1, v3, v2);
        }
        if (a80_ModeFlag1() == 1) {
            o->step = 10;
            break;
        }
        o->turn -= m1_frameRate42C85C;
        if (0.0f >= o->turn) {
            o->turn = 7.15f;
            o->held = 0.0f;
            o->step -= 2;
        }
        if (!sub_00097A40(o))
            goto letgo;
        o->grace = 1.0f;
        break;
    case 5:
        aab_Free33A40(o->fx);
        o->fx = 0;
        aab_Free33A40(o->fx2);
        o->fx2 = 0;
        m1_SndStop048250b(o->voice);
    next:
        o->voice = -1;
        o->step++;
        break;
    case 6:
        if (sub_00097A40(o))
            o->step = 0;
        if (a80_ModeFlag1() == 1)
            o->step = 10;
        break;
    case 10:
        r6e_ActorShow(o, 0);
        ow->flags10 |= 1;
        o->flags11C |= 0x1000;
        sub_00033A70(o->fx);
        o->fx = 0;
        m1_SndStop048250(o->voice);
        goto next;
    case 11:
        if (sub_000D9A70(0x1C) && !sub_000D9A70(0x1C3)) {
            sub_00033A70(o->fx);
            o->fx = sub_00036750(o->owner, 1);
            r6e_ActorShow(o, 1);
            ow->flags10 &= ~1u;
            o->flags11C &= ~0x1000u;
            o->step = 5;
        }
        break;
    case 0x32:
        r6e_ActorShow(o, 0);
        sub_00033A70(o->fx);
        sub_00033A70(o->fx2);
        m1_SndStop048250(o->voice);
        o->voice = -1;
        aab_Hide1B3F0(o->owner);
        o->flags |= 0x40;
        o->flags11C |= 0x1000;
        o->step = 0x63;
        break;
    case 0x63:
        sub_000A41D0(o, -1);
        break;
    }
    if ((o->flags & 1) && o->step != 0) {
        if (sub_000CF6C0() == -1 || (o->flags11C & 0x1000))
            ow->flags10 |= 1;
        else
            ow->flags10 &= ~1u;
    }
}
