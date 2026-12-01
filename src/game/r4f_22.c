/* Area r4f, file 22: loading screen loop. Names inferred. */
#include "r4f.h"

extern R4fDDS r4f_loadDds341820;
void sub_001AD6B0(void);                    /* suspend the other threads */

/* 0x001A7A70: create the loading texture from the embedded DDS, suspend the other threads,
   then forever: clear, draw the texture's top-left quarter as a white 512x168 quad at
   (80, 120) on stage 0 (restoring the previous texture), run the frame hook and swap. */
void r4f_LoadingLoop(void)
{
    void *tex;
    void *old;
    R4fQuad q;
    r4f_TexCreateDDS(&r4f_loadDds341820, &tex);
    sub_001AD6B0();
    q.rgba[0] = 255.0f;
    q.rgba[1] = 255.0f;
    q.rgba[2] = 255.0f;
    q.rgba[3] = 255.0f;
    q.x0 = 80.0f;
    q.y0 = 120.0f;
    q.z = 1.0f;
    q.u0 = 0.0f;
    q.v0 = 0.0f;
    q.x1 = 592.0f;
    q.y1 = 288.0f;
    q.u1 = 0.5f;
    q.v1 = 0.25f;
    for (;;) {
        sub_001D6ED0(0, 0, 0xF3, 0, 1.0f, 0);
        sub_001A69C0(0x44, 0);
        old = r4f_GetTexture1D3A80(0);
        r4f_SetTexture1D3AB0(0, tex);
        r4f_DrawQuadT2(&q);
        r4f_SetTexture1D3AB0(0, old);
        if (old != 0)
            r4e_Release1D5F50(old);
        sub_001A7940();
        D3DDevice_Swap(0);
    }
}
