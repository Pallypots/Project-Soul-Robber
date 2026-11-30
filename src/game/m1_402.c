/* Area m1, file 402: debug axes drawn twice in one colour. Names inferred. */
#include <stdint.h>

void      a3c_MaskSetBit(int bit, int on);                         /* 0x00038990 */
void      m1_CmdPush038E80(int a, int b, int c, int d);            /* 0x00038E80 */
void      r1c_ReqPush(int value, int a, int b);                    /* 0x000389C0 */
void      sub_00038A10(int on);
uint32_t *r1_PacketBuild(uint32_t *p);                             /* 0x00038F10 */
void      rtc_LoadViewMatrix(int k, const float *m);               /* 0x00039FE0 */
uint32_t *r1k_DrawAxes(uint32_t *p, float sx, float sy, float sz); /* 0x0003A540 */

/* 0x5D400: draw axes of size 10 twice from command buffer p with view matrix m: first a dim
   pass (colour bytes / 4, low byte / 16) with mask bits 6/3 set and 4 clear, then a full
   colour pass with request 0x47 changed from 0x30000 to 0x50000. The colour comes in EAX;
   written as an ordinary parameter. Its bytes go through a small stack copy as in the
   original (volatile keeps it). */
void m1_DebugAxes05D400(uint32_t color, uint32_t *p, const float *m)
{
    uint8_t volatile cb[4];
    int b0, b1, b2, b3;
    cb[3] = (uint8_t)(color >> 24);
    cb[2] = (uint8_t)(color >> 16);
    cb[1] = (uint8_t)(color >> 8);
    a3c_MaskSetBit(6, 1);
    a3c_MaskSetBit(3, 1);
    a3c_MaskSetBit(4, 0);
    b1 = cb[1];
    b3 = cb[3];
    b0 = (uint8_t)color;
    b2 = cb[2];
    m1_CmdPush038E80(b3 >> 2, b2 >> 2, b1 >> 2, b0 >> 4);
    r1c_ReqPush(0x42, 0x44, 0);
    r1c_ReqPush(0x47, 0x30000, 0);
    sub_00038A10(0);
    p = r1_PacketBuild(p);
    rtc_LoadViewMatrix(0, m);
    p = r1k_DrawAxes(p, 10.0f, 10.0f, 10.0f);
    r1c_ReqPush(0x47, 0x50000, 0);
    sub_00038A10(1);
    m1_CmdPush038E80(b3, b2, b1, b0);
    r1k_DrawAxes(r1_PacketBuild(p), 10.0f, 10.0f, 10.0f);
}

uint32_t *m2_SphereMesh3A6B0(uint32_t *p, float sx, float sy, float sz, int rings, int segs);   /* 0x0003A6B0 */

/* 0x5D510: the sphere twin of 0x5D400: draw a sphere of radius r (4 x 5 segments) twice,
   dim pass then full colour pass. Colour in EAX, written as an ordinary parameter; its bytes
   go through a small stack copy in a different slot order than 0x5D400. */
void m1_DebugSphere05D510(uint32_t color, uint32_t *p, const float *m, float r)
{
    uint8_t volatile cb[4];
    int b0, b1, b2, b3;
    cb[1] = (uint8_t)(color >> 24);
    cb[3] = (uint8_t)(color >> 16);
    cb[2] = (uint8_t)(color >> 8);
    a3c_MaskSetBit(6, 1);
    a3c_MaskSetBit(3, 1);
    a3c_MaskSetBit(4, 0);
    b3 = cb[3];
    b1 = cb[1];
    b0 = (uint8_t)color;
    b2 = cb[2];
    m1_CmdPush038E80(b1 >> 2, b3 >> 2, b2 >> 2, b0 >> 4);
    r1c_ReqPush(0x42, 0x44, 0);
    r1c_ReqPush(0x47, 0x30000, 0);
    sub_00038A10(0);
    p = r1_PacketBuild(p);
    rtc_LoadViewMatrix(0, m);
    p = m2_SphereMesh3A6B0(p, r, r, r, 4, 5);
    r1c_ReqPush(0x47, 0x50000, 0);
    sub_00038A10(1);
    m1_CmdPush038E80(cb[1], b3, b2, b0);
    m2_SphereMesh3A6B0(r1_PacketBuild(p), r, r, r, 4, 5);
}

void a3c_MaskClear(void);   /* 0x00038980 */

/* 0x3A9A0: axes variant: clear the mask first, dim pass at size s (low byte / 8), full
   colour pass at size 10 without re-enabling 0x38A10. Colour in EAX, written as an
   ordinary parameter. */
void m1_DebugAxesS03A9A0(uint32_t color, uint32_t *p, const float *m, float s)
{
    uint8_t volatile cb[4];
    int b0, b1, b2, b3;
    cb[3] = (uint8_t)(color >> 24);
    cb[2] = (uint8_t)(color >> 16);
    cb[1] = (uint8_t)(color >> 8);
    a3c_MaskClear();
    a3c_MaskSetBit(6, 1);
    a3c_MaskSetBit(3, 1);
    a3c_MaskSetBit(4, 0);
    b1 = cb[1];
    b3 = cb[3];
    b0 = (uint8_t)color;
    b2 = cb[2];
    m1_CmdPush038E80(b3 >> 2, b2 >> 2, b1 >> 2, b0 >> 3);
    r1c_ReqPush(0x42, 0x44, 0);
    r1c_ReqPush(0x47, 0x30000, 0);
    sub_00038A10(0);
    p = r1_PacketBuild(p);
    rtc_LoadViewMatrix(0, m);
    p = r1k_DrawAxes(p, s, s, s);
    r1c_ReqPush(0x47, 0x50000, 0);
    m1_CmdPush038E80(b3, b2, b1, b0);
    r1k_DrawAxes(r1_PacketBuild(p), 10.0f, 10.0f, 10.0f);
}
