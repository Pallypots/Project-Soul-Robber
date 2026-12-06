/* Area m1, file 681: carried-object follow state (0x0CAF80). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M1Node681 {
    uint8_t  unk00[0x30];
    float    m30[4];        /* +0x30 */
    uint8_t  unk40[0x88 - 0x40];
    struct M1Node681 *next88; /* +0x88 */
} M1Node681;
typedef struct M1Xf681 {
    uint8_t  unk00[0x70];
    float    pos70[4];      /* +0x70 */
} M1Xf681;
typedef struct M1Rig681 {
    uint8_t  unk000[0x374];
    float    at374[4];      /* +0x374 */
    float    eye384[4];     /* +0x384 */
    float    back394;       /* +0x394 pull-back distance */
    float    f398;          /* +0x398 */
    uint8_t  unk39C[0x3B0 - 0x39C];
    struct { uint8_t u[0x20]; struct { uint8_t u[0x88]; M1Node681 *n88; } *p20; } *p3B0; /* +0x3B0 */
} M1Rig681;
typedef struct M1Obj681 {
    uint8_t  unk00[0x20];
    M1Xf681 *xf20;          /* +0x20 */
    uint8_t  unk24[0x60 - 0x24];
    float    pos60[4];      /* +0x60 */
    float    scale70[3];    /* +0x70 */
} M1Obj681;
typedef struct M1Ctl681 {
    uint8_t   unk000[0x108];
    int32_t   i108;         /* +0x108 */
    uint8_t   unk10C[0x5B0 - 0x10C];
    uint8_t   aim5B0[0xEF8 - 0x5B0]; /* +0x5B0 */
    int32_t   modeEF8;      /* +0xEF8 */
    M1Obj681 *objEFC;       /* +0xEFC */
    uint8_t   aimF00[0xFA8 - 0xF00]; /* +0xF00 */
    int32_t   heldFA8;      /* +0xFA8 */
} M1Ctl681;

extern M1Rig681 *g_42C8EC;                                    /* 0x0042C8EC */
void r2d_RigSetAim(M1Rig681 *r, void *aim, float a, float b);  /* 0x000D45B0 */
void r2d_ObjCompValue(M1Obj681 *o, M1Xf681 **out);            /* 0x000EDDA0 */
void r2c_Vec4Copy(float *d, const float *s);                  /* 0x000F5D40 */
void a80_ForwardDefault(float (*m)[4], const float *dir);     /* 0x00082F00 */
void r4e_VecNormalize3(float *out, const float *in);          /* 0x001AD7E0 */
void aac_Scale3(float *d, const float *s, float k);           /* 0x001ADB60 */
void r4e_VecScale4(float *d, const float *s, float k);        /* 0x001ADBA0 */
void rbi_MatCopy(M1Xf681 *d, float (*s)[4]);                  /* 0x001ADA40 */
void sub_0001F100(M1Obj681 *o, int a, int b);
void m1_CostumeDrain0CAEC0(M1Ctl681 *c);

/* 0x000CAF80: mode 2 aims the rig at +0x5B0; mode 1 follows the carried
   object: with none the mode becomes 4. Once its holder is found, a held
   object takes bones 14/15 of the rig's chain as offsets, gets a matrix
   facing from the eye to the target (scaled by its own scale, placed at
   holder + offset + target and pulled back by +0x394) and its position at
   the eye; then the rig aims at +0xF00 and, unless +0x398 is below 1.0,
   the object is turned and released. Not yet held: aim at the holder and
   hold it when +0x398 is below 1.0. Ends with the costume drain. */
void m1_CarryFollow0CAF80(M1Ctl681 *c)
{
    M1Rig681 *r = g_42C8EC;
    M1Obj681 *p;
    M1Xf681  *found;
    M1Xf681  *xf;
    M1Node681 *n;
    float *eye, *a, *dst;
    float v[4], d[4], b15[4], b14[4], m[4][4];
    int i;

    switch (c->modeEF8) {
    case 2:
        r2d_RigSetAim(r, c->aim5B0, 1.0f, -1.0f);
        return;
    case 1:
        p = c->objEFC;
        found = 0;
        if (p == 0) {
            c->modeEF8 = 4;
            return;
        }
        r2d_ObjCompValue(p, &found);
        if (found == 0)
            goto drain;
        if (c->heldFA8 != 0) {
            b15[0] = 0.0f; b15[1] = 0.0f; b15[2] = 0.0f; b15[3] = 1.0f;
            b14[0] = 0.0f; b14[1] = 0.0f; b14[2] = 0.0f; b14[3] = 1.0f;
            v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 1.0f;
            d[0] = 0.0f; d[1] = 0.0f; d[2] = 0.0f; d[3] = 1.0f;
            n = r->p3B0->p20->n88->next88;
            for (i = 0; i < 16; i++) {
                if (i == 15)
                    dst = b15;
                else if (i == 14)
                    dst = b14;
                else
                    goto next;
                r2c_Vec4Copy(dst, n->m30);
next:
                n = n->next88;
            }
            eye = r->eye384;
            v[0] = r->at374[0] - eye[0];
            v[1] = r->at374[1] - eye[1];
            v[2] = r->at374[2] - eye[2];
            v[3] = r->at374[3];
            a80_ForwardDefault(m, v);
            r4e_VecNormalize3(d, v);
            aac_Scale3(d, d, 0.0f - r->back394);
            xf = p->xf20;
            a = xf->pos70;
            v[0] = a[0] - found->pos70[0];
            v[1] = a[1] - found->pos70[1];
            v[2] = a[2] - found->pos70[2];
            v[0] = v[0] + b15[0] + r->at374[0];
            v[1] = r->at374[1] + (v[1] + b15[1]);
            v[2] = r->at374[2] + (v[2] + b15[2]);
            v[3] = a[3];
            m[3][0] = d[0] + v[0];
            m[3][1] = d[1] + v[1];
            m[3][2] = d[2] + v[2];
            m[3][3] = a[3];
            r4e_VecScale4(m[0], m[0], p->scale70[0]);
            r4e_VecScale4(m[1], m[1], p->scale70[1]);
            r4e_VecScale4(m[2], m[2], p->scale70[2]);
            rbi_MatCopy(p->xf20, m);
            r2c_Vec4Copy(p->pos60, eye);
            r2d_RigSetAim(r, c->aimF00, -1.0f, -1.0f);
            if (1.0f > r->f398) {
                c->heldFA8 = 1;
                goto drain;
            }
            sub_0001F100(p, c->i108, 1);
            c->heldFA8 = 0;
            m1_CostumeDrain0CAEC0(c);
            return;
        }
        r2d_RigSetAim(r, found->pos70, -1.0f, -1.0f);
        c->heldFA8 = 0;
        if (1.0f > r->f398)
            c->heldFA8 = 1;
drain:
        m1_CostumeDrain0CAEC0(c);
    }
}
