/* Area r4e, file 29: spinning test triangle loop (0x001AE7C0). Names inferred. */
#include "r4e.h"

extern float   r4e_dt40F0EC;            /* 0x0040F0EC frame time */
extern void   *r4e_triVb40F128;         /* 0x0040F128 */
extern int32_t a1a_g1E2148;             /* 0x001E2148 device dirty flags */
extern int32_t r4f_g1E24E8;             /* 0x001E24E8 */
int    sub_001AE4A0(void);
int32_t r4e_TriVbCreate(void);          /* 0x001AE650 */
void   r4e_TimerInit(void);             /* 0x001AE430 */
void   r4d_SemInit(void);               /* 0x001AA200 */
void   r4f_ThreadTableInit(void);       /* 0x001AD260 */
unsigned sub_001C9578(unsigned value, unsigned mask);   /* CRT _controlfp */
void   sub_0003E0F0(int a, int b);
void   r4e_TimerTick(void);             /* 0x001AE710 */
void   OOG_STDCALL sub_001D2E10(int state, R4dMat *out);                    /* GetTransform */
R4dMat *OOG_STDCALL sub_001E5310(R4dMat *out, float yaw, float pitch, float roll);  /* D3DX rotation */
void  *OOG_STDCALL sub_001E522D(void *out, const void *a, const void *b);  /* D3DXMatrixMultiply */
void   OOG_STDCALL r4f_SetTransform1D2CF0(int state, const R4dMat *m);
void   OOG_STDCALL sub_001D6ED0(int n, void *rects, int flags, int color, float z, int stencil);
void   OOG_STDCALL sub_001D26C0(int stream, void *vb, int stride);
void   OOG_STDCALL sub_001D2AC0(int fvf);
void   OOG_STDCALL sub_001D5C30(int prim, int start, int count);

/* 0x001AE7C0: graphics test: when 0x001AE4A0 succeeds, create the triangle,
   start the timer, semaphores and thread table, set the FPU control word,
   then forever turn the world transform by -pi/2 per unit of frame time
   about z, clear, draw the triangle and swap. Returns 0 on failure. */
int r4e_TriTest(void)
{
    R4dMat world, rot;
    if (sub_001AE4A0() < 0)
        return 0;
    r4e_TriVbCreate();
    r4e_TimerInit();
    r4d_SemInit();
    r4f_ThreadTableInit();
    sub_001C9578(0x20000, 0x30000);
    sub_0003E0F0(0, 0);
    for (;;) {
        r4e_TimerTick();
        sub_001D2E10(6, &world);
        sub_001E5310(&rot, 0.0f, 0.0f, r4e_dt40F0EC * -1.57079637f);
        sub_001E522D(&world, &world, &rot);
        r4f_SetTransform1D2CF0(6, &world);
        sub_001D6ED0(0, 0, 0xF3, 0xFF0000FF, 1.0f, 0);
        a1a_g1E2148 |= 0x1200;
        r4f_g1E24E8 = 0;
        sub_001D26C0(0, r4e_triVb40F128, 0x10);
        sub_001D2AC0(0x42);
        sub_001D5C30(5, 0, 3);
        D3DDevice_Swap(0);
    }
}
