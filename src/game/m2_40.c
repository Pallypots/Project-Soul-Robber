/* Area m2, file 40: actor message handler (0x0009F0F0). Names inferred. */
#include <stdint.h>

typedef struct M2Body40 { uint8_t unk00[0x0C]; uint32_t flags0C; uint8_t unk10[0x50]; float pos60[4]; } M2Body40;
typedef struct M2Chan40 { uint8_t unk00[0x70]; float pos70[4]; } M2Chan40;
typedef struct M2Msg40 { int32_t id; uint8_t unk04[0x1C]; float v20[4]; } M2Msg40;
typedef struct M2Player40 { uint8_t unk00[0x60]; float pos60[4]; } M2Player40;
typedef struct M2Actor40 {
    uint32_t  flags;            /* +0x000 */
    int32_t   kind;             /* +0x004 */
    uint8_t   unk008[0x4C - 0x08];
    float     f4C;              /* +0x04C */
    uint8_t   unk050[0x90 - 0x50];
    float     vel90[4];         /* +0x090 */
    float     vA0[3];           /* +0x0A0 */
    uint8_t   unk0AC[4];
    float     velB0[4];         /* +0x0B0 */
    uint8_t   unk0C0[0x110 - 0xC0];
    int32_t   i110;             /* +0x110 */
    uint8_t   unk114[0x120 - 0x114];
    M2Body40 *body;             /* +0x120 */
} M2Actor40;

extern M2Player40 *g_playerObj;         /* 0x00420E98 */
extern float    m2_fps42C964;           /* 0x0042C964 frames per second */
extern int32_t  m2_g41316C;             /* 0x0041316C */
extern int32_t  m2_g413170;             /* 0x00413170 */
extern uint8_t  m2_paths424040[];       /* 0x00424040 */
extern float    a50_frameUnits;         /* 0x0042C858 */

void  sub_000A41D0(M2Actor40 *o, int anim);
void  sub_000F5D40(float *d, const float *s);
int   sub_000D9A70(int id);
M2Chan40 *sub_000A4290(int ch);
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
float sub_00082D70(const float *v);                             /* length */
float sub_00113290(M2Player40 *o, const float *p);              /* yaw toward p */
void  sub_000A32A0(void *paths, float *from, float *to, float *at);
void  sub_000A3280(void *paths, float t);

/* 0x9F0F0: handle message m for actor o: 12 stop (kind 0x22 only), 26-28 hit,
   40 release, 42 knock back by m's vector (kind 0x22 may also start the
   cutscene path when the player stands near it, facing it). Returns 0 for
   unknown messages (flag 0x80 set), else 1. */
int m2_ActorMsg9F0F0(M2Actor40 *o, M2Msg40 *m)
{
    uint32_t f = o->flags & ~0x80;
    float d[4], e[4], x, a;
    M2Chan40 *ch;
    int k;

    o->flags = f;
    switch (m->id) {
    case 26:
    case 27:
    case 28:
        o->body->flags0C |= 0x20;
        o->flags = (o->flags & ~0x1000) | 0x490;
        o->f4C = 0.0f;
        sub_000A41D0(o, 0x15);
        return 1;
    case 40:
        o->body->flags0C &= ~0x20;
        o->flags = (o->flags & ~0x10) | 0x1400;
        switch (o->kind) {
        case 0x50:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0xFB:
            sub_000A41D0(o, 0x14);
            return 1;
        }
        return 1;
    case 42:
        o->body->flags0C |= 0x40;
        o->flags = (o->flags & ~0x1000) | 0x410;
        sub_000F5D40(o->vel90, m->v20);
        o->vel90[3] = 0.0f;
        switch (o->kind) {
        case 0x50:
        case 0xFB:
            o->vel90[0] = 60.0f / m2_fps42C964 * o->vel90[0] * 0.5f;
            x = 60.0f / m2_fps42C964 * o->vel90[2] * 0.5f;
            k = 7;
            goto anim;
        case 0x5D:
        case 0x5E:
        case 0x5F:
            o->vel90[0] = 60.0f / m2_fps42C964 * o->vel90[0];
            o->vel90[2] = 60.0f / m2_fps42C964 * o->vel90[2];
            sub_000F5D40(o->velB0, o->vel90);
            o->vel90[0] = 0.0f;
            o->vel90[2] = 0.0f;
            o->flags |= 0x20;
            sub_000A41D0(o, 0x10);
            return 1;
        case 0x22:
            o->vel90[0] = 60.0f / m2_fps42C964 * o->vel90[0];
            o->vel90[2] = 60.0f / m2_fps42C964 * o->vel90[2];
            sub_000A41D0(o, 0x16);
            if (m2_g41316C != 3 || sub_000D9A70(0xCA))
                return 1;
            if (m2_g413170 != 2 && m2_g413170 != 3)
                return 1;
            d[0] = 311.415985f;
            d[1] = 76.3690033f;
            d[2] = 306.138000f;
            d[3] = 1.0f;
            ch = sub_000A4290(10);
            sub_001AD9F0(d, g_playerObj->pos60, d);
            if (!(30.0f > sub_00082D70(d)))
                return 1;
            a = sub_00113290(g_playerObj, ch->pos70);
            if (!(a > -0.523598790f) || !(0.523598790f > a))
                return 1;
            e[0] = 272.705994f;
            e[1] = 26.4710007f;
            e[2] = 371.963989f;
            e[3] = 1.0f;
            o->i110 = 0;
            sub_000A32A0(m2_paths424040, o->body->pos60, e, ch->pos70);
            sub_000A3280(m2_paths424040, a50_frameUnits);
            sub_000A41D0(o, 0x19);
            o->vel90[0] = 0.0f;
            o->vel90[2] = 0.0f;
            o->vel90[1] = 0.0f;
            o->vA0[2] = 0.0f;
            o->vA0[1] = 0.0f;
            o->vA0[0] = 0.0f;
            return 1;
        }
        return 1;
    case 12:
        if (o->kind != 0x22) {
            o->flags = f | 0x80;
            return 1;
        }
        o->vel90[0] = 0.0f;
        o->vel90[1] = 0.0f;
        o->vel90[3] = 0.0f;
        o->flags = f & ~0x10;
        x = 0.0f;
        k = 1;
    anim:
        o->vel90[2] = x;
        sub_000A41D0(o, k);
        return 1;
    }
    o->flags = f | 0x80;
    return 0;
}
