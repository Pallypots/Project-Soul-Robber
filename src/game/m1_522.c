/* Area m1, file 522: bone sway. Names inferred. */
#include <stdint.h>

typedef struct M1Bone522 {                /* 0x108 bytes */
    float    row00[4], row10[4], row20[4], pos30[4];
    uint8_t  unk40[0x70 - 0x40];
    float    p70[4];                  /* +0x70 */
    uint8_t  unk80[0x90 - 0x80];
    uint32_t flags90;                 /* +0x90 */
    uint8_t  unk94[0x108 - 0x94];
} M1Bone522;

typedef struct M1Skel522 {
    uint8_t  unk00[0xC0];
    uint32_t countC0;                 /* +0xC0 */
    M1Bone522 *bonesC4;               /* +0xC4 */
} M1Skel522;

typedef struct M1Body522 {
    uint8_t  unk00[0x20];
    M1Skel522 *skel20;                /* +0x20 */
    uint8_t  unk24[0x60 - 0x24];
    float    pos60[4];                /* +0x60 */
} M1Body522;

typedef struct M1Actor522 {
    uint8_t  unk000[4];
    int32_t  kind04;                  /* +0x004 */
    uint8_t  unk008[0x120 - 0x8];
    M1Body522 *body120;               /* +0x120 */
    M1Body522 *target124;             /* +0x124 */
} M1Actor522;

extern M1Body522 *aab_player;
extern float m1_frameTime42C858;
void sub_001AD9F0(float *d, const float *a, const float *b);
void m1_FlatNorm094680(float *d, const float *s);
void sub_001AD7E0(float *d, const float *s);
void sub_001ADAF0(float *d, const float *a, const float *b);
void sub_001ADBA0(float *d, const float *s, float k);
void sub_001ADA60(float *d, const float *a, const float *b);
void sub_001B2890(float *m, const float *axis, float a);
void sub_000F5D40(float *d, const float *s);

/* 0x000946F0: sway every bone of the body after the root bone picked by kind (9/11/79/91 -> 7, 20 -> 11, 22/144
   -> 5, 24/141 -> 3, 81/252 -> 2, 83/89 -> 9, 151 -> 6, else 1; it is marked 0x20) around an axis built from the
   bone's direction out of the root, by mode: 0 down 2, 1 away from the target, 2 towards it, 3 down 5, with mode
   rates (amount and angle per frame). Bones are marked 0x40; ones marked 0x20 are left alone. Other modes leave
   the rates unset as in the original. */
void m1_BoneSway946F0(M1Actor522 *o, uint32_t mode)
{
    float a, b;
    uint32_t i;
    float v[4], d[4], q[4], m[16];
    M1Body522 *t = o->target124;
    M1Skel522 *s = o->body120->skel20;
    M1Bone522 *root, *r;
    int k;
    if (!t)
        t = aab_player;
    q[0] = 0.0f;
    q[1] = 1.0f;
    q[2] = 0.0f;
    q[3] = 0.0f;
    switch (mode) {
    case 0:
        v[0] = 0.0f;
        v[2] = 0.0f;
        v[1] = -2.0f;
        a = m1_frameTime42C858 * 0.6f;
        b = m1_frameTime42C858 * 0.104719758f;
        break;
    case 1:
        sub_001AD9F0(v, o->body120->pos60, t->pos60);
        m1_FlatNorm094680(v, v);
        v[1] = -1.0f;
        a = m1_frameTime42C858 * 0.3f;
        b = m1_frameTime42C858 * 0.0698131695f;
        break;
    case 2:
        sub_001AD9F0(v, t->pos60, o->body120->pos60);
        m1_FlatNorm094680(v, v);
        v[1] = 0.0f;
        a = m1_frameTime42C858 * 0.2f;
        b = m1_frameTime42C858 * 0.104719758f;
        break;
    case 3:
        v[0] = 0.0f;
        v[2] = 0.0f;
        v[1] = -5.0f;
        a = m1_frameTime42C858 * 0.5f;
        b = m1_frameTime42C858 * 0.139626339f;
        break;
    }
    k = 1;
    switch (o->kind04) {
    case 9: case 11: case 79: case 91: k = 7; break;
    case 20: k = 11; break;
    case 22: case 144: k = 5; break;
    case 24: case 141: k = 3; break;
    case 81: case 252: k = 2; break;
    case 83: case 89: k = 9; break;
    case 151: k = 6; break;
    }
    root = &s->bonesC4[k];
    root->flags90 |= 0x20;
    for (i = 1; i < s->countC0; i++) {
        r = &s->bonesC4[i];
        r->flags90 |= 0x40;
        if (r->flags90 & 0x20)
            continue;
        sub_001AD9F0(d, r->p70, root->p70);
        sub_001AD7E0(d, d);
        sub_001ADAF0(d, d, v);
        sub_001ADBA0(d, d, a);
        d[3] = 1.0f;
        sub_001ADA60(q, d, q);
        sub_001B2890(m, q, b);
        sub_000F5D40(r->row00, &m[0]);
        sub_000F5D40(r->row10, &m[4]);
        sub_000F5D40(r->row20, &m[8]);
        sub_000F5D40(r->pos30, d);
    }
}
