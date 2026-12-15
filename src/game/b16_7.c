/* Area b16, group 7: second-flyer spawn setup (0x0016C0D0). Names inferred. */
#include <stdint.h>

typedef struct B16Fw7 {             /* 0x18-byte work record (pool at 0x003F8C20) */
    uint32_t flags;                 /* +0x00 bit 1 used as flyer, bit 2 second flyer */
    float    f04;                   /* +0x04 */
    uint8_t  unk08[8];
    float   *target10;              /* +0x10 position followed */
    void    *owner14;               /* +0x14 model */
} B16Fw7;
typedef struct B16Fm7 {             /* model fields set here */
    uint8_t  unk000[0xC];
    uint32_t flags0C;               /* +0x00C */
    int32_t  kind10;                /* +0x010 */
    uint8_t  unk014[0x60 - 0x14];
    float    pos60[4];              /* +0x060 */
    float    scale70[4];            /* +0x070 */
    uint8_t  unk080[0xA4 - 0x80];
    float    fA4;                   /* +0x0A4 */
    uint8_t  unk0A8[8];
    float    fB0, fB4;              /* +0x0B0 */
    uint8_t  unk0B8[0xD0 - 0xB8];
    int32_t  iD0;                   /* +0x0D0 */
    uint8_t  unk0D4[8];
    float    fDC;                   /* +0x0DC */
    uint8_t  unk0E0[8];
    float    fE8;                   /* +0x0E8 */
    int32_t  iEC;                   /* +0x0EC */
    uint8_t  unk0F0[0xFC - 0xF0];
    float    fFC;                   /* +0x0FC */
    uint8_t  unk100[0x10C - 0x100];
    float    f10C;                  /* +0x10C */
    uint8_t  unk110[8];
    int32_t  i118;                  /* +0x118 */
    uint8_t  unk11C[8];
    int32_t  i124;                  /* +0x124 */
} B16Fm7;
typedef struct B16Fa7 {
    uint8_t  unk00[0x28];
    float    f28;                   /* +0x28 */
    uint8_t  unk2C[0x74 - 0x2C];
    B16Fw7  *work;                  /* +0x74 */
    uint8_t  unk78[0xB4 - 0x78];
    void    *fnB4;                  /* +0xB4 */
    uint8_t  unkB8[8];
    void    *fnC0;                  /* +0xC0 */
    void    *fnC4;                  /* +0xC4 */
    const void *tabC8;              /* +0xC8 */
    const void *fnsCC;              /* +0xCC */
} B16Fa7;

extern B16Fw7   b16_pool18[5];      /* 0x003F8C20 */
extern uint8_t *b16_player;         /* 0x00420E98 */
extern const uint8_t b16_flyFns31F25C[];
extern const uint8_t b16_flyTab31F270[];

B16Fw7 *b16_Pool18Alloc(void);
int   b16_SetState(B16Fm7 *m, B16Fa7 *a, int state);
int   sub_0001BC40(B16Fm7 *m);
float sub_001B2770(const float *a, const float *b);
int   sub_001C7EE1(void);
int   b16_FlyB8E0(void);
int   b16_CheckTo3(void);
int   b16_Fly16B950(void);

/* 0x0016C0D0: set up a second-flyer actor in mode 0..3: take a work
   record, install the flyer handlers and model defaults, find the
   first flyer (A) and the first second flyer (B) in the pool. Mode 1
   follows whichever is nearer (none: state 4), with a 1.0-1.4 s timer;
   other modes follow the player (mode 0/2: flags by which flyers
   exist, both: state 3; modes 2..3 also set 0x60). Returns 1, or 0 on a
   bad mode or a full pool. */
int b16_FlySpawn16C0D0(B16Fm7 *m, B16Fa7 *a, int mode)
{
    int st = 0;
    float dA = 99999.0f, dB = 99999.0f;
    B16Fw7 *w;
    uint8_t *fa, *fb;
    volatile int vm;            /* keeps the signed 2..3 range test */
    int i;

    if (mode < 0)
        return 0;
    w = b16_Pool18Alloc();
    a->work = w;
    if (!w)
        return 0;
    w->f04 = 1.0f;
    w->owner14 = m;
    a->fnB4 = (void *)b16_FlyB8E0;
    a->fnC0 = (void *)b16_CheckTo3;
    a->fnC4 = (void *)b16_Fly16B950;
    a->fnsCC = b16_flyFns31F25C;
    a->tabC8 = b16_flyTab31F270;
    m->scale70[2] = 2.0f;
    m->scale70[1] = 2.0f;
    m->scale70[0] = 2.0f;
    m->scale70[3] = 1.0f;
    m->iD0 = sub_0001BC40(m);
    m->fB0 = 6.0f;
    m->fB4 = -6.0f;
    m->fA4 = 0.0f;
    m->fE8 = 4.2f;
    m->fDC = -5.0f;
    m->fFC = -10.0f;
    m->f10C = 1.0f;
    m->i124 = 1;
    m->iEC = 0;
    m->i118 = 0;
    a->f28 = -8.0f;
    m->flags0C = (m->flags0C & ~0x20u) | 0x1C0;
    m->kind10 = 0x41;

    fa = 0;
    for (i = 0; i < 5; i++)
        if ((b16_pool18[i].flags & 2) && !(b16_pool18[i].flags & 4)) {
            fa = b16_pool18[i].owner14;
            break;
        }
    fb = 0;
    for (i = 0; i < 5; i++)
        if ((b16_pool18[i].flags & 2) && (b16_pool18[i].flags & 4)) {
            fb = b16_pool18[i].owner14;
            break;
        }

    if (mode == 1) {
        if (!fa) {
            if (!fb) {
                w->flags |= 0x10;
                st = 4;
                goto roll;
            }
        } else
            dA = sub_001B2770(m->pos60, (float *)(fa + 0x60));
        if (fb)
            dB = sub_001B2770(m->pos60, (float *)(fb + 0x60));
        w->flags |= dB > dA ? 0 : 4;
        w->target10 = dB > dA ? (float *)(fa + 0x60) : (float *)(fb + 0x60);
    roll:
        w->f04 = (float)(sub_001C7EE1() % 5 + 10) * 0.1f;
    } else {
        vm = mode;
        if (vm != 0 && vm != 2) {
            w->flags |= 0x100;
            w->target10 = (float *)(b16_player + 0x60);
        } else {
            if (!fa)
                w->flags |= 2;
            else if (!fb)
                w->flags |= 6;
            else
                st = 3;
            w->target10 = (float *)(b16_player + 0x60);
        }
        if (vm >= 2 && vm <= 3)
            w->flags |= 0x60;
    }
    b16_SetState(m, a, st);
    return 1;
}
