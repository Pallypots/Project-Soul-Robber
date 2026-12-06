/* Area m1, file 652: camera box from two bones (0x0011F0C0). Names inferred. */
#include <stdint.h>

typedef struct M1CbT652 { uint8_t unk00[4]; uint32_t flags04; } M1CbT652;
typedef struct M1CbA652 { uint8_t unk00[0x278]; M1CbT652 *t278; } M1CbA652;
typedef struct M1CbO652 {
    uint8_t unk00[0x60];
    float   pos60[4];       /* +0x60 */
    uint8_t unk70[0xA0 - 0x70];
    float   vA0[4];         /* +0xA0 */
    float   fB0;            /* +0xB0 */
    float   fB4;            /* +0xB4 */
    uint8_t unkB8[0xD8 - 0xB8];
    float   vD8[4];         /* +0xD8 */
    float   fE8;            /* +0xE8 */
    uint8_t unkEC[0xF8 - 0xEC];
    float   vF8[4];         /* +0xF8 */
    float   v108[4];        /* +0x108 */
} M1CbO652;
void  sub_00145F40(void *o, int bone, float *m);
void  aab_Vec1AD9F0(float *d, const float *a, const float *b);
float sub_001A3F30(float x);    /* fabsf */

static __forceinline void m1_Unit652(float *v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
}

/* 0x0011F0C0: lay out o's camera box. Unless a's track has flag 0x40000000,
   take bone 2's position relative to o and a height of |bone 5 - o - d.y|
   (at least 3); otherwise everything is zero and the height 5. Fills the
   boxes at +0xA0, +0xD8, +0xF8 and +0x108. regargs: a=EAX o=ESI. */
void m1_CamBox11F0C0(M1CbA652 *a, M1CbO652 *o)
{
    float m[16];
    float d[4];
    float x, y, z, h;

    if (a->t278->flags04 & 0x40000000) {
        h = 5.0f;
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    } else {
        sub_00145F40(o, 2, m);
        aab_Vec1AD9F0(d, &m[12], o->pos60);
        sub_00145F40(o, 5, m);
        h = sub_001A3F30(m[13] - o->pos60[1] - d[1]);
        x = d[0];
        y = d[1];
        z = d[2];
        if (3.0f > h)
            h = 3.0f;
    }
    m1_Unit652(o->vA0);
    o->vA0[0] = x;
    o->vA0[2] = z;
    h += 2.0f;
    o->vA0[1] = y + h;
    o->fB0 = 5.0f;
    o->fB4 = 0.0f - h * 2.0f;
    m1_Unit652(o->vD8);
    o->vD8[0] = x;
    o->vD8[2] = z;
    o->fE8 = 5.0f;
    o->vD8[1] = y - 6.0f;
    m1_Unit652(o->vF8);
    m1_Unit652(o->v108);
    o->v108[0] = x;
    o->vF8[0] = x;
    o->v108[2] = z;
    o->vF8[2] = z;
    o->vF8[1] = y - 6.0f;
    o->v108[1] = y + 2.0f;
}
