/* Area m3, file 51: stage creature state machine (0x000C8990). Names inferred. */
#include <stdint.h>

typedef struct M3Anim51 { uint8_t unk00[8]; int32_t i8; uint8_t unk0C[8]; void *p14; } M3Anim51;
typedef struct M3Act51 {
    uint8_t   unk000[0x20];
    int32_t   i20;              /* +0x20 */
    uint8_t   unk024[0x0C];
    M3Anim51 *anim30;           /* +0x30 */
    uint8_t   unk034[0x60 - 0x34];
    float     pos60[4];         /* +0x60 */
    uint8_t   unk070[0x130 - 0x70];
    int32_t   i130;             /* +0x130 */
} M3Act51;
typedef struct M3Ctx51 { uint8_t unk000[0xC4]; uint8_t *cC4; } M3Ctx51;
typedef struct M3Player51 { uint8_t unk00[0x20]; M3Ctx51 *ctx20; uint8_t unk24[0x40]; float pos64[3]; } M3Player51;
typedef struct M3Crit51 {
    uint32_t flags;             /* +0x00 */
    int32_t  kind;              /* +0x04 */
    int32_t  lvl;               /* +0x08 */
    float    t;                 /* +0x0C */
    float    f10;               /* +0x10 */
    uint8_t  unk14[4];
    float    spd;               /* +0x18 */
    uint8_t  unk1C[8];
    int32_t  state;             /* +0x24 */
    uint8_t  unk28[8];
    float    rot30;             /* +0x30 turn rate */
    float    pos34[4];          /* +0x34 */
    float    rot44[4];          /* +0x44 [1] = yaw */
    float    vel54[3];          /* +0x54 */
    uint8_t  unk60[4];
    M3Act51 *act;               /* +0x64 */
} M3Crit51;

extern M3Player51 *g_playerObj;          /* 0x00420E98 */
extern float    m3_gauge41FFC8;          /* 0x0041FFC8 start yaw */
extern int32_t  m3_room41FFE8;           /* 0x0041FFE8 */
extern int32_t  m3_g420048;              /* 0x00420048 */
extern uint8_t  g_stats[];               /* 0x0041FEC0 */
extern float    a50_frameUnits;          /* 0x0042C858 */

void  sub_000832D0(M3Anim51 *a, int b);
int   sub_000C70C0(M3Crit51 *o);
void  sub_000F5D40(float *d, const void *s);
void  sub_00082A30(float *vel, float *rot, float *dir);
int   sub_001C7EE1(void);
void  sub_000C6E10(M3Crit51 *o);
void  sub_000C6EA0(M3Crit51 *o);
float sub_001A3F30(float x);
void  sub_000494D0(int id, float *pos, int b);
M3Act51 *sub_0001D290(M3Act51 *a, int i);
void  sub_0001D470(M3Act51 *a, int i);
void  sub_000C5A10(M3Crit51 *o);
void  sub_00036770(M3Act51 *a, int b, int c);
void  sub_000AA2E0(int id);
int   sub_001AEE50(void *p, int b);
int   sub_000CF070(void *p);
void  sub_000C6AA0(M3Crit51 *o);

#define SPEED(o) ((float)(o)->lvl * 0.35f + 1.0f)

/* 0xC8990: creature update by state: wait/settle (0, 1), swim with turning
   until close to the player or 600 frames (2), surface and swap model (3, 4),
   timed pause then pick 6 or 7 (5), slow down while turning (6, 7, 35, 36),
   and the respawn states 32..34. */
