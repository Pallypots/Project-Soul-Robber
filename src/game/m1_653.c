/* Area m1, file 653: can this hit land from the front (0x0011A120). Names inferred. */
#include <stdint.h>

typedef struct M1FhTr653 { uint8_t unk00[4]; uint32_t flags04; } M1FhTr653;
typedef struct M1FhO653 {
    uint8_t    unk00[0x20];
    union { uint32_t flags20; struct { uint8_t lo20[2]; uint8_t b22; } s; } u20;  /* +0x20 */
    uint8_t    unk24[0x50 - 0x24];
    int32_t    state50;     /* +0x50 */
    uint8_t    unk54[4];
    int32_t    f58;         /* +0x58 */
    uint8_t    unk5C[0x278 - 0x5C];
    M1FhTr653 *t278;        /* +0x278 */
} M1FhO653;
typedef struct M1FhX653 {
    uint8_t unk00[8];
    int32_t kind08;         /* +0x08 */
    uint8_t unk0C[0x54 - 0x0C];
    float   yaw54;          /* +0x54 */
    uint8_t unk58[8];
    float   pos60[4];       /* +0x60 */
} M1FhX653;
typedef struct M1FhHit653 { int32_t kind00; uint8_t unk04[0x1C]; float v20[4]; } M1FhHit653;
extern M1FhX653 *g_playerObj;
void  sub_001AD940(float *m);
void  sub_001AD8E0(float *d, const float *s, float a);
void  sub_001AD9B0(float *d, const float *m, const float *v);
void  sub_000F5D40(void *d, const void *s);
float aac_Dot3(const float *a, const float *b);

/* 0x0011A120: o (with flag 0x10000) is hit by hit p while x faces it:
   0 when the hit comes from behind x's facing; with track flag 2, 1 for hit
   kinds 1-3, 5 and 14; otherwise 2 for kinds 1-10, 14 and 29-31 (32: only
   when x is kind 3) unless o is in states 10, 11, 13, 0x17 or a held 8.
   regargs: o=EAX x=EDI. */
int m1_FrontHit11A120(M1FhO653 *o, M1FhX653 *x, M1FhHit653 *p)
{
    int r;
    float v[4];
    float d[4];
    float m[16];
    uint32_t f, held;

    if (!(o->u20.s.b22 & 1))
        return 0;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -1.0f;
    v[3] = 0.0f;
    sub_001AD940(m);
    sub_001AD8E0(m, m, x->yaw54);
    sub_001AD9B0(v, m, v);
    if (p->kind00 == 5) {
        d[0] = x->pos60[0] - g_playerObj->pos60[0];
        d[1] = x->pos60[1] - g_playerObj->pos60[1];
        d[2] = x->pos60[2] - g_playerObj->pos60[2];
        d[3] = x->pos60[3];
    } else
        sub_000F5D40(d, p->v20);
    if (aac_Dot3(v, d) >= 0.0f)
        return 0;
    f = o->t278->flags04;
    if (f & 2) {
        switch (p->kind00) {
        case 1: case 2: case 3: case 5: case 14:
            return 1;
        }
        return 0;
    }
    held = o->u20.flags20 & 1;
    if (held && !(f & 1))
        return r;
    if (o->state50 == 10 || o->state50 == 11 || o->state50 == 13 || o->state50 == 0x17)
        return 0;
    if (o->state50 == 8 && (held || o->f58 == 1))
        return 0;
    switch (p->kind00) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    case 14: case 29: case 30: case 31:
        return 2;
    case 32:
        return (x->kind08 != 3) - 1 & 2;
    }
    return 0;
}
