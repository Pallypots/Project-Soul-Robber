/* Area m1, file 685: flyer motion update (0x16EBE0). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M1Rec685 {
    uint32_t flags00;       /* +0x00 */
    uint8_t  unk04[0x2C - 0x04];
    float    hover2C;       /* +0x2C hover height */
    uint8_t  unk30[0x34 - 0x30];
    float    speed34;       /* +0x34 */
    float    t38;           /* +0x38 speed-change timer */
    float    yaw3C;         /* +0x3C */
    float    ground40;      /* +0x40 */
    float    t44;           /* +0x44 grow timer */
    float    t48;           /* +0x48 idle timer */
    void    *fx4C;          /* +0x4C */
} M1Rec685;
typedef struct M1Ai685 {
    uint8_t   unk00[0x58];
    int32_t   step58;       /* +0x58 */
    uint8_t   unk5C[0x74 - 0x5C];
    M1Rec685 *rec74;        /* +0x74 */
} M1Ai685;
typedef struct M1Obj685 {
    uint8_t  unk000[0x20];
    float   *m20;           /* +0x20 */
    uint8_t  unk024[0x30 - 0x24];
    void    *anim30;        /* +0x30 */
    uint8_t  unk034[0x50 - 0x34];
    float    pitch50;       /* +0x50 */
    float    yaw54;         /* +0x54 */
    uint8_t  unk058[0x64 - 0x58];
    float    y64;           /* +0x64 */
    uint8_t  unk068[0x80 - 0x68];
    float    vel80[4];      /* +0x80 (+0x84 lift, +0x88 forward) */
} M1Obj685;

extern float m1_frameTime42C858;          /* 0x0042C858 */
extern float m1_frameRate42C85C;          /* 0x0042C85C */
extern float aec_fps42C964;               /* 0x0042C964 */
int   sub_000833E0(void *anim);
int   sub_001C7EE1(void);
void  b16_PlayAnim(M1Obj685 *o, M1Ai685 *s, int a);   /* 0x00167200 */
void  m1_FlyerCircle16C560(M1Obj685 *o);
void  rbj_Bob16C690(M1Ai685 *s);                     /* regargs: s=EAX */
void  m1_AnimScale0EE6D0(M1Obj685 *o, float k);
void *aab_Attach36750(M1Obj685 *o, int a);
void  rbj_MatRotX(float *d, float *s, float a);      /* 0x001AD8B0 */
void  rbj_MatRotY(float *d, float *s, float a);      /* 0x001AD8E0 */
void  rbj_MatIdentity(float *m);                     /* 0x001AD940 */
void  rbj_VecTransform(float *d, float *m, float *v); /* 0x001AD9B0 */

#define FORWARD88(o) ((o)->vel80[2])
#define LIFT84(o)    ((o)->vel80[1])

/* 0x0016EBE0: flyer motion. Step 3 schedules an idle anim after
   2..4 s; flag 0x200 levels the pitch; 4 circles, 0x80 bobs. Flag 0x20000
   flies at full speed (60/s), 0x400 accelerates and 0x800 brakes toward
   20/s (each swaps after 1..4 s), 0x2000 slows to a stop; the forward speed
   is applied at +0x88. 0x1000 keeps the hover height, 0x40000 grows the
   model for 3 s and attaches its effect. Angles wrap to -pi..pi and the
   velocity is turned by the heading. */
