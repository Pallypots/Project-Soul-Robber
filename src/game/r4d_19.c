/* Area r4d, file 19: graphics device start-up (0x001AE4A0). Names inferred. */
#include <stdint.h>
#include <intrin.h>
#include "oogie.h"
#include "a1a.h"

/* Present parameters handed to device creation (17 words). */
typedef struct R4dPresent {
    int32_t  width;          /* +0x00 */
    int32_t  height;         /* +0x04 */
    int32_t  format;         /* +0x08 */
    int32_t  bufferCount;    /* +0x0C */
    int32_t  multiSample;    /* +0x10 */
    int32_t  swapEffect;     /* +0x14 */
    int32_t  window;         /* +0x18 */
    int32_t  windowed;       /* +0x1C */
    int32_t  autoDepth;      /* +0x20 */
    int32_t  depthFormat;    /* +0x24 */
    int32_t  flags;          /* +0x28 */
    int32_t  refresh;        /* +0x2C */
    int32_t  interval;       /* +0x30 */
    int32_t  surfaces[4];    /* +0x34 */
} R4dPresent;

typedef struct R4dVec3 { float x, y, z; } R4dVec3;
typedef struct R4dMat44 { float m[16]; } R4dMat44;

extern void *r4d_d3d40F120;                     /* 0x0040F120 */
extern void *r4d_device40F124;                       /* 0x0040F124 device */

void *OOG_STDCALL sub_001D8920(int sdk);                                   /* create the API object */
void  OOG_STDCALL sub_001D8780(int a, int b);                              /* push buffer sizes */
int   OOG_STDCALL sub_001D87A0(int ad, int type, int win, int flags, R4dPresent *pp, void **dev);
void  OOG_STDCALL sub_001D2F00(int state, int32_t *v);                     /* read a state */
void  OOG_STDCALL sub_001D3D70(int state, int32_t *v);
void  OOG_STDCALL sub_001D5850(int v);
void  OOG_STDCALL sub_001D5910(int v);
void  OOG_STDCALL r4d_PerspFovLH(R4dMat44 *m, float fov, float aspect, float zn, float zf);   /* 0x001E4E86 */
void  OOG_STDCALL r4d_LookAtLH(R4dMat44 *m, const R4dVec3 *eye, const R4dVec3 *at, const R4dVec3 *up); /* 0x001E5349 */
void  r4e_RenderInit(void);
void  r4d_ClearAllBuffers(void);

/* 0x001AE4A0: create the API object (fail with E_FAIL), set the push buffer sizes, create
   a 640x480 device with two back buffers and a 24/8 depth buffer (E_FAIL on error), set the
   top bit of state 1 and apply it, set two more states, then load a 45 degree 4:3
   projection (1 to 550) and a view from (0, 0, dist) toward the origin, run the render
   set-up and clear all buffers. */
int r4d_DeviceStart(void)
{
    R4dVec3 at;
    R4dVec3 up;
    R4dVec3 eye;
    int32_t st;
    R4dPresent pp;
    R4dMat44 view;
    R4dMat44 proj;
    r4d_d3d40F120 = sub_001D8920(0);
    if (r4d_d3d40F120 == 0)
        return 0x80004005;
    sub_001D8780(0x100000, 0x40000);
    __stosd((unsigned long *)&pp, 0, 0x11);
    pp.interval = 0;
    pp.width = 0x280;
    pp.height = 0x1e0;
    pp.format = 6;
    pp.bufferCount = 2;
    pp.autoDepth = 1;
    pp.depthFormat = 0x2a;
    pp.swapEffect = 1;
    pp.flags = 0x100;
    if (sub_001D87A0(0, 1, 0, 0x40, &pp, &r4d_device40F124) < 0)
        return 0x80004005;
    sub_001D2F00(1, &st);
    st |= 0x80000000;
    sub_001D3D70(1, 0);
    sub_001D5850(1);
    sub_001D3D70(1, &st);
    sub_001D5910(0);
    r4d_PerspFovLH(&proj, 0.785398185f, 1.33333337f, 1.0f, 550.0f);
    sub_001D2CF0(1, &proj);
    eye.z = -200.0f;
    eye.x = 0.0f;
    eye.y = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    r4d_LookAtLH(&view, &eye, &at, &up);
    sub_001D2CF0(0, &view);
    r4e_RenderInit();
    r4d_ClearAllBuffers();
    return 0;
}
