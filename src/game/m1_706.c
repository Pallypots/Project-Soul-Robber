/* Area m1, file 706: screen quad corner setters (0x001A3FB0, 0x001A40A0). Names inferred. */
#include <stdint.h>

typedef struct M1Vec706 { float x, y, z, w; } M1Vec706;

/* Store (x, y, 0, 0) through a temporary like the original. */
#define M1_PUT706(p, a, b) do {                 \
        M1Vec706 t_;                            \
        t_.x = (a); t_.y = (b);                 \
        t_.z = 0.0f; t_.w = 0.0f;               \
        *(M1Vec706 *)(p) = t_;                  \
    } while (0)

/* 0x1A3FB0: set the four corner positions of a quad whose vertices are
   0x30 bytes apart: (x,y) (x+w,y) (x,y+h) (x+w,y+h). Inputs quad in EAX,
   y in XMM1, x in XMM3; written as ordinary parameters. */
void m1_QuadCorners1A3FB0(uint8_t *q, float y, float x, float w, float h)
{
    float r = x + w;
    M1_PUT706(q, x, y);
    M1_PUT706(q + 0x30, r, y);
    y += h;
    M1_PUT706(q + 0x60, x, y);
    M1_PUT706(q + 0x90, r, y);
}

/* 0x1A40A0: the same for a quad whose positions start at +0x20. */
void m1_QuadCorners1A40A0(uint8_t *q, float y, float x, float w, float h)
{
    float r = x + w;
    M1_PUT706(q + 0x20, x, y);
    M1_PUT706(q + 0x50, r, y);
    y += h;
    M1_PUT706(q + 0x80, x, y);
    M1_PUT706(q + 0xB0, r, y);
}
