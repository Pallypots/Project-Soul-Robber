/* Area m1, file 582: ambush routine driven by a script cue (0x00140900). Names inferred. */
#include <stdint.h>

typedef struct M1Ext582 {
    uint8_t  unk00[4];
    uint32_t flags04;            /* +0x04 */
    uint8_t  unk08[0x10];
    float    glow18;             /* +0x18 */
    float    fade1C;             /* +0x1C */
    uint8_t  unk20[0x14];
    int32_t  done34;             /* +0x34 */
} M1Ext582;
typedef struct M1Cue582 { uint8_t unk00[4]; int32_t id04; uint8_t unk08[4]; uint8_t flags0C; } M1Cue582;
typedef struct M1Rot582 { uint8_t unk00[0x10]; float x10, y10, z10, w10; } M1Rot582;
typedef struct M1St582 {
    uint8_t   unk000[0x20];
    uint8_t   flags20;           /* +0x20 */
    uint8_t   unk021[0x4C - 0x21];
    uint32_t  flags4C;           /* +0x4C */
    uint8_t   unk050[8];
    int32_t   step58;            /* +0x58 */
    uint8_t   unk05C[0xF8 - 0x5C];
    int32_t   modeF8;            /* +0xF8 */
    float     angFC;             /* +0xFC */
    float     dist100;           /* +0x100 */
    M1Cue582 *cue104;            /* +0x104 */
    uint8_t   unk108[0x278 - 0x108];
    M1Ext582 *ext278;            /* +0x278 */
} M1St582;
typedef struct M1Obj582 { uint8_t unk00[0x30]; void *mdl30; uint8_t unk34[0x2C]; float pos60[4]; } M1Obj582;

extern M1Obj582 *g_playerObj;
extern float m1_frameUnits42C858;
extern float m1_g3F7504;
int   sub_0013D8B0(M1St582 *s, M1Obj582 *o);                     /* regargs: s=EAX o=ECX */
int32_t sub_000833E0(void *m);
void  m1_AiGoto113040(M1Obj582 *o, M1St582 *s, int mode);
void  sub_00113090(M1Obj582 *o, M1St582 *s, int anim);
M1Rot582 *m1_Quest113430(M1St582 *s, int n);
void  sub_00113480(M1St582 *s, int n);
void  sub_00113C60(float *v, float rate, float target);
float m1_FaceAngle113200(M1Obj582 *o, const float *p);
float sub_001A3F30(float x);                                     /* fabs */
float sub_001B2770(const float *a, const float *b);              /* flat distance */
int   sub_001401C0(void);

/* 0x00140900: runs only while mode +0xF8 is 1 and cue +0x104 is an active id
   0xD; otherwise (or on the last step) leaves for mode 0xC/0x14. Steps: wait
   for the cue to fire; wait for the model, then mark done or go to mode 0xA;
   start the sway (or anim 0x27 when flagged); sway again with anim 0x29; glow
   up and, once close and facing, play 0x27/1; finally fade and, once the
   player is within 30 units, faced and nothing else is busy, attack (0x14). */
void m1_Ambush140900(M1Obj582 *o, M1St582 *s)
{
    M1Ext582 *e = s->ext278;
    M1Rot582 *r;
    float k;
    int mode;

    if (s->modeF8 != 1 || !(s->cue104->flags0C & 1) || s->cue104->id04 != 0xD) {
        mode = 0xC;
        goto leave;
    }
    switch (s->step58) {
    case 0:
        if (!sub_0013D8B0(s, o))
            return;
        s->step58++;
        return;
    case 1:
        if (!sub_000833E0(o->mdl30))
            return;
        if (e->done34)
            goto next;
        s->ext278->flags04 |= 8;
        m1_AiGoto113040(o, s, 0xA);
        return;
    case 2:
        if (!(s->flags20 & 1)) {
            r = m1_Quest113430(s, 3);
            k = m1_frameUnits42C858 * 0.02617994f;
            r->x10 = k;
            r->y10 = 0.0f - k;
            r->z10 = 0.17453294f;
            r->w10 = 0.0f - r->w10;
            s->step58 = 4;
            sub_00113090(o, s, 3);
            return;
        }
        s->step58 = 3;
        sub_00113090(o, s, 0x27);
        return;
    case 3:
        if (!sub_000833E0(o->mdl30))
            return;
        sub_00113090(o, s, 0x29);
        r = m1_Quest113430(s, 3);
        k = m1_frameUnits42C858 * 0.034906585f;
        r->x10 = k;
        r->z10 = 0.17453294f;
        r->y10 = 0.0f - k;
        r->w10 = -0.17453294f;
        s->step58++;
        return;
    case 4:
        if (!(s->flags20 & 1))
            sub_00113C60(&e->glow18, m1_frameUnits42C858 * 0.25f, 255.0f);
        if (!(12.0f >= s->dist100))
            return;
        if (sub_001A3F30(s->angFC) > 0.62831855f)
            return;
        sub_00113090(o, s, (s->flags20 & 1) ? 0x27 : 1);
        sub_00113480(s, 3);
next:
        s->step58++;
        return;
    case 5:
        if (!(s->flags20 & 1))
            return;
        sub_00113C60(&e->fade1C, m1_frameUnits42C858 * 0.0020000001f, 1.0f);
        if (sub_001B2770(o->pos60, g_playerObj->pos60) > 30.0f)
            return;
        if (sub_001A3F30(m1_FaceAngle113200(o, g_playerObj->pos60)) > 0.52359879f)
            return;
        if (0.0f < m1_g3F7504)
            return;
        if (sub_001401C0() >= 6)
            return;
        mode = 0x14;
        goto leave;
    }
    return;
leave:
    s->flags4C |= 0x10;
    e->flags04 &= ~0x400000;
    m1_AiGoto113040(o, s, mode);
}
