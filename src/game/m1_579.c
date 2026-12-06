/* Area m1, file 579: per-part update of five attached parts (0x000E44E0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Part579 {
    uint8_t unk00[0x20];
    void   *node20;              /* +0x20 */
    uint8_t unk24[0x50 - 0x24];
    float   rx50, ry54;          /* +0x50 */
    uint8_t unk58[0x60 - 0x58];
    float   pos60[4];            /* +0x60 */
    uint8_t unk70[0x80 - 0x70];
    float   vel80[4];            /* +0x80 */
} M1Part579;
typedef struct M1Slot579 {
    M1Part579 *part00;           /* +0x00 */
    M1Part579 *face04;           /* +0x04 face toward this object when set */
    uint8_t    unk08[0x1C - 8];
    int32_t    fn1C;             /* +0x1C index into the part function table */
    float      time20;           /* +0x20 */
    uint8_t    unk24[4];
} M1Slot579;
typedef struct M1Host579 { uint8_t unk00[0x86C]; M1Slot579 slot86C[5]; } M1Host579;

typedef void (*M1PartFn579)(M1Host579 *h, int i);
extern M1PartFn579 m1_partFns317C10[];
extern float m1_frameRate42C85C;
__m128 m1_FlatYaw0E2480(M1Part579 *a, M1Part579 *b);      /* regargs a=EAX b=ECX */
void sub_001AD940(float *m);
void sub_001AD8B0(float *out, const float *m, float a);
void sub_001AD8E0(float *out, const float *m, float a);
void sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */
void sub_000F5D40(float *d, const float *s);                   /* copy vec4 */
void sub_001ADA40(void *node, const float *m);

/* 0x000E44E0: for each of the five slots with a part: run its function from
   the table, advance its timer, turn the part toward its face target if set,
   move it by its velocity (which is then cleared) and load the rotation plus
   position into its node. */
void m1_PartsUpdate0E44E0(M1Host579 *h)
{
    float m[16];
    M1PartFn579 fn;
    M1Part579 *p;
    int32_t *w;                  /* walks &slot86C[i].fn1C */
    float *v;
    int i;

    w = &h->slot86C[0].fn1C;
    for (i = 0; i < 5; i++, w += 10) {
        p = (M1Part579 *)w[-7];
        if (!p)
            continue;
        if (!h) for (;;) ;
        fn = m1_partFns317C10[w[0]];
        if (!fn) for (;;) ;
        fn(h, i);
        ((float *)w)[1] += m1_frameRate42C85C;
        if (w[-6])
            _mm_store_ss(&p->ry54, m1_FlatYaw0E2480(p, (M1Part579 *)w[-6]));
        sub_001AD940(m);
        sub_001AD8B0(m, m, p->rx50);
        sub_001AD8E0(m, m, p->ry54);
        v = p->vel80;
        sub_001ADAF0(p->pos60, p->pos60, v);
        v[0] = v[1] = v[2] = 0.0f;
        v[3] = p->pos60[3] = 1.0f;
        sub_000F5D40(&m[12], p->pos60);
        sub_001ADA40(p->node20, m);
    }
}
