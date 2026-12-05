/* Area a8c, group 5: slot colour set (0x00084910). Names inferred. */
#include "a8c.h"

void r4_Vec4Set(float *v, float x, float y, float z, float w);

/* 0x00084910: for every slot: hidden ones get fade 1 / 0; the others get their
   tint vector (0, 255, x, y) and colour bytes r, g, b, a. */
void a8c_SlotsColour(A8cSlotOwner *o, float x, float y, float r, float g, float b, float a)
{
    uint32_t i;
    A8cSlot *s;
    for (i = 0; i < o->count00; i++) {
        s = &o->slots04[i];
        if (s->flags00 & 4) {
            s->fade2BC = 1.0f;
            s->fade2C0 = 0.0f;
        } else {
            r4_Vec4Set(s->tint2B4, 0.0f, 255.0f, x, y);
            s->rgba2C4[0] = (uint8_t)(int32_t)(double)r;
            s->rgba2C4[1] = (uint8_t)(int32_t)(double)g;
            s->rgba2C4[2] = (uint8_t)(int32_t)(double)b;
            s->rgba2C4[3] = (uint8_t)(int32_t)(double)a;
        }
    }
}
