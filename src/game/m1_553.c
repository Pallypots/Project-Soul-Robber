/* Area m1, file 553: scene timeout and camera shake. Names inferred.
   The 0x3F6130 script record is shared by several scenes that lay its middle out
   differently, so this scene uses its own view, as m1_48.c does. Its three 0x54-byte guard
   records start at +0xD8; only their first two words are used here and the third record's
   tail overlaps the scene fields from +0x1B0, so they are reached through a pointer. */
#include <stdint.h>

typedef struct M1Act553 {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;          /* +0x0C */
    uint32_t flags10;          /* +0x10 */
    uint8_t  unk014[0x54 - 0x14];
    float    yaw;              /* +0x54 */
    uint8_t  unk058[0x60 - 0x58];
    float    pos[4];           /* +0x60 */
} M1Act553;
typedef struct M1Guard553 {
    M1Act553 *obj;             /* +0x00 */
    void     *fx;              /* +0x04 */
    uint8_t   unk08[0x54 - 8];
} M1Guard553;
typedef struct M1Scr553 {
    uint8_t   unk000[0x54];
    float     timeLeft;        /* +0x054 */
    uint8_t   unk058[0x8C - 0x58];
    M1Act553 *cam;             /* +0x08C the player-side actor */
    uint8_t   unk090[0xD8 - 0x90];
    uint8_t   guards[0x1B0 - 0xD8];  /* +0x0D8 M1Guard553[3], see above */
    float     camZoom;         /* +0x1B0 */
    float     f1B4;            /* +0x1B4 */
    int32_t   i1B8;            /* +0x1B8 */
    uint8_t   unk1BC[0x1E8 - 0x1BC];
    float     shakeOfs[4];     /* +0x1E8 part 1 offset; [3] is set back to 1 each frame */
    float     shakeX;          /* +0x1F8 */
    float     shakeZ;          /* +0x1FC */
    float     shakeT;          /* +0x200 */
    uint8_t   unk204[0x238 - 0x204];
    int32_t   voice;           /* +0x238 */
    void     *loopFx;          /* +0x23C */
    uint8_t   unk240[0x2E4 - 0x240];
    void     *fx[12];          /* +0x2E4 */
} M1Scr553;

extern M1Scr553 *m1_scr3F6130;
extern float     m1_frameTime42C858;
extern uint8_t   m1_stats41FEC0[];
extern uint8_t  *g_playerObj;
extern uint8_t   m1_snd3E1270[];
extern const float m1_camOfs3194B8[4];   /* 0x003194B8 (0, 0, 55, 1) */
extern const float m1_endPos278DD8[4];   /* 0x00278DD8 (0, 0, -45, 1) */
int    sub_0019BE60(int k);
float  sub_000F3C70(M1Act553 *o);
void   sub_000F3C40(M1Act553 *o);
void   sub_000253D0(int a, int n);
void   b10_ScrApply(int k);
void   b10_ScrSend(int k);
void   sub_000F3B70(M1Act553 *o, int k);
void   sub_0001EEC0(void *o, float v);
void   sub_0001EF00(void *o, const float *v);
void   m1_SndStop048250(int h);
void   sub_00033A40(void *fx);
void   sub_00033A70(void *fx);
uint8_t *sub_0001D0F0(void *o, int part);
void   sub_000F5D40(void *d, const void *s);
void   sub_000D1CA0(void *st, const float *v);
void   sub_000CF330(void *st, const float *pos, float k);
float  sub_000F7C40(void *o, void *tgt, float k);
void   sub_000CFF90(void *st, int a, float t);
void   m1_StatsTick0D1930(void *st);
void   sub_000D3540(void);
void   sub_001908A0(void);
void   sub_00019000(void *s, int v);
void   sub_0001AB00(void *s, int a, int b, int c, int d);
void   sub_000E63A0(int k);
int    sub_001C7EE1(void);
float  m1_Cosf1A3EE0(float a);
float  sub_001A3ED0(float a);
void   sub_001AD940(float *m);
void   sub_001AD8E0(float *d, const float *s, float a);
void   m1_VecXform1AD9B0(float *d, const float *m, const float *v);

