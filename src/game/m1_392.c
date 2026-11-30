/* Area m1, file 392: point lights of a light set. Names inferred. */
#include "m1_light.h"

/* 0x3D6F0: copy n point lights (at most 64) into the set and reset the remaining slots to
   white lights of range 10 at the origin. Inputs n in EAX, src in ECX, set in EDX; written
   as ordinary parameters. */
void sub_0003D6F0(int n, const M1PointLight *s, M1LightSet *set) {
    const M1PointLight *volatile src = s;
    M1PointLight *volatile d = set->point;   /* volatile walk pointer keeps base+offset stores */
    M1PointLight *end;
    if (n >= 0x40)
        n = 0x40;
    end = &set->point[n];
    set->pointCount = n;
    for (; d != end; d++, src++) {
        d->flags = src->flags;
        d->pos[0] = src->pos[0];
        d->pos[1] = src->pos[1];
        d->pos[2] = src->pos[2];
        d->colour[0] = src->colour[0];
        d->colour[1] = src->colour[1];
        d->colour[2] = src->colour[2];
        d->range = src->range;
    }
    for (; d != set->point + 64; d++) {
        d->flags = 0;
        d->pos[0] = 0.0f;
        d->pos[1] = 0.0f;
        d->pos[2] = 0.0f;
        d->colour[0] = 1.0f;
        d->colour[1] = 1.0f;
        d->colour[2] = 1.0f;
        d->range = 10.0f;
    }
}
