/* Area m1, file 615: evaluate a cubic spline curve (0x00062080). Names inferred. */
#include <stdint.h>
#include "m1_curve.h"

/* 0x00062080: find the last key at or before t (searching back from the
   end) and evaluate that segment's cubic at t; 0 when the key is past the
   count. The original compiler unrolled the search by four, walking the key
   times with a pointer biased to key i - 2; the unroll is written by hand
   and volatile walk pointers keep the biases. */
float m1_CurveEval62080(M1Curve *c, float t)
{
    float *volatile w;
    float *p;
    float d, r;
    int i;
    volatile int zero;      /* i >= zero gives jl/jge (cl tests the sign bit against a literal 0) */
    r = 0.0f;
    i = c->u00 - 1;
    if (i + 1 >= 4) {
        w = c->t + i - 2;
        do {
            p = w;
            if (t - p[2] >= 0.0f)
                goto found;
            if (t - p[1] >= 0.0f) {
                i -= 1;
                goto found;
            }
            if (t - p[0] >= 0.0f) {
                i -= 2;
                goto found;
            }
            if (t - p[-1] >= 0.0f) {
                i -= 3;
                goto found;
            }
            i -= 4;
            w -= 4;
        } while (i >= 3);
    }
    zero = 0;
    if (i >= zero) {
        w = c->t + i;
        do {
            p = w;
            if (t - *p >= 0.0f)
                break;
            i--;
            w -= 1;
        } while (i >= zero);
    }
found:
    if (i <= c->u00) {
        d = t - c->t[i];
        r = ((c->s[3][i] * d + c->s[2][i]) * d + c->s[1][i]) * d + c->s[0][i];
    }
    return r;
}