void m1_FlyerMove16EBE0(M1Obj685 *o, M1Ai685 *s)
{
    M1Rec685 *r = s->rec74;
    uint32_t f;
    float v, lim, d, k;
    float m[4][4];

    if (s->step58 == 3 && sub_000833E0(o->anim30)) {
        r->t48 = ((float)(sub_001C7EE1() % 120) + 120.0f) / m1_frameTime42C858 * m1_frameRate42C85C;
        r->flags00 |= 0x400000;
        b16_PlayAnim(o, s, 1);
    }
    if (r->flags00 & 0x400000) {
        r->t48 -= m1_frameRate42C85C;
        if (0.0f > r->t48) {
            r->flags00 &= ~0x400000u;
            b16_PlayAnim(o, s, 3);
        }
    }
    if (r->flags00 & 0x200) {
        v = m1_frameTime42C858 * 0.00872664619f + o->pitch50;
        o->pitch50 = v;
        if (v > 0.0f) {
            o->pitch50 = 0.0f;
            r->flags00 &= ~0x200u;
        }
    }
    if (r->flags00 & 4)
        m1_FlyerCircle16C560(o);
    if ((int8_t)r->flags00 < 0 && !(r->flags00 & 0x200))   /* bit 0x80 */
        rbj_Bob16C690(s);
    f = r->flags00;
    if (f & 0x20000) {
        r->speed34 = m1_frameRate42C85C * 60.0f * m1_frameTime42C858;
        FORWARD88(o) = 0.0f - m1_frameRate42C85C * 60.0f * m1_frameTime42C858;
    } else if (f & 0x400) {
        v = (m1_frameRate42C85C * 60.0f * m1_frameTime42C858 - m1_frameRate42C85C * 20.0f * m1_frameTime42C858)
            / (aec_fps42C964 * 3.0f / m1_frameTime42C858) + r->speed34;
        r->speed34 = v;
        lim = m1_frameRate42C85C * 60.0f * m1_frameTime42C858;
        if (v > lim)
            r->speed34 = lim;
        r->t38 -= m1_frameRate42C85C;
        if (0.0f > r->t38) {
            r->flags00 = f ^ 0xC00;
            r->t38 = (float)(sub_001C7EE1() % 180 + 60) / m1_frameTime42C858 * m1_frameRate42C85C;
        }
        FORWARD88(o) = 0.0f - r->speed34;
    } else if (f & 0x800) {
        v = r->speed34 - (m1_frameRate42C85C * 60.0f * m1_frameTime42C858 - m1_frameRate42C85C * 20.0f * m1_frameTime42C858)
            / (aec_fps42C964 * 3.0f / m1_frameTime42C858);
        r->speed34 = v;
        lim = m1_frameRate42C85C * 20.0f * m1_frameTime42C858;
        if (lim > v)
            r->speed34 = lim;
        r->t38 -= m1_frameRate42C85C;
        if (0.0f > r->t38) {
            r->flags00 = f ^ 0xC00;
            r->t38 = (float)(sub_001C7EE1() % 180 + 60) / m1_frameTime42C858 * m1_frameRate42C85C;
        }
        FORWARD88(o) = 0.0f - r->speed34;
    } else if (f & 0x2000) {
        v = r->speed34 - m1_frameRate42C85C * 0.5f * m1_frameTime42C858;
        r->speed34 = v;
        if (0.0f > v) {
            r->speed34 = 0.0f;
            r->flags00 = f & ~0x2000u;
        }
        FORWARD88(o) = 0.0f - r->speed34;
    }
    if (r->flags00 & 0x1000) {
        d = o->y64 - r->ground40 - r->hover2C;
        if (d > 5.0f)
            k = -3.0f;
        else if (-5.0f > d)
            k = 3.0f;
        else {
            r->flags00 &= ~0x1000u;
            goto grow;
        }
        LIFT84(o) = m1_frameRate42C85C * k * m1_frameTime42C858 + LIFT84(o);
    }
grow:
    if (r->flags00 & 0x40000) {
        v = r->t44 - m1_frameRate42C85C;
        r->t44 = v;
        if (0.0f > v) {
            r->flags00 &= ~0x40000u;
            r->t44 = 0.0f;
        }
        m1_AnimScale0EE6D0(o, (3.0f - r->t44) * 0.333333343f);
        if (1.0f > r->t44 && (r->flags00 & 0x800000) && r->fx4C == 0)
            r->fx4C = aab_Attach36750(o, 0);
    }
    if (-3.14159274f > o->pitch50)
        o->pitch50 += 6.28318548f;
    if (o->pitch50 > 3.14159274f)
        o->pitch50 -= 6.28318548f;
    if (-3.14159274f > o->yaw54)
        o->yaw54 += 6.28318548f;
    if (o->yaw54 > 3.14159274f)
        o->yaw54 -= 6.28318548f;
    rbj_MatRotX(o->m20, o->m20, o->pitch50);
    rbj_MatRotY(o->m20, o->m20, o->yaw54);
    rbj_MatIdentity(m[0]);
    rbj_MatRotY(m[0], m[0], (r->flags00 & 0x2000) ? r->yaw3C : o->yaw54);
    rbj_VecTransform(o->vel80, m[0], o->vel80);
}
