/* Area m1, file 430: slide-in panel animation. Names inferred. */
#include <stdint.h>
#include "m1_slide.h"

extern float m1_frameTime42C858;
void  a60_StepByFrame(float *t, int n);
float sub_001A3ED0(float a);                 /* sinf */

/* 0x000E83A0: phase 0 resets (t 0, edge -224, 128, vertical speed -2) and starts sliding;
   phase 1 steps the timer, moves x from -224 by 224 * 0.02 per frame, falls under gravity
   (2 / (50 / frame time) per frame), and inside the bounce window around frame 50 sets the
   scale to 1 + (1 + sin) / 4, else 1; stops once the edge reaches 544. s arrives in ESI;
   written here as an ordinary parameter. */
void m1_SlideStep0E83A0(M1Slide *s)
{
    float v, lo, a;
    switch (s->phase) {
    case 0:
        s->t = 0.0f;
        s->edgeA8 = -224.0f;
        s->fAC = 128.0f;
        s->vy = -2.0f;
        s->phase = 1;
        return;
    case 1:
        a60_StepByFrame(&s->t, 1);
        s->x = s->t * 224.0f * 0.02f - 224.0f;
        s->y = s->vy + s->y;
        s->vy = 2.0f / (50.0f / m1_frameTime42C858) + s->vy;
        if (s->bounce != 0.0f) {
            v = s->t + 60.0f;
            lo = 110.0f - s->bounce;
            if (v >= lo && s->bounce + 110.0f >= v) {
                a = ((s->bounce * 2.0f - (v - lo)) / s->bounce * 2.0f * 90.0f + 270.0f) * 0.017453292f;
                s->scale = (sub_001A3ED0(a) + 1.0f) * 0.25f + 1.0f;
            } else {
                s->scale = 1.0f;
            }
        }
        if (s->edgeA8 >= 544.0f) {
            s->flags0 &= ~1u;
            s->f4 = 0;
            s->phase = 0;
        }
        return;
    }
}
