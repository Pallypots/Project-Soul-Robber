/* Area m1, file 639: walker next waypoint pick, second table (0x00135AC0). Names inferred. */
#include <stdint.h>

/* Waypoint record (0x38 bytes, as in m1_638.c). */
typedef struct M1Pt639 { float v[3][4]; int32_t key30[2]; } M1Pt639;
typedef struct M1Walk639 {
    uint8_t  unk000[0x08];
    uint32_t flags08;       /* +0x08 bit 0 must be set */
    uint8_t  unk00C[0x170 - 0x0C];
    int32_t  cur170;        /* +0x170 */
    int32_t  next174;       /* +0x174 */
} M1Walk639;
typedef struct M1WalkObj639 { uint8_t unk000[0x278]; M1Walk639 *walk278; } M1WalkObj639;
typedef struct M1Pos639 { uint8_t unk00[0x60]; float pos60[4]; } M1Pos639;
extern M1Pt639   m1_pts31C878[];        /* 0x0031C878 */
extern M1Pos639 *g_playerPos420E98;     /* 0x00420E98 */
int   sub_001C7EE1(void);
int   sub_00145800(int lo, int hi);
void  sub_001AD9F0(float *d, const float *a, const float *b);
void  sub_001AD7E0(float *d, const float *a);
float sub_001AD9D0(const float *a, const float *b);

/* 0x00135AC0: same as 0x0012E040 for the waypoints at 0x0031C878: choose
   the next waypoint of o's walker: one time in four a
   random linked point (ten tries, else the first link); otherwise the linked
   point whose ground direction from tgt is least aligned with the direction
   from tgt to the player. Hangs without a walker flag or a result.
   regargs: o=EAX. */
void m1_WalkPickNext135AC0(M1WalkObj639 *o, M1Pos639 *tgt)
{
    M1Walk639 *w = o->walk278;
    M1Pt639 *pt;
    float away[4], dir[4];
    float best, dot;
    int pick, i, r, n;
    int32_t *link;
    volatile int sz;    /* keeps the original's imul by 0x38 */

    if (!(w->flags08 & 1))
        for (;;) ;
    sz = (int)sizeof(M1Pt639);
    pt = (M1Pt639 *)((uint8_t *)m1_pts31C878 + w->cur170 * sz);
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
            sub_001AD9F0(dir, m1_pts31C878[n].v[0], tgt->pos60);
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
    w->next174 = pick;
}
