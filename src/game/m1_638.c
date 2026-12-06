/* Area m1, file 638: walker next waypoint pick (0x0012E040). Names inferred. */
#include <stdint.h>

/* Waypoint record (0x38 bytes, as M1Pt303 in m1_303.c). */
typedef struct M1Pt638 { float v[3][4]; int32_t key30[2]; } M1Pt638;
typedef struct M1Walk638 {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;       /* +0x0C bit 0 must be set */
    uint8_t  unk010[0x174 - 0x10];
    int32_t  cur174;        /* +0x174 */
    int32_t  next178;       /* +0x178 */
} M1Walk638;
typedef struct M1WalkObj638 { uint8_t unk000[0x278]; M1Walk638 *walk278; } M1WalkObj638;
typedef struct M1Pos638 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos638;
extern M1Pt638   m1_pts31C538[];        /* 0x0031C538 */
extern M1Pos638 *g_playerPos420E98;     /* 0x00420E98 */
int   sub_001C7EE1(void);
int   sub_00145800(int lo, int hi);
void  sub_001AD9F0(float *d, const float *a, const float *b);
void  sub_001AD7E0(float *d, const float *a);
float sub_001AD9D0(const float *a, const float *b);

/* 0x0012E040: choose the next waypoint of o's walker: one time in four a
   random linked point (ten tries, else the first link); otherwise the linked
   point whose ground direction from tgt is least aligned with the direction
   from tgt to the player. Hangs without a walker flag or a result.
   regargs: o=EAX. */
void m1_WalkPickNext12E040(M1WalkObj638 *o, M1Pos638 *tgt)
{
    M1Walk638 *w = o->walk278;
    M1Pt638 *pt;
    float away[4], dir[4];
    float best, dot;
    int pick, i, r, n;
    int32_t *link;
    volatile int sz;    /* keeps the original's imul by 0x38 */

    if (!(w->flags0C & 1))
        for (;;) ;
    sz = (int)sizeof(M1Pt638);
    pt = (M1Pt638 *)((uint8_t *)m1_pts31C538 + w->cur174 * sz);
    pick = -1;
    best = 1.0f;
    if ((sub_001C7EE1() & 3) == 0) {
        for (i = 0; i < 10; i++) {
            r = sub_00145800(0, 1);
            if (pt->key30[r] != -1) {
                pick = pt->key30[r];
                break;
            }
        }
        if (pick == -1)
            pick = pt->key30[0];
    } else {
        sub_001AD9F0(away, g_playerPos420E98->pos60, tgt->pos60);
        away[1] = 0.0f;
        sub_001AD7E0(away, away);
        link = pt->key30;
        for (i = 2; i != 0; i--, link++) {
            n = *link;
            if (n == -1)
                continue;
            sub_001AD9F0(dir, m1_pts31C538[n].v[0], tgt->pos60);
            dir[1] = 0.0f;
            sub_001AD7E0(dir, dir);
            dot = sub_001AD9D0(dir, away);
            if (best >= dot) {
                best = dot;
                pick = n;
            }
        }
    }
    if (pick == -1)
        for (;;) ;
    w->next178 = pick;
}
