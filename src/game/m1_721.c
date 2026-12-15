/* Area m1, file 721: burrowing enemy state machine (0x001331A0). Names inferred. */
#include <stdint.h>

typedef struct M1BurFx721 { uint8_t unk00[0x60]; int32_t x60; int32_t y64; int32_t z68; } M1BurFx721;
typedef struct M1BurExt721 {
    uint8_t     unk000[4];
    M1BurFx721 *fx04;           /* +0x004 dust effect */
    uint8_t     unk008[4];
    uint32_t    flags0C;        /* +0x00C */
    uint8_t     unk010[0x164 - 0x10];
    float       v164[3];        /* +0x164 velocity */
    float       w170;           /* +0x170 */
} M1BurExt721;
typedef struct M1BurAct721 {
    uint8_t     unk000[0x4C];
    uint32_t    flags04C;       /* +0x04C */
    uint8_t     unk050[0x58 - 0x50];
    int32_t     step058;        /* +0x058 */
    uint8_t     unk05C[0x74 - 0x5C];
    float       t074;           /* +0x074 */
    uint8_t     unk078[0x278 - 0x78];
    M1BurExt721 *ext278;        /* +0x278 */
} M1BurAct721;
typedef struct M1BurObj721 {
    uint8_t  unk000[0x10];
    uint32_t flags010;          /* +0x010 */
    uint8_t  unk014[0x30 - 0x14];
    void    *anim030;           /* +0x030 */
    uint8_t  unk034[0x60 - 0x34];
    int32_t  x060;              /* +0x060 */
    float    y064;              /* +0x064 */
    int32_t  z068;              /* +0x068 */
    uint8_t  unk06C[0x128 - 0x6C];
    uint8_t  hit128;            /* +0x128 */
} M1BurObj721;

extern uint8_t *g_playerObj;
extern float b16_frameDelta;                /* 0x0042C85C */

int   sub_000833E0(void *anim);
void  sub_0001D7A0(M1BurObj721 *o);
void  sub_0001D4E0(M1BurObj721 *o);
void  sub_0001D610(M1BurObj721 *o);
void  sub_0001D700(M1BurObj721 *o);
void  sub_0001D720(M1BurObj721 *o);
void  sub_0001D720b(M1BurObj721 *o);       /* same 0x0001D720; own name stops cl merging the two hand-over paths */
int   m1_AiSetState1456E0(M1BurObj721 *o, M1BurAct721 *a, int st, int b);
int   sub_000494D0(int id, void *pos, int a);
void  sub_00113480(M1BurAct721 *a, int k);
M1BurFx721 *m1_SpawnKindED630(int a, int kind, void *pos, void *rot, int b);
void  sub_00194CA0(M1BurFx721 *fx, M1BurObj721 *o);
void  sub_00194CD0(M1BurFx721 *fx, int a);
void  sub_00194D00(M1BurFx721 *fx, int a);
void  sub_00194D30(M1BurFx721 *fx, int a);
void  sub_00194D30b(M1BurFx721 *fx, int a);   /* same 0x00194D30 */
float sub_00194D60(M1BurFx721 *fx);
void  sub_000F5D40(void *pos, const void *target);
void  sub_00147710(M1BurAct721 *a, int k, float f, int b, int c, int d);   /* k=EAX a=ECX */
void  sub_00131310(int k, M1BurObj721 *o);

/* 0x001331A0: 0 wait for the animation; 1 dive (state 0x26, sink speed
   200, sound 0x147, dust effect); 2 wait until the player is 80 above;
   3 come up under the player (state 0x27, 120 below, 3 s); 4 wait;
   10 burst out (sound 0x16F, 0.4 s); 11 wait; 20 surface at the dust
   (sound 0x148, 0.6 s); 21 follow the dust until hit or landed, then
   hand over to 0x16 or 0x17. */
