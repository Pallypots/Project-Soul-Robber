/* Area m1, file 498: body move step at 0xA3AE0. Names inferred. */
#include "m1_bodymove.h"

extern float m1_frameTime42C858;
void sub_001ADAF0(float *out, const float *a, const float *b);
void m1_OffsetParts_A23A0(void *s, const float *m);

/* 0xA3AE0: while moving, add the step to the position (and to the parts), add the velocity to the step and,
   unless gravity is off, fall: speed is zeroed while the owner is held (0x18), added to y, then grows by
   0.06 * frame time.  regargs: o=ESI */
void m1_MoverStep0A3AE0(M1BodyMove *o)
{
    if ((o->flags00 & 0x10) == 0)
        return;
    sub_001ADAF0(o->pos70, o->pos70, o->step90);
    o->pos70[3] = 1.0f;
    m1_OffsetParts_A23A0(o, o->step90);
    sub_001ADAF0(o->step90, o->step90, o->velA0);
    o->step90[3] = 1.0f;
    if (o->flags00 & 0x20)
        return;
    if (o->owner120->flags128 & 0x18)
        o->fallSpeed4C = 0.0f;
    o->pos70[1] += o->fallSpeed4C;
    o->fallSpeed4C = m1_frameTime42C858 * 0.06f + o->fallSpeed4C;
}
