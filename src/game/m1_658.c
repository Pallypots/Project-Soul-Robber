/* Area m1, file 658: head turn toward a target (0x00166FF0). Names inferred. */
#include <stdint.h>

typedef struct M1HtObj658 { uint8_t unk00[0x60]; float pos60[4]; } M1HtObj658;
typedef struct M1HtS658 { uint8_t unk00[0x4C]; uint8_t b4C; } M1HtS658;
typedef struct M1HtC658 {
    uint8_t unk00[0x10];
    int32_t mode10;         /* +0x10: 0 none, 1 object, 2 point */
    uint8_t unk14[8];
    union { M1HtObj658 *obj; float pos[4]; } t1C;   /* +0x1C */
    float   yaw2C;          /* +0x2C */
    float   time30;         /* +0x30 */
    void   *obj34;          /* +0x34 */
} M1HtC658;
typedef struct M1HtN658 { uint8_t unk00[0x40]; float m40[16]; } M1HtN658;
extern M1HtObj658 *g_playerObj;
extern float m1_frameUnits42C858;
extern float m1_frameRate42C85C;
M1HtS658 *sub_0001D960(void *o, int k);
int  rfl_InGrabRange(const float *pos, float *dist, float *ang);  /* regargs: pos=ESI */
void sub_001AD940(float *m);
void sub_001AD8E0(float *d, const float *s, float a);
void sub_001AD7C0(float *d, const float *a, const float *b);

/* 0x00166FF0: turn node n's head (c->yaw2C, +-pi/2) toward c's target at
   2 degrees per frame unit. The target drops after 2 s; with none, Jack is
   picked up when the body allows it and he is within 50. Outside +-10
   degrees the head eases back to straight. */
void m1_HeadTurn166FF0(M1HtN658 *n, M1HtC658 *c)
{
    M1HtS658 *s;
    float *pos;
    float dist;
    float ang;
    float m[16];
    float d, step;

    s = sub_0001D960(c->obj34, 9);
    if (c->time30 > 2.0f) {
        c->mode10 = 0;
        c->t1C.obj = 0;
        c->time30 = 0.0f;
    }
    if (c->mode10 == 0) {
        if (!(s->b4C & 1))
            goto turn;
        if (rfl_InGrabRange(g_playerObj->pos60, &dist, &ang) && 50.0f > dist) {
            c->mode10 = 1;
            c->t1C.obj = g_playerObj;
        }
    } else {
        switch (c->mode10) {
        case 1: pos = c->t1C.obj->pos60; break;
        case 2: pos = c->t1C.pos; break;
        }
        if (!rfl_InGrabRange(pos, &dist, &ang)) {
            c->mode10 = 0;
            c->t1C.obj = 0;
            c->time30 = 0.0f;
        }
    }
turn:
    if (c->mode10 != 0 && !(ang > -0.174532935f && 0.174532935f > ang)) {
        d = ang - c->yaw2C;
        step = m1_frameUnits42C858 * 0.0349065848f;
        if (d > step)
            d = step;
        else if (0.0f - step > d)
            d = 0.0f - step;
        c->yaw2C += d;
        if (c->yaw2C > 1.57079637f)
            c->yaw2C = 1.57079637f;
        else if (-1.57079637f > c->yaw2C)
            c->yaw2C = -1.57079637f;
        c->time30 += m1_frameRate42C85C;
    } else {
        step = m1_frameUnits42C858 * 0.0349065848f;
        if (c->yaw2C > step)
            c->yaw2C -= step;
        else if (0.0f - step > c->yaw2C)
            c->yaw2C += step;
        else
            c->yaw2C = 0.0f;
    }
    sub_001AD940(m);
    sub_001AD8E0(m, m, c->yaw2C);
    sub_001AD7C0(n->m40, n->m40, m);
}