void m1_Burrow1331A0(M1BurObj721 *o, M1BurAct721 *a)
{
    M1BurExt721 *e = a->ext278;
    M1BurFx721 *fx;
    M1BurExt721 *x;
    int k;

    switch (a->step058) {
    case 0:
        if (!sub_000833E0(o->anim030))
            return;
        sub_0001D7A0(o);
        a->step058++;
        return;
    case 1:
        if (m1_AiSetState1456E0(o, a, 0x26, 0) == 1)
            sub_0001D4E0(o);
        x = a->ext278;
        x->v164[1] = b16_frameDelta * -200.0f;
        x->v164[2] = 0.0f;
        x->v164[0] = 0.0f;
        x->w170 = 1.0f;
        o->flags010 |= 1;
        e->flags0C |= 0x20004;
        sub_000494D0(0x147, &o->x060, 0);
        sub_00113480(a, 1);
        fx = m1_SpawnKindED630(5, 0x20, &o->x060, 0, 2);
        e->fx04 = fx;
        if (!fx)
            for (;;) ;
        sub_00194CA0(fx, o);
        sub_00194D30(e->fx04, 7);
        sub_0001D7A0(o);
        e->flags0C |= 0x40000;
        a->step058++;
        return;
    case 2:
        if (*(float *)(g_playerObj + 0x64) - o->y064 >= 80.0f)
            a->step058 = 3;
        return;
    case 3:
        if (m1_AiSetState1456E0(o, a, 0x27, 0) == 1)
            sub_0001D4E0(o);
        x = a->ext278;
        x->v164[2] = 0.0f;
        x->v164[1] = 0.0f;
        x->v164[0] = 0.0f;
        x->w170 = 1.0f;
        sub_000F5D40(&o->x060, g_playerObj + 0x60);
        o->y064 -= 120.0f;
        a->t074 = 3.0f;
        sub_0001D700(o);
        if (e->fx04)
            sub_00194D30(e->fx04, 8);
        a->step058++;
        return;
    case 4:
        if (e->fx04 && 0.0f >= sub_00194D60(e->fx04))
            sub_00194D30(e->fx04, 0);
        if (0.0f >= a->t074)
            a->step058 = 10;
        return;
    case 10:
        sub_000494D0(0x16F, &o->x060, 0);
        a->t074 = 0.4f;
        if (e->fx04) {
            sub_00194D30(e->fx04, 9);
            sub_00194D00(e->fx04, 1);
            e->flags0C |= 0x4000;
            sub_00194CD0(e->fx04, 0);
        }
        a->step058++;
        return;
    case 11:
        if (0.0f >= a->t074)
            a->step058 = 0x14;
        return;
    case 20:
        sub_0001D610(o);
        sub_0001D7A0(o);
        if (e->fx04) {
            o->x060 = e->fx04->x60;
            o->z068 = e->fx04->z68;
        }
        if (m1_AiSetState1456E0(o, a, 0x27, 0) == 1)
            sub_0001D4E0(o);
        x = a->ext278;
        x->v164[2] = 0.0f;
        x->v164[1] = 0.0f;
        x->v164[0] = 0.0f;
        x->w170 = 1.0f;
        e->flags0C &= ~4u;
        sub_000494D0(0x148, &o->x060, 0);
        sub_00147710(a, 2, 1.0f, 0, 0, 0);
        a->t074 = 0.6f;
        a->step058++;
        return;
    case 21:
        if ((e->flags0C & 0x4000) && e->fx04) {
            o->x060 = e->fx04->x60;
            o->z068 = e->fx04->z68;
            if (0.0f >= a->t074) {
                sub_00194D00(e->fx04, 0);
                e->flags0C &= ~0x4000u;
            }
        }
        if (e->fx04 && sub_00194D60(e->fx04) >= 1.7f)
            sub_00194CD0(e->fx04, 1);
        if (a->flags04C & 0x100) {
            sub_0001D720(o);
            if (e->fx04)
                sub_00194D30(e->fx04, 10);
            sub_0001D720(o);
            k = 0x16;
            goto hand;
        }
        if (!(o->hit128 & 0x18))
            return;
        sub_0001D720b(o);
        if (e->fx04)
            sub_00194D30b(e->fx04, 10);
        sub_0001D720b(o);
        k = 0x17;
    hand:
        e->flags0C &= ~0x40000u;
        sub_00131310(k, o);
        return;
    }
}
