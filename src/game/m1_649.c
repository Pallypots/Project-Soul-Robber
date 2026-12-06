/* Area m1, file 649: boss body setup (0x000F59F0). Names inferred. */
#include <stdint.h>

typedef struct M1BossO649 {
    uint8_t  unk000[4];
    int32_t  kind04, id08;  /* +0x04, +0x08 */
    uint32_t flags0C;       /* +0x0C */
    uint32_t flags10;       /* +0x10 */
    uint8_t  unk014[0x70 - 0x14];
    float    s70, s74, s78, s7C;    /* +0x70..+0x7C */
    uint8_t  unk080[0xF0 - 0x80];
    int32_t  fF0, fF4;      /* +0xF0, +0xF4 */
    uint8_t  unk0F8[0x11C - 0xF8];
    int32_t  f11C, f120, f124;      /* +0x11C..+0x124 */
} M1BossO649;
typedef void (*M1BossFn649)(void);
typedef struct M1BossE649 {
    uint8_t  unk00[0x10];
    uint32_t flags10;       /* +0x10 */
    int32_t  f14;           /* +0x14 */
    float    f18, f1C;      /* +0x18, +0x1C */
    uint8_t  unk20[4];
    M1BossFn649 fn24, fn28, fn2C;   /* +0x24..+0x2C */
} M1BossE649;
typedef struct M1BossH649 {
    uint8_t  unk00[0x54];
    float    f54, f58;      /* +0x54, +0x58 */
    uint8_t  unk5C[0x74 - 0x5C];
    const void *t74, *t78;  /* +0x74, +0x78 */
    uint8_t  unk7C[0x90 - 0x7C];
    int32_t  f90;           /* +0x90 */
    uint8_t  unk94[0xB4 - 0x94];
    float    fB4;           /* +0xB4 */
    void    *jB8, *jBC;     /* +0xB8, +0xBC */
    float    mC0[4][4];     /* +0xC0 */
    int32_t  f100, f104, f108;      /* +0x100..+0x108 */
    uint8_t  unk10C[0x120 - 0x10C];
    float    f120;          /* +0x120 */
} M1BossH649;
typedef struct M1BossMgr649 { uint8_t unk00[0x8C]; void *body8C; } M1BossMgr649;
extern M1BossMgr649 *m1_cam3F610C;     /* 0x003F610C */
extern void         *m1_camH3F6110;    /* 0x003F6110 */
extern const float m1_bossLaunch2787F0[], m1_bossJump278804[], m1_bossMoveA278814[], m1_bossMoveB278824[];
extern const uint8_t m1_bossTabA318DD8[], m1_bossTabB318DF8[];
void *sub_0001D960(M1BossO649 *o, int k);
void  sub_000F5D60(M1BossO649 *o, float a, float b, float c, const float *v);
void  sub_000F5DD0(M1BossO649 *o, float a, float b, const float *v);
void  r2d_MoverSet(M1BossO649 *o, float a, const float *v, const float *w);   /* 0x000F5E30 */
void  sub_000F42C0(void);
void  m1_BossStageF56B0(void);
void  sub_000F4E90(void);
void  acb_SetBoss50(M1BossO649 *o, int v);              /* 0x000F3B70 */
float rfl_TableValue(int kind, int id, int v);          /* 0x00171D50 */
void  afc_ChangeState(void *o, void *st, int v);        /* 0x000F3D10 */
void *sub_0001D0F0(M1BossO649 *o, int k);
void  r4f_MatCopy1ADA40(float (*d)[4], const void *s);  /* 0x001ADA40 */

/* 0x000F59F0: set up boss body o: flags, unit scale, launch / jump / move
   tables, event offsets and handlers, its animation tables and range value,
   wake the stage camera, and take joints 0xD and 0xE (copying the second's
   matrix). regargs: o=ESI. */
void m1_BossInitF59F0(M1BossO649 *o)
{
    M1BossE649 *e = (M1BossE649 *)sub_0001D960(o, 0xD);
    M1BossH649 *h = (M1BossH649 *)sub_0001D960(o, 5);
    float v;
    void *m, *a;

    o->flags0C = (o->flags0C & ~0xE0u) | 3;
    o->flags10 |= 0x481;
    e->flags10 |= 0x80000000u;
    o->s78 = 1.0f;
    o->s74 = 1.0f;
    o->s70 = 1.0f;
    o->s7C = 1.0f;
    o->f124 = 0;
    sub_000F5D60(o, 1.0f, -12.0f, 5.6f, m1_bossLaunch2787F0);
    sub_000F5DD0(o, 1.0f, 1.7f, m1_bossJump278804);
    o->fF0 = 2;
    o->fF4 = 2;
    r2d_MoverSet(o, 1.0f, m1_bossMoveA278814, m1_bossMoveB278824);
    o->f11C = 1;
    o->f120 = 2;
    e->f18 = -5.0f;
    e->f1C = -18.0f;
    e->f14 = 0x10;
    e->fn24 = sub_000F42C0;
    e->fn28 = m1_BossStageF56B0;
    e->fn2C = sub_000F4E90;
    h->t74 = m1_bossTabA318DD8;
    h->t78 = m1_bossTabB318DF8;
    acb_SetBoss50(o, 0);
    v = rfl_TableValue(o->kind04, o->id08, 0);
    h->f58 = v;
    h->f54 = v;
    m = m1_cam3F610C->body8C;
    if (!m)
        for (;;) ;
    a = m1_camH3F6110;
    if (!a)
        for (;;) ;
    afc_ChangeState(m, a, 0);
    h->jB8 = sub_0001D0F0(o, 0xD);
    h->jBC = sub_0001D0F0(o, 0xE);
    r4f_MatCopy1ADA40(h->mC0, h->jBC);
    h->f104 = 0;
    h->f108 = 0;
    h->f90 = 0;
    h->f100 = 1;
    h->fB4 = 0.0f;
    h->f120 = 0.0f;
}