/* 0x101EE0: scene clock. Unless input flag 0x10000 is held, the seconds the actor used are
   taken off the clock (and shown); at zero the scene ends: guards and effects are dropped,
   the camera zooms (4.2) back to the actor, which is placed at the end spot facing the
   player, the stats are reset and cue 2 starts. Otherwise a running shake jitters the
   actor's part 1 by a random direction that decays by 2% a frame. */
void m1_ScrClock101EE0(void)
{
    M1Scr553 *s = m1_scr3F6130;
    M1Act553 *a = s->cam;
    M1Guard553 *g;
    void **pf;
    float v[4];
    float m[16];
    float ang;
    float *p;
    int n, i;
    if (sub_0019BE60(0x10000))
        return;
    n = (int)(__int64)sub_000F3C70(a);
    sub_000F3C40(a);
    s->timeLeft -= (float)n;
    if (n > 0)
        sub_000253D0(2, n);
    if (0.0f >= s->timeLeft) {
        s->timeLeft = 0.0f;
        b10_ScrApply(0);
        s->f1B4 = 0.0f;
        s->i1B8 = 0;
        a->flags0C &= ~0xE0u;
        a->flags10 |= 0xD;
        pf = &((M1Guard553 *)s->guards)->fx;
        for (i = 3; i != 0; i--) {
            g = (M1Guard553 *)(pf - 1);
            g->obj->flags10 |= 0xD;
            g->obj->flags0C &= ~0x20u;
            if (*pf) {
                sub_00033A70(*pf);
                *pf = 0;
            }
            pf = &(g + 1)->fx;
        }
        sub_000F3B70(a, 3);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        s->camZoom = 4.2f;
        sub_0001EEC0(a, 4.2f);
        sub_0001EF00(s->cam, v);
        b10_ScrSend(0x24);
        if (s->voice != -1) {
            m1_SndStop048250(s->voice);
            s->voice = -1;
        }
        if (s->loopFx) {
            sub_00033A40(s->loopFx);
            s->loopFx = 0;
        }
        for (i = 0; i < 12; i++) {
            if (s->fx[i]) {
                sub_00033A70(s->fx[i]);
                s->fx[i] = 0;
            }
        }
        s->shakeX = 0.0f;
        s->shakeZ = 0.0f;
        p = s->shakeOfs;
        p[0] = 0.0f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        p[3] = 1.0f;
        sub_000F5D40(sub_0001D0F0(a, 1) + 0x30, p);
        sub_000D1CA0(m1_stats41FEC0, m1_camOfs3194B8);
        sub_000F5D40(a->pos, m1_endPos278DD8);
        sub_000CF330(m1_stats41FEC0, a->pos, 1.0f);
        sub_000F7C40(a, g_playerObj, 3.14159274f);
        sub_000CFF90(m1_stats41FEC0, 1, 36000.0f / m1_frameTime42C858);
        m1_StatsTick0D1930(m1_stats41FEC0);
        sub_000D3540();
        sub_001908A0();
        sub_00019000(m1_snd3E1270, 2);
        sub_0001AB00(m1_snd3E1270, 2, 3, 0x3F, 0);
        sub_000E63A0(6);
        return;
    }
    if (s->shakeT > 0.0f) {
        n = sub_001C7EE1() % 3600 - 1800;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        ang = (float)n * 0.00174532935f;
        v[0] = m1_Cosf1A3EE0(ang) * s->shakeX;
        v[2] = sub_001A3ED0(ang) * s->shakeZ;
        sub_001AD940(m);
        sub_001AD8E0(m, m, a->yaw);
        m1_VecXform1AD9B0(v, m, v);
        p = s->shakeOfs;
        sub_000F5D40(p, v);
        s->shakeX *= 0.98f;
        s->shakeZ *= 0.98f;
        if (0.05f > s->shakeX)
            s->shakeX = 0.0f;
        if (0.05f > s->shakeZ)
            s->shakeZ = 0.0f;
        if (0.0f >= s->shakeX && 0.0f >= s->shakeZ)
            s->shakeT = 0.0f;
    } else {
        s->shakeX = 0.0f;
        s->shakeZ = 0.0f;
        p = s->shakeOfs;
        p[0] = 0.0f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        p[3] = 1.0f;
    }
    s->shakeOfs[3] = 1.0f;
    sub_000F5D40(sub_0001D0F0(a, 1) + 0x30, p);
}
