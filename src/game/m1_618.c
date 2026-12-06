/* Area m1, file 618: start a turret stage (0x0017FFB0). Names inferred. */
#include <stdint.h>

typedef struct M1Mode618 {
    uint8_t unk000[0x324];
    int32_t mode324;           /* 6: no turret stages */
} M1Mode618;

typedef struct M1Obj618 {
    uint8_t unk00[0x20];
    void   *node20;            /* +0x20 */
    uint8_t unk24[0x50 - 0x24];
    float   rot50[4];          /* +0x50 */
    float   rot60[4];          /* +0x60 */
} M1Obj618;

extern int32_t    b7c_stage3FE060;               /* 0x003FE060 stage active */
extern int32_t    m1_stage3FE064;                /* 0x003FE064 */
extern uint32_t   b7c_slots3FE068[6];            /* 0x003FE068 bit 1: done */
extern int32_t    r3d_i3FE0B8;                   /* 0x003FE0B8 */
extern M1Obj618  *r3d_objs3FE050[3];             /* 0x003FE050 */
extern const float   m1_stageYaw27A798[6];       /* 0x0027A798 */
extern const int32_t m1_turretPart27A78C[3];     /* 0x0027A78C */
M1Mode618 *sub_000E0770(void);
M1Obj618  *sub_000A42A0(int id);                 /* slot object */
void       sub_000F3FD0(M1Obj618 *o);            /* rebuild matrix */
M1Obj618  *sub_000ED630(int kind, int a, int b, int c, int i);   /* spawn */
void       sub_001B2080(void *node);             /* detach */
void       sub_001B2020(void *parent, void *node);   /* attach */
void      *sub_0001D0F0(M1Obj618 *o, int part);  /* joint */
void       sub_0017F7E0(void);

/* 0x0017FFB0: start turret stage k (0..5) unless one is running or done:
   face the stage object 0x15 by the stage's yaw, then spawn the three
   turrets and attach each to its part of that object (on a failed spawn
   hand over to 0x0017F7E0). A volatile k keeps the 0..5 range test. */
void m1_TurretStage17FFB0(int k)
{
    volatile int kv;
    M1Obj618 *o, *s;
    int i;
    if (sub_000E0770()->mode324 == 6 || b7c_stage3FE060 != 0)
        return;
    kv = k;
    if (kv < 0 || kv >= 6)
        return;
    if (b7c_slots3FE068[k] & 2)
        return;
    if (sub_000A42A0(0) == 0)
        return;
    o = sub_000A42A0(0x15);
    if (o == 0)
        return;
    o->rot50[0] = 0.0f;
    o->rot50[1] = 0.0f;
    o->rot50[2] = 0.0f;
    o->rot50[3] = 1.0f;
    o->rot60[0] = 0.0f;
    o->rot60[1] = 0.0f;
    o->rot60[2] = 0.0f;
    o->rot60[3] = 1.0f;
    o->rot50[1] = m1_stageYaw27A798[k];
    sub_000F3FD0(o);
    o = sub_000A42A0(0x15);
    if (o == 0)
        return;
    for (i = 0; i < 3; i++) {
        s = sub_000ED630(4, 0x10, 0, 0, i);
        r3d_objs3FE050[i] = s;
        if (s == 0) {
            sub_0017F7E0();
            return;
        }
        sub_001B2080(s->node20);
        sub_001B2020(sub_0001D0F0(o, m1_turretPart27A78C[i]), r3d_objs3FE050[i]->node20);
    }
    m1_stage3FE064 = k;
    b7c_stage3FE060 = 1;
    r3d_i3FE0B8 = 0;
}
