/* Area r2c, file 9: boss body set-up (0x00105D80). Names inferred. */
#include <stdint.h>

typedef struct R2cMo9 {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;            /* +0x00C */
    uint32_t flags10;            /* +0x010 */
    uint8_t  unk014[0x14];
    void    *link28;             /* +0x028 */
    uint8_t  unk02C[0x44];
    float    scale70[3];         /* +0x070 */
    float    f7C;                /* +0x07C */
    uint8_t  unk080[0x70];
    int32_t  iF0, iF4;           /* +0x0F0 */
    uint8_t  unk0F8[0x24];
    int32_t  i11C, i120, i124;   /* +0x11C */
} R2cMo9;
typedef struct R2cMe9 {
    uint8_t  unk00[0x10];
    uint32_t flags10;            /* +0x10 */
    int32_t  kind14;             /* +0x14 */
    float    f18;                /* +0x18 */
    uint8_t  unk1C[8];
    void   (*fn24)(void);        /* +0x24 */
    void   (*fn28)(void);        /* +0x28 */
} R2cMe9;
typedef struct R2cMa9 { uint8_t unk00[0x74]; const void *t74, *t78; } R2cMa9;
typedef struct R2cScr9 {
    uint8_t  unk000[0x90];
    void    *h90;                /* +0x090 */
    int32_t  i94, i98;           /* +0x094 */
    uint8_t  unk09C[0x1B0 - 0x9C];
    float    f1B0;               /* +0x1B0 */
    uint8_t  unk1B4[0x10];
    int32_t  i1C4;               /* +0x1C4 */
    uint8_t  unk1C8[0x20];
    float    v1E8[4];            /* +0x1E8 */
    float    v1F8[4];            /* +0x1F8 */
    uint8_t  unk208[0x94];
    int32_t  i29C;               /* +0x29C */
    int32_t  a2A0[12];           /* +0x2A0 */
    float    f2D0;               /* +0x2D0 */
    uint8_t  unk2D4[0x10];
    int32_t  a2E4[12];           /* +0x2E4 */
} R2cScr9;

extern R2cScr9 *b10_scr;                         /* 0x003F6130 */
extern const float r2c_v278DF0[], r2c_v278E04[], r2c_v278E14[], r2c_v278E24[];
extern const uint8_t r2c_tab3194D8[], r2c_tab319530[];
void *sub_0001D960(R2cMo9 *o, int k);
void  sub_000F5D60(R2cMo9 *o, float a, float b, float c, const float *v);
void  sub_000F5DD0(R2cMo9 *o, float a, float b, const float *v);
void  r2d_MoverSet(R2cMo9 *o, float a, const float *v, const float *w);
void  sub_000F3B70(R2cMo9 *o, int a);
void  sub_0001EE80(R2cMo9 *o, void (*fn)(void));
void  sub_0001EEC0(R2cMo9 *o, float k);
void *sub_0001D2B0(R2cMo9 *o, int a);
void *sub_000ED630(int a, int b, int c, int d, int e);
void  sub_00104B70(void);
void  sub_00105A10(void);
void  sub_00196B40(void);

/* 0x00105D80 (regargs o=ESI): set up the boss body: unit scale, movement
   limits and event offsets, handlers on part 0xD, animation tables on part 5,
   the camera link, three companion spawns and a cleared battle state. */
void sub_00105D80(R2cMo9 *o)
{
    R2cMe9 *e = sub_0001D960(o, 0xD);
    R2cMa9 *a = sub_0001D960(o, 5);
    R2cScr9 *s = b10_scr;
    int n;

    o->flags0C |= 3;
    o->flags10 |= 0x4C5;
    e->flags10 |= 0x80000000;
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    o->f7C = 1.0f;
    o->i124 = 1;
    sub_000F5D60(o, 1.0f, -84.0f, 23.5f, r2c_v278DF0);
    sub_000F5DD0(o, 1.0f, 29.0f, r2c_v278E04);
    o->iF0 = 2;
    o->iF4 = 2;
    r2d_MoverSet(o, 1.0f, r2c_v278E14, r2c_v278E24);
    o->i11C = 1;
    o->i120 = 2;
    e->f18 = -15.0f;
    e->kind14 = 0x31;
    e->fn24 = sub_00104B70;
    e->fn28 = sub_00105A10;
    a->t74 = r2c_tab3194D8;
    a->t78 = r2c_tab319530;
    sub_000F3B70(o, 0);
    b10_scr->i94 = 0;
    b10_scr->i98 = 0;
    if (o->link28) {
        sub_0001EE80(o, sub_00196B40);
        s->f1B0 = 4.2f;
        sub_0001EEC0(o, 4.2f);
    }
    s->h90 = sub_0001D2B0(o, 0);
    if (!s->h90)
        for (;;);
    sub_000ED630(3, 0xC, 0, 0, 0);
    sub_000ED630(3, 0xD, 0, 0, 1);
    sub_000ED630(3, 0xD, 0, 0, 2);
    s->i1C4 = 0;
    s->i29C = 0;
    s->f2D0 = 0.0f;
    for (n = 0; n < 12; n++) {
        s->a2A0[n] = 0;
        s->a2E4[n] = 0;
    }
    s->v1F8[3] = 0.0f;
    s->v1F8[0] = 0.0f;
    s->v1F8[1] = 0.0f;
    s->v1F8[2] = 0.0f;
    s->v1E8[0] = 0.0f;
    s->v1E8[1] = 0.0f;
    s->v1E8[2] = 0.0f;
    s->v1E8[3] = 1.0f;
}