void m3_CritterStepC8990(M3Crit51 *o)
{
    M3Ctx51 *c = g_playerObj->ctx20;
    M3Act51 *p;
    float s, m, d, dir[4];

    switch (o->state) {
    case 0:
        o->act->anim30->i8 = -1;
        sub_000832D0(o->act->anim30, 0);
        o->t = 0.0f;
        if (o->kind == 3) {
            o->state = 0x20;
            return;
        }
        o->state++;
    case 1:
        o->rot44[1] = m3_gauge41FFC8;
        if (sub_000C70C0(o)) {
            o->flags |= 0x8000000;
            o->vel54[2] = 0.0f;
            o->vel54[1] = 0.0f;
            o->vel54[0] = 0.0f;
            o->t = 0.0f;
            goto speed_next;
        }
        if (m3_room41FFE8 == 0x317 || m3_room41FFE8 == 0x318 || m3_room41FFE8 == 0x310 ||
            m3_room41FFE8 == 0x31A || m3_room41FFE8 == 0x316) {
            sub_000F5D40(o->pos34, c->cC4 + 0x2470);
            o->t += a50_frameUnits;
            if (o->t < 11.0f)
                return;
            o->flags |= 0x8000000;
            dir[0] = 0.0f;
            dir[3] = 1.0f;
            dir[2] = (float)m3_g420048 * -0.04f;
            dir[1] = -0.8f;
            sub_00082A30(o->vel54, o->rot44, dir);
            o->rot30 = (float)(sub_001C7EE1() & 0x7F) * 0.00314159296f + 0.0314159282f;
            if (!(sub_001C7EE1() & 1))
                o->rot30 *= -1.0f;
            o->t = 0.0f;
            o->state++;
            return;
        }
        o->flags |= 0x8000000;
        o->vel54[2] = 0.0f;
        o->vel54[1] = 0.0f;
        o->vel54[0] = 0.0f;
        o->t = 0.0f;
        o->spd = SPEED(o);
        o->rot30 = 0.0f;
        o->state++;
        return;
    case 2:
        s = SPEED(o);
        if (s > o->spd)
            s = s * 0.05f * a50_frameUnits + o->spd;
        o->spd = s;
        o->f10 = 0.06f;
        sub_000C6E10(o);
        sub_000C6EA0(o);
        if (!(o->flags & 0x40000000) && !(o->t >= 600.0f) &&
            !(sub_001A3F30(o->pos34[1] - g_playerObj->pos64[0]) > 300.0f)) {
            o->rot44[1] = o->rot30 * a50_frameUnits + o->rot44[1];
            if (o->rot44[1] > 3.14159274f)
                o->rot44[1] -= 6.28318548f;
            if (-3.14159274f > o->rot44[1])
                o->rot44[1] += 6.28318548f;
            o->t += a50_frameUnits;
            return;
        }
        o->flags |= 0x10000000;
        o->t = 600.0f;
        sub_000494D0(0x36, o->act->pos60, 1);
        o->state++;
        return;
    case 3:
        o->f10 = 0.06f;
        sub_000C6E10(o);
        sub_000C6EA0(o);
        o->t -= a50_frameUnits;
        if (!(0.0f > o->t) && !(o->flags & 0x20000000))
            return;
        o->flags = (o->flags & ~0x10000000) | 0x20000000;
        o->act->anim30->i8 = -1;
        sub_000832D0(o->act->anim30, 1);
        if (o->kind != 3) {
            p = sub_0001D290(o->act, 0);
            sub_0001D470(o->act, 0);
            p->anim30->i8 = -1;
            sub_000832D0(p->anim30, 0);
        }
        sub_000C5A10(o);
        sub_000494D0(o->kind + 0x38, o->act->pos60, 0);
        p = o->act;
        if (p && p->i20)
            sub_00036770(p, p->i130, 0);
        sub_000AA2E0(0x17);
        o->state++;
        return;
    case 4:
        o->f10 = 0.06f;
        sub_000C6E10(o);
        sub_000C6EA0(o);
        if (o->kind != 3)
            p = sub_0001D290(o->act, 0);
        else
            p = o->act;
        if (!(sub_001AEE50(o->act->anim30->p14, 0) & 2))
            return;
        if (!(sub_001AEE50(p->anim30->p14, 0) & 2))
            return;
        o->t = o->kind == 2 ? 60.0f : 0.0f;
        o->state++;
        return;
    case 5:
        o->f10 = 0.06f;
        sub_000C6E10(o);
        sub_000C6EA0(o);
        o->t -= a50_frameUnits;
        if (!(0.0f > o->t))
            return;
        if (sub_001C7EE1() & 1)
            o->state += 2;
        else
            o->state++;
        p = o->act;
        if (p && p->i20)
            sub_00036770(p, p->i130, 1);
        return;
    case 6:
    case 7:
        o->f10 = 0.06f;
        sub_000C6E10(o);
        sub_000C6EA0(o);
        if (!(o->spd > 0.0f))
            goto stop;
        m = SPEED(o) * 0.05f;
    turn:
        o->spd -= m * a50_frameUnits;
        d = a50_frameUnits * 1.25663710f;
        if (o->state & 1)
            o->rot44[1] -= d;
        else
            o->rot44[1] += d;
        if (o->rot44[1] > 3.14159274f)
            o->rot44[1] -= 6.28318548f;
        if (-3.14159274f > o->rot44[1])
            o->rot44[1] += 6.28318548f;
        return;
    case 0x20:
        o->rot44[1] = m3_gauge41FFC8;
        sub_000F5D40(o->pos34, c->cC4 + 0x2470);
        if (sub_000CF070(g_stats)) {
            o->act->anim30->i8 = -1;
            sub_000832D0(o->act->anim30, 1);
        speed_next:
            o->spd = SPEED(o);
        next:
            o->state++;
            return;
        }
        s = SPEED(o);
        if (s > o->spd)
            o->spd = s * 0.05f * a50_frameUnits + o->spd;
        else
            o->spd = s;
        if (m3_room41FFE8 == 0x317 || m3_room41FFE8 == 0x318 || m3_room41FFE8 == 0x31A)
            return;
        o->flags |= 0x8000000;
        o->vel54[2] = 0.0f;
        o->vel54[1] = 0.0f;
        o->vel54[0] = 0.0f;
        o->t = 0.0f;
        o->spd = s;
        o->state = 2;
        return;
    case 0x21:
        o->rot44[1] = m3_gauge41FFC8;
        sub_000F5D40(o->pos34, c->cC4 + 0x2470);
        sub_000494D0(o->kind + 0x38, o->act->pos60, 0);
        o->flags |= 0x20000000;
        o->t = 0.0f;
        o->state++;
        sub_000AA2E0(0x17);
        return;
    case 0x22:
        o->rot44[1] = m3_gauge41FFC8;
        sub_000F5D40(o->pos34, c->cC4 + 0x2470);
        o->t += a50_frameUnits;
        if (!(sub_001C7EE1() & 1))
            goto next;
        o->state += 2;
        return;
    case 0x23:
    case 0x24:
        if (!(o->spd > 0.0f))
            goto stop;
        m = SPEED(o) * 0.0333333351f;
        goto turn;
    }
    return;
stop:
    o->spd = 0.0f;
    sub_000C6AA0(o);
}
