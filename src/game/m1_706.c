/* Area m1, file 706: screen quad corner setters and the fade quad (0x001A3FB0, 0x001A40A0, 0x001A5210). Names inferred. */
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
__declspec(noinline) void m1_QuadCorners1A3FB0(uint8_t *q, float y, float x, float w, float h)
{
    float r = x + w;
    M1_PUT706(q, x, y);
    M1_PUT706(q + 0x30, r, y);
    y += h;
    M1_PUT706(q + 0x60, x, y);
    M1_PUT706(q + 0x90, r, y);
}

/* 0x1A40A0: the same for a quad whose positions start at +0x20. */
__declspec(noinline) void m1_QuadCorners1A40A0(uint8_t *q, float y, float x, float w, float h)
{
    float r = x + w;
    M1_PUT706(q + 0x20, x, y);
    M1_PUT706(q + 0x50, r, y);
    y += h;
    M1_PUT706(q + 0x80, x, y);
    M1_PUT706(q + 0xB0, r, y);
}

extern uint8_t *r4g_fadeQuad40AE18;
void  sub_001AA1D0(void *p);
void *sub_001A8630(int size);

#define M1_FILL706(p, v) do {                   \
        M1Vec706 t_;                            \
        t_.x = (v); t_.y = (v);                 \
        t_.z = (v); t_.w = (v);                 \
        *(M1Vec706 *)(p) = t_;                  \
    } while (0)

/* 0x1A5210: (re)build the full-screen fade quad: free the old one, allocate
   0xC0 bytes (four 0x30-byte vertices), set positions to 640x480, texture
   coordinates 1..639 x 1..479 and all colours to white. */
void m1_FadeQuadMake1A5210(void)
{
    uint8_t *q;

    if (r4g_fadeQuad40AE18) {
        sub_001AA1D0(r4g_fadeQuad40AE18);
        r4g_fadeQuad40AE18 = 0;
    }
    q = (uint8_t *)sub_001A8630(0xC0);
    r4g_fadeQuad40AE18 = q;
    m1_QuadCorners1A3FB0(q, 0.0f, 0.0f, 640.0f, 480.0f);
    m1_QuadCorners1A40A0(q, 1.0f, 1.0f, 638.0f, 478.0f);
    M1_FILL706(q + 0xA0, 1.0f);
    M1_FILL706(q + 0x70, 1.0f);
    M1_FILL706(q + 0x40, 1.0f);
    M1_FILL706(q + 0x10, 1.0f);
}
