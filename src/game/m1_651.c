/* Area m1, file 651: drifting body step (0x0010CB60). Names inferred. */
#include <stdint.h>

typedef struct M1DrIn651 { uint8_t unk00[0x70]; float v70[4]; } M1DrIn651;
typedef struct M1DrO651 {
    uint8_t    unk00[0x34];
    M1DrIn651 *in34;        /* +0x34 */
    uint8_t    unk38[0x54 - 0x38];
    float      yaw54;       /* +0x54 */
    uint8_t    unk58[8];
    float      pos60[4];    /* +0x60 */
    uint8_t    unk70[0x10];
    float      v80[4];      /* +0x80 */
    uint8_t    unk90[0x10];
    float      fA0;         /* +0xA0 */
    uint8_t    unkA4[4];
    float      fA8;         /* +0xA8 */
    uint8_t    unkAC[0xD8 - 0xAC];
    float      fD8;         /* +0xD8 */
    uint8_t    unkDC[4];
    float      fE0;         /* +0xE0 */
} M1DrO651;
typedef struct M1DrS651 {
    uint8_t unk00[0xD8];
    float   scaleD8;        /* +0xD8 */
    uint8_t unkDC[0x15C - 0xDC];
    float   vel15C[2];      /* +0x15C */
    float   off164[2];      /* +0x164 */
    uint8_t unk16C[0x17C - 0x16C];
    int32_t lift17C;        /* +0x17C */
    int32_t aim180;         /* +0x180 */
} M1DrS651;
M1DrS651 *sub_0001D960(M1DrO651 *o, int k);
uint8_t  *sub_0001D0F0(void *o, int part);
void sub_001AD940(float *m);
void sub_001AD8E0(float *d, const float *s, float a);
void sub_001ADBA0(float *d, const float *s, float k);
void sub_001AD9B0(float *d, const float *m, const float *v);
void sub_001ADAF0(float *d, const float *a, const float *b);
void aab_Vec1AD9F0(float *d, const float *a, const float *b);

static __forceinline void m1_Add3_651(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
    d[3] = a[3];
}

/* 0x0010CB60: move o's drift offset by its velocity, turn it by o's yaw,
   add the scaled input vector and move o by it; clear +0x80, lift by one
   when asked, then aim +0xD8/+0xA0 and +0xE0/+0xA8 at part 3 (or zero).
   regargs: o=EBX. */
void m1_DriftStep10CB60(M1DrO651 *o)
{
    M1DrS651 *s = sub_0001D960(o, 5);
    float v[4];
    float m[16];
    float x, z;

    v[0] = 0.0f;
    v[1] = s->off164[0];
    v[2] = s->off164[1];
    v[3] = 1.0f;
    s->off164[0] = s->vel15C[0] + s->off164[0];
    s->off164[1] = s->vel15C[1] + s->off164[1];
    sub_001AD940(m);
    sub_001AD8E0(m, m, o->yaw54);
    sub_001ADBA0(o->in34->v70, o->in34->v70, s->scaleD8);
    m1_Add3_651(v, o->in34->v70, v);
    sub_001AD9B0(v, m, v);
    m1_Add3_651(o->pos60, o->pos60, v);
    sub_001ADAF0(o->pos60, o->pos60, o->v80);
    o->v80[0] = 0.0f;
    o->v80[1] = 0.0f;
    o->v80[2] = 0.0f;
    o->v80[3] = 1.0f;
    if (s->lift17C != 0)
        o->pos60[1] += 1.0f;
    o->pos60[3] = 1.0f;
    if (s->aim180 != 0) {
        aab_Vec1AD9F0(v, (float *)(sub_0001D0F0(o, 3) + 0x70), o->pos60);
        x = v[0];
        o->fD8 = x;
        o->fA0 = x;
        z = v[2];
    } else {
        o->fD8 = 0.0f;
        o->fA0 = 0.0f;
        z = 0.0f;
    }
    o->fE0 = z;
    o->fA8 = z;
}
