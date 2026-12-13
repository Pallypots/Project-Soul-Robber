/* Area m1, file 609: effect placement on an event. Names inferred. */
#include <stdint.h>

typedef struct M1Res609 { uint8_t unk00[0x130]; int32_t res130; } M1Res609;
typedef struct M1T609 { M1Res609 *p0; uint8_t unk04[0x0C]; int32_t n10; } M1T609;
typedef struct M1O609 { uint8_t unk00[0x74]; M1T609 *t74; } M1O609;
typedef struct M1Ev609 { int32_t kind; } M1Ev609;
void *sub_00035DD0(void *o, int a, int b, int c);
void  sub_00033880(void *fx, float *m);
void  sub_00034DD0(void *fx, const float *pos, const float *dir, const float *up);
int   sub_000ED780(void *o);

/* 0x00195400: on event 5 or 0x23: pick the effect (kind 3 or 4 creates one
   from the resource with flag 1 or 0, otherwise the object itself), read
   its matrix and place it at the matrix position facing along row 2 with
   up (0, 1, 0, 1), then destroy a. Always returns 0. */
int m1_EvPlaceFx195400(void *a, M1O609 *o, M1Ev609 *ev)
{
    M1T609 *t = o->t74;
    float up[4];
    float m[4][4];
    void *fx;
    void *volatile r;           /* keeps the two create calls apart */
    if (ev->kind != 5 && ev->kind != 0x23)
        return 0;
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 1.0f;
    if (t->n10 == 3)
        fx = r = sub_00035DD0(a, t->p0->res130, 1, 1);
    else if (t->n10 == 4)
        fx = sub_00035DD0(a, t->p0->res130, 0, 1);
    else
        fx = o;
    sub_00033880(fx, m[0]);
    sub_00034DD0(fx, m[3], m[2], up);
    sub_000ED780(a);
    return 0;
}
