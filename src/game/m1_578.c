/* Area m1, file 578: flat yaw from one object to another (0x000E2480). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Obj578 { uint8_t unk00[0x60]; float pos60[4]; } M1Obj578;
void  sub_001AD7E0(float *d, const float *s);   /* normalise */
float sub_001A3F20(float x);                    /* acos */

/* 0x000E2480 (regargs a=EAX b=ECX): angle of the flat direction from b to a,
   acos of its z part, negative when x is not positive. Hangs on a null a.
   Returns the value in XMM0. */
__m128 m1_FlatYaw0E2480(M1Obj578 *a, M1Obj578 *b)
{
    float d[4], r;

    if (!a)
        for (;;) ;
    d[0] = a->pos60[0] - b->pos60[0];
    d[1] = 0.0f;
    d[2] = a->pos60[2] - b->pos60[2];
    d[3] = 1.0f;
    sub_001AD7E0(d, d);
    if (d[2] > 1.0f)
        d[2] = 1.0f;
    else if (-1.0f > d[2])
        d[2] = -1.0f;
    if (d[0] > 0.0f) {
        r = sub_001A3F20(d[2]);
        return _mm_load_ss(&r);
    }
    r = -sub_001A3F20(d[2]);
    return _mm_load_ss(&r);
}
