/* Area m1, file 657: per-frame body update for a held rig (0x00134FA0). Names inferred. */
#include <stdint.h>

typedef struct M1RgT657 {
    uint8_t  unk00[8];
    void    *body08;        /* +0x08 */
    uint32_t flags0C;       /* +0x0C */
    uint8_t  unk10[0x144 - 0x10];
    float    v144[4];       /* +0x144 */
    uint8_t  unk154[0x168 - 0x154];
    float    fall168;       /* +0x168 */
    uint8_t  unk16C[0x17C - 0x16C];
    float    t17C;          /* +0x17C */
    uint8_t  unk180[4];
    float    t184;          /* +0x184 */
    float    t188;          /* +0x188 */
    int32_t  max18C;        /* +0x18C */
    uint8_t  unk190[4];
    int32_t  n194;          /* +0x194 */
} M1RgT657;
typedef struct M1RgTgt657 { uint8_t unk00[0x60]; float pos60[4]; } M1RgTgt657;
typedef struct M1RgH657 {
    uint8_t     unk00[0xF8];
    int32_t     aimF8;      /* +0xF8 */
    uint8_t     unkFC[8];
    union { M1RgTgt657 *obj; float pos[4]; } t104;  /* +0x104 */
    uint8_t     unk114[0x278 - 0x114];
    M1RgT657   *t278;       /* +0x278 */
} M1RgH657;
typedef struct M1RgO657 {
    uint8_t unk00[0x20];
    int32_t id20;           /* +0x20 */
    uint8_t unk24[0x60 - 0x24];
    float   pos60[4];       /* +0x60 */
    uint8_t unk70[0x128 - 0x70];
    uint8_t b128;           /* +0x128 */
} M1RgO657;
extern float m1_frameRate42C85C;
void sub_00145F70(int a, int b);
void sub_00166200(void *body, const float *v, int k);
void sub_00166750(void *body);
void sub_00166260(void *body, float *v, int k);
void rbi_Shapes12DEC0(void);
int  r2_CountKinds0E(void);
void sub_00134DB0(M1RgO657 *o, M1RgH657 *h);
void r2_UpdateFreeSlotsB(M1RgH657 *h);     /* regargs: h=EAX */
int  sub_0019BE60(uint32_t m);
void sub_0019BE90(uint32_t m);
void sub_00088190(void);

/* 0x00134FA0: aim the rig body at h's target (object or point) and at o,
   read back its shape, let it fall (frame time squared times 294) unless o
   is grounded, run down three timers (the last clears flag 0x1000000),
   spawn more while under the cap, refresh free slots and, once 20 are out,
   raise mode flag 0x10000 and fire the flag 0x1000 event. */
void m1_RigStep134FA0(M1RgO657 *o, M1RgH657 *h)
{
    M1RgT657 *t = h->t278;
    float v;
    uint32_t f;

    sub_00145F70(o->id20, o->id20);
    t->flags0C &= ~0x400;
    if (h->aimF8 == 1)
        sub_00166200(t->body08, h->t104.obj->pos60, 0);
    else if (h->aimF8 == 2)
        sub_00166200(t->body08, h->t104.pos, 0);
    sub_00166200(t->body08, o->pos60, 2);
    sub_00166750(t->body08);
    sub_00166260(t->body08, t->v144, 1);
    rbi_Shapes12DEC0();
    f = t->flags0C;
    if (!(f & 4)) {
        if (f & 8)
            t->flags0C = f & ~8;
        else {
            v = m1_frameRate42C85C * m1_frameRate42C85C * 294.0f;
            if (!(o->b128 & 0x18))
                v += t->fall168;
            t->fall168 = v;
        }
    }
    t->t17C -= m1_frameRate42C85C;
    if (0.0f > t->t17C)
        t->t17C = 0.0f;
    t->t184 -= m1_frameRate42C85C;
    if (0.0f > t->t184)
        t->t184 = 0.0f;
    t->t188 -= m1_frameRate42C85C;
    if (0.0f > t->t188) {
        t->flags0C &= ~0x1000000;
        t->t188 = 0.0f;
    }
    if (!(t->flags0C & 0xA0) && r2_CountKinds0E() < t->max18C)
        sub_00134DB0(o, h);
    r2_UpdateFreeSlotsB(h);
    if ((t->flags0C & 1) && !sub_0019BE60(0x10000) && t->n194 >= 0x14) {
        sub_0019BE90(0x10000);
        t = h->t278;
        if (t->flags0C & 0x1000) {
            t->flags0C &= ~0x1000;
            sub_00088190();
        }
    }
}
