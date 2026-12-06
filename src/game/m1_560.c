/* Area m1, file 560: entity record reset (0x000A3810). Names inferred. */
#include <stdint.h>

typedef struct M1EntR560 {
    int32_t  i00, i04, i08;      /* +0x000 */
    float    f0C, f10;           /* +0x00C */
    int32_t  i14, i18;           /* +0x014 */
    uint8_t  unk01C[4];
    float    s20[7];             /* +0x020 scales, 1.0 */
    int32_t  i3C, i40, i44, i48; /* +0x03C */
    float    f4C;                /* +0x04C */
    float    q50[4];             /* +0x050 */
    uint8_t  unk060[0x10];
    float    q70[4], q80[4], q90[4], qA0[4];  /* +0x070 */
    uint8_t  unk0B0[0x10];
    float    mC0[16];            /* +0x0C0 */
    float    w100[4];            /* +0x100 */
    int32_t  n110[4];            /* +0x110 */
    int32_t  i120, i124, i128;   /* +0x120 */
    int32_t  z12C[8];            /* +0x12C */
    int32_t  i14C, i150;         /* +0x14C */
    int32_t  id154[2];           /* +0x154 */
} M1EntR560;

void sub_001AD940(float *m);     /* identity */

#define Q_IDENT(q) ((q)[2] = 0.0f, (q)[1] = 0.0f, (q)[0] = 0.0f)

/* 0x000A3810: reset an entity record: counters and ids to 0/-1, five
   orientation blocks to (0,0,0,1), the matrix at +0xC0 to identity, the seven
   scales at +0x20 to 1, the four weight/count pairs and the slot tables to 0
   and both ids at +0x154 to -1.  regargs: e=ESI. */
void sub_000A3810(M1EntR560 *e)
{
    int32_t *p;
    volatile int n;

    e->i00 = 0;
    e->i04 = 0;
    e->i08 = 0;
    e->f0C = 0.0f;
    e->f10 = 1.0f;
    e->i3C = -1;
    e->i40 = 0;
    e->i44 = -1;
    e->i48 = 0;
    e->f4C = 0.0f;
    e->i120 = 0;
    e->i124 = 0;
    e->i128 = 0;
    Q_IDENT(e->q50);
    Q_IDENT(e->q70);
    Q_IDENT(e->q80);
    Q_IDENT(e->q90);
    Q_IDENT(e->qA0);
    e->qA0[3] = 1.0f;
    e->q90[3] = 1.0f;
    e->q80[3] = 1.0f;
    e->q70[3] = 1.0f;
    e->q50[3] = 1.0f;
    sub_001AD940(e->mC0);
    e->i14 = 0;
    e->i18 = 0;
    e->s20[2] = 1.0f;
    e->s20[1] = 1.0f;
    e->s20[0] = 1.0f;
    e->s20[6] = 1.0f;
    e->s20[5] = 1.0f;
    e->s20[4] = 1.0f;
    e->s20[3] = 1.0f;
    p = e->n110;
    for (n = 4; n; n--) {
        ((float *)p)[-4] = 0.0f;
        *p = 0;
        p++;
    }
    e->z12C[0] = 0; e->z12C[1] = 0; e->z12C[2] = 0; e->z12C[3] = 0;
    e->z12C[4] = 0; e->z12C[5] = 0; e->z12C[6] = 0; e->z12C[7] = 0;
    e->i14C = 0;
    e->i150 = 0;
    e->id154[0] = -1;
    e->id154[1] = -1;
}
