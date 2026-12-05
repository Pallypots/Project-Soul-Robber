/* Shared types for the three-curve key paths at 0x424040 (area m1). */
#ifndef M1_CURVE_H
#define M1_CURVE_H
#include <stdint.h>

/* One key curve: six slices carved by 0x62050 (same layout as A60Slices). */
typedef struct M1Curve {
    int32_t u00;
    float  *t;              /* +0x04 key times */
    float  *v;              /* +0x08 key values */
    float  *s[4];           /* +0x0C spline terms */
} M1Curve;                  /* 0x1C bytes */

/* 0x424040: x/y/z curves, time and rate, and storage for three keys per curve. */
typedef struct M1Path {
    M1Curve c[3];           /* +0x00 x, y, z */
    float   t;              /* +0x54 */
    float   dt;             /* +0x58 */
    float   buf[3][18];     /* +0x5C 3 keys x 6 slices per curve */
} M1Path;                   /* 0x134 bytes */
extern M1Path m1_paths424040[];

void  sub_00062050(M1Curve *c, float *buf, int n);   /* carve the slices */
void  sub_00061C50(M1Curve *c, int n);               /* build the curve */
float sub_00062080(M1Curve *c, float t);             /* evaluate at t */

#endif
