/* Area m1, file 667: head turn toward Jack or a partner (0x00113FB0). Names inferred. */
#include <stdint.h>

typedef struct M1HpObj667 { uint8_t unk00[0x60]; float pos60[4]; } M1HpObj667;
typedef struct M1HpS667 { uint8_t unk00[0x4C]; uint8_t b4C; } M1HpS667;
typedef struct M1HpC667 {
    uint8_t unk00[0x10];
    int32_t mode10;         /* +0x10: 0 none, 1 object, 2 point */
    uint8_t unk14[8];
    union { M1HpObj667 *obj; float pos[4]; } t1C;   /* +0x1C */
    float   yaw2C;          /* +0x2C */
    float   time30;         /* +0x30 */
    void   *obj34;          /* +0x34 */
} M1HpC667;
typedef struct M1HpN667 { uint8_t unk00[0x40]; float m40[16]; } M1HpN667;
extern M1HpObj667 *g_playerObj;
extern float m1_frameUnits42C858;
extern float m1_frameRate42C85C;
M1HpS667   *sub_0001D960(void *o, int k);
int         r2_PointInView(const float *pos, float *dist, float *ang);  /* regargs: pos=ESI */
M1HpObj667 *sub_000C7130(void *o);
void sub_001AD940(float *m);
void sub_001AD8E0(float *d, const float *s, float a);
void sub_001AD7C0(float *d, const float *a, const float *b);

/* 0x00113FB0: as 0x00166FF0 but with a +-50 degree head range: unless the
   body has flag 0x80, look at the nearest of Jack (flag 0x10) and the
   partner from 0x0C7130 (flag 0x20) within 130, turn 2 degrees per frame
   unit while the target is more than 10 degrees off, drop it after 2 s,
   and otherwise ease back toward straight. */
void m1_HeadTurn113FB0(M1HpN667 *n, M1HpC667 *c)
{
    M1HpS667 *s;
    M1HpObj667 *e;
    float *pos;
    float dist;
    float ang;
    float best;
    float m[16];
    float d, step;

    s = sub_0001D960(c->obj34, 4);
    if (s->b4C & 0x80)
        goto apply;
    if (c->time30 > 2.0f) {
        c->mode10 = 0;
        c->t1C.obj = 0;
        c->time30 = 0.0f;
    }
    if (c->mode10 == 0) {
        best = 130.0f;
        if ((s->b4C & 0x10) && r2_PointInView(g_playerObj->pos60, &dist, &ang) && 130.0f > dist) {
            c->mode10 = 1;
            best = dist;
            c->t1C.obj = g_playerObj;
        }
        if ((s->b4C & 0x20) && (e = sub_000C7130(c->obj34)) != 0
            && r2_PointInView(e->pos60, &dist, &ang) && best > dist) {
            c->mode10 = 1;
            c->t1C.obj = e;
        }
    } else {
        switch (c->mode10) {
        case 1: pos = c->t1C.obj->pos60; break;
        case 2: pos = c->t1C.pos; break;
        }
        if (!r2_PointInView(pos, &dist, &ang)) {
            c->mode10 = 0;
            c->t1C.obj = 0;
            c->time30 = 0.0f;
        }
    }
    if (c->mode10 != 0 && !(ang > -0.174532935f && 0.174532935f > ang)) {
        d = ang - c->yaw2C;
        step = m1_frameUnits42C858 * 0.0349065848f;
        if (d > step)
            d = step;
        else if (0.0f - step > d)
            d = 0.0f - step;
        c->yaw2C = d + c->yaw2C;
        if (c->yaw2C > 0.87266463f)
            c->yaw2C = 0.87266463f;
        else if (-0.87266463f > c->yaw2C)
            c->yaw2C = -0.87266463f;
        c->time30 += m1_frameRate42C85C;
    } else {
        step = m1_frameUnits42C858 * 0.0349065848f;
        if (c->yaw2C > step)
            c->yaw2C -= step;
        else if (0.0f - step > c->yaw2C)
            c->yaw2C += step;
        else
            c->yaw2C = 0.0f - step;
    }
apply:
    sub_001AD940(m);
    sub_001AD8E0(m, m, c->yaw2C);
    sub_001AD7C0(n->m40, n->m40, m);
}
