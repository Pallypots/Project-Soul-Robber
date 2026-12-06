/* Area m1, file 673: debris burst setup (0x191590). Names inferred. */
#include <stdint.h>

/* One debris piece (0x108 bytes): matrix, then the moving part at +0x30. */
typedef struct M1Pc673 {
    float    m00[16];
    float    vel40[4];      /* +0x40 (= mov +0x10) */
    uint8_t  unk50[0x90 - 0x50];
    uint32_t flags90;       /* +0x90 (= mov +0x60) */
    uint8_t  unk94[0x108 - 0x94];
} M1Pc673;
/* Model: its world matrix comes first (passed to the matrix multiply). */
typedef struct M1Set673 {
    uint8_t  unk00[0x8C];
    int32_t  ready8C;       /* +0x8C */
    uint8_t  unk90[0xC0 - 0x90];
    int32_t  countC0;       /* +0xC0 pieces, the first is the base */
    M1Pc673 *pcsC4;         /* +0xC4 */
} M1Set673;
typedef struct M1Ob673 { uint8_t unk00[0x20]; M1Set673 *set20; } M1Ob673;
typedef struct M1Cfg673 { uint8_t unk00[4]; int32_t big04; } M1Cfg673;
typedef struct M1Hd673 { uint8_t unk00[0x74]; M1Cfg673 *cfg74; } M1Hd673;
extern float m1_frameTime42C858;
void sub_0001D7A0(void *o);
void sub_000F3FD0(void *o);
void sub_001AD7C0(void *dst, const void *a, const void *b);   /* matrix multiply */
void r4e_MatIdentity(float *m);                                /* 0x001AD940 */
void sub_001ADBF0(void *d, void *m, const float *v);          /* rotate by euler angles */
void sub_001AD8E0(float *d, const float *m, float a);          /* rotate about Y */
void sub_001AD9B0(float *d, const float *m, const float *v);
void sub_001ADB60(float *d, const float *s, float k);          /* scale */
int  sub_001C7EE1(void);                                       /* rand */

/* 0x191590: after the pieces are ready, every piece but the first gets its matrix from
   o's, a random tumble (1..3, 4..6 and 7..9 thirds of a degree per frame, rounded down
   to whole units), and a launch velocity spread evenly around the vertical axis: forward
   speed 0.75..2.15 and upward -2.2..-3.5, each truncated to a whole number (smaller
   when the config is not the big one). Stack args (o h). */
void m1_DebrisBurst191590(M1Ob673 *o, M1Hd673 *h)
{
    M1Cfg673 *cfg = h->cfg74;
    M1Set673 *s;
    M1Pc673 *p;
    float *mv;
    float dir[4], rot[4], m[16];
    float nf, spd, up;
    int n, i;

    dir[0] = 0.0f;
    dir[1] = 0.0f;
    dir[2] = -1.0f;
    dir[3] = 0.0f;
    sub_0001D7A0(o);
    s = o->set20;
    if (s->ready8C != 1)
        for (;;);
    p = s->pcsC4 + 1;
    n = s->countC0 - 1;
    i = 0;
    if (n <= 0)
        return;
    nf = (float)n;
    do {
        mv = (float *)((uint8_t *)p + 0x30);
        p->flags90 |= 0x40;
        sub_000F3FD0(o);
        sub_001AD7C0(p->vel40, o->set20, p->m00);
        r4e_MatIdentity(p->m00);
        rot[0] = (float)((sub_001C7EE1() % 250 + 100) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[1] = (float)((sub_001C7EE1() % 250 + 400) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[2] = (float)((sub_001C7EE1() % 250 + 700) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[3] = 1.0f;
        sub_001ADBF0(p->m00, p->m00, rot);
        spd = (float)((sub_001C7EE1() % 1400 + 750) / 1000) * m1_frameTime42C858;
        up = (float)((sub_001C7EE1() % 1300 + 2200) / -1000) * m1_frameTime42C858;
        if (cfg->big04 == 0) {
            spd *= 0.779999971f;
            up *= 0.829999983f;
        }
        r4e_MatIdentity(m);
        sub_001AD8E0(m, m, (float)i / nf * 6.28318548f - 3.14159274f);
        sub_001AD9B0(mv, m, dir);
        sub_001ADB60(mv, mv, spd);
        mv[1] = up;
        i++;
        p++;
    } while (i < n);
}

typedef struct M1Wk673 { uint8_t unk00[0x10]; float t10; uint8_t unk14[0x32 - 0x14]; uint16_t h32; } M1Wk673;
typedef struct M1Ai673 { uint8_t unk000[0x278]; M1Wk673 *w278; } M1Ai673;
extern float m1_frameRate42C85C;

/* 0x184CE0: twin of 0x191590 for a second debris set: clears the work half-word +0x32,
   sets its timer +0x10 to 40 units, tumbles 1..3, 3..5 and 6..8 thirds of a degree, and
   launches at forward 0.7..1.7 and upward -1.2..-2.8 (truncated to whole numbers), with
   the velocity's w cleared. Stack args (o e). */
void m1_DebrisBurst184CE0(M1Ob673 *o, M1Ai673 *e)
{
    M1Wk673 *w = e->w278;
    M1Set673 *s;
    M1Pc673 *p;
    float *mv;
    float dir[4], rot[4], m[16];
    float nf, spd, up;
    int n, i;

    dir[0] = 0.0f;
    dir[1] = 0.0f;
    dir[3] = 0.0f;
    dir[2] = -1.0f;
    w->h32 = 0;
    w->t10 = m1_frameRate42C85C * 40.0f;
    s = o->set20;
    if (s->ready8C != 1)
        for (;;);
    p = s->pcsC4 + 1;
    n = s->countC0 - 1;
    i = 0;
    if (n <= 0)
        return;
    nf = (float)n;
    do {
        mv = (float *)((uint8_t *)p + 0x30);
        p->flags90 |= 0x40;
        sub_000F3FD0(o);
        sub_001AD7C0(p->vel40, o->set20, p->m00);
        r4e_MatIdentity(p->m00);
        rot[0] = (float)((sub_001C7EE1() % 250 + 100) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[1] = (float)((sub_001C7EE1() % 250 + 300) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[2] = (float)((sub_001C7EE1() % 250 + 600) / 100) * 3.14159274f * 0.00555555569f * m1_frameTime42C858;
        rot[3] = 1.0f;
        sub_001ADBF0(p->m00, p->m00, rot);
        spd = (float)((sub_001C7EE1() % 1000 + 700) / 1000) * m1_frameTime42C858;
        up = (float)((sub_001C7EE1() % 1600 + 1200) / -1000) * m1_frameTime42C858;
        r4e_MatIdentity(m);
        sub_001AD8E0(m, m, (float)i / nf * 6.28318548f - 3.14159274f);
        sub_001AD9B0(mv, m, dir);
        sub_001ADB60(mv, mv, spd);
        mv[1] = up;
        mv[3] = 0.0f;
        i++;
        p++;
    } while (i < n);
}
