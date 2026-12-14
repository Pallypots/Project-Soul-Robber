/* Area m1, file 706: screen quad corner setters and the fade quad (0x001A3FB0, 0x001A40A0, 0x001A5210, 0x001A4220). Names inferred. */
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

#ifndef OOG_STDCALL
#define OOG_STDCALL __stdcall
#endif
typedef struct M1Overlay706 {
    void    *tex[2];      /* +0x00 render targets */
    uint8_t *quad8;       /* +0x08 */
    uint8_t *quadC;       /* +0x0C */
    uint8_t *quad10;      /* +0x10 */
    uint8_t *quads14;     /* +0x14 eight quads */
    int32_t  frame18;     /* +0x18 current texture (r4g_14) */
} M1Overlay706;
extern M1Overlay706 r4g_overlays40AE1C[];
int   OOG_STDCALL sub_001D5F50(void *p);                                                   /* D3D Release */
void *OOG_STDCALL sub_001D60F0(int w, int h, int levels, int usage, int fmt, int pool, int c);  /* CreateTexture */

#define M1_COL706(p, a, b) do {                 \
        M1Vec706 t_;                            \
        t_.x = (a); t_.y = (a);                 \
        t_.z = (a); t_.w = (b);                 \
        *(M1Vec706 *)(p) = t_;                  \
    } while (0)

/* 0x1A4220: (re)create overlay set n: two 128x128 textures (returns -1 when
   one cannot be made), then fresh quads: C = 128x128 texture drawn over the
   640x480 screen, 8 = 128x128 at 1/4 alpha, 10 = full screen at alpha 2,
   and eight 128x128 white quads in 14 (the first set twice). Returns 0. */
int m1_OverlayMake1A4220(int n)
{
    M1Overlay706 *o = &r4g_overlays40AE1C[n];
    M1Vec706 white;
    uint8_t *q;
    int i;

    for (i = 0; i < 2; i++) {
        if (o->tex[i]) {
            sub_001D5F50(o->tex[i]);
            o->tex[i] = 0;
        }
        o->tex[i] = sub_001D60F0(0x80, 0x80, 1, 1, 1, 6, 3);
        if (o->tex[i] == 0)
            return -1;
    }
    o->frame18 = 0;
    if (o->quad8) {
        sub_001AA1D0(o->quad8);
        o->quad8 = 0;
    }
    if (o->quadC) {
        sub_001AA1D0(o->quadC);
        o->quadC = 0;
    }
    if (o->quad10) {
        sub_001AA1D0(o->quad10);
        o->quad10 = 0;
    }
    if (o->quads14) {
        sub_001AA1D0(o->quads14);
        o->quads14 = 0;
    }
    o->quad8 = (uint8_t *)sub_001A8630(0xC0);
    o->quadC = (uint8_t *)sub_001A8630(0xC0);
    o->quad10 = (uint8_t *)sub_001A8630(0xC0);
    o->quads14 = (uint8_t *)sub_001A8630(0x600);

    m1_QuadCorners1A3FB0(o->quadC, 0.0f, 0.0f, 128.0f, 128.0f);
    m1_QuadCorners1A40A0(o->quadC, 0.0f, 0.0f, 640.0f, 480.0f);
    M1_FILL706(o->quadC + 0xA0, 1.0f);
    M1_FILL706(o->quadC + 0x70, 1.0f);
    M1_FILL706(o->quadC + 0x40, 1.0f);
    M1_FILL706(o->quadC + 0x10, 1.0f);

    m1_QuadCorners1A3FB0(o->quad8, 0.0f, 0.0f, 128.0f, 128.0f);
    m1_QuadCorners1A40A0(o->quad8, 0.0f, 0.0f, 1.0f, 1.0f);
    M1_COL706(o->quad8 + 0xA0, 1.0f, 0.25f);
    M1_COL706(o->quad8 + 0x70, 1.0f, 0.25f);
    M1_COL706(o->quad8 + 0x40, 1.0f, 0.25f);
    M1_COL706(o->quad8 + 0x10, 1.0f, 0.25f);

    m1_QuadCorners1A3FB0(o->quad10, 0.0f, 0.0f, 640.0f, 480.0f);
    m1_QuadCorners1A40A0(o->quad10, 0.0f, 0.0f, 1.0f, 1.0f);
    M1_COL706(o->quad10 + 0xA0, 1.0f, 2.0f);
    M1_COL706(o->quad10 + 0x70, 1.0f, 2.0f);
    M1_COL706(o->quad10 + 0x40, 1.0f, 2.0f);
    M1_COL706(o->quad10 + 0x10, 1.0f, 2.0f);

    white.x = 1.0f; white.y = 1.0f; white.z = 1.0f; white.w = 1.0f;
    q = o->quads14;
    for (i = 8; i != 0; i--) {
        m1_QuadCorners1A3FB0(q, 0.0f, 0.0f, 128.0f, 128.0f);
        m1_QuadCorners1A40A0(q, 0.0f, 0.0f, 1.0f, 1.0f);
        *(M1Vec706 *)(q + 0xA0) = white;
        *(M1Vec706 *)(q + 0x70) = white;
        *(M1Vec706 *)(q + 0x40) = white;
        *(M1Vec706 *)(q + 0x10) = white;
        q += 0xC0;
    }
    m1_QuadCorners1A3FB0(o->quads14, 0.0f, 0.0f, 128.0f, 128.0f);
    m1_QuadCorners1A40A0(o->quads14, 0.0f, 0.0f, 1.0f, 1.0f);
    q = o->quads14;
    M1_FILL706(q + 0xA0, 1.0f);
    M1_FILL706(q + 0x70, 1.0f);
    M1_FILL706(q + 0x40, 1.0f);
    M1_FILL706(q + 0x10, 1.0f);
    return 0;
}
