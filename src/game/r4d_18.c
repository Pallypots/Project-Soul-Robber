/* Area r4d, file 18: screen border draw. Names inferred. */
#include <stdint.h>
#include <intrin.h>
#include "r4d_border.h"

void sub_001A1FB0(R4dScreenState *out);      /* read the screen state */
void sub_001A1F90(R4dScreenState *st);       /* set it (under the render lock) */
int  sub_0003DE00(void);                     /* screen width (512) */
int  sub_0003DE10(void);                     /* screen height (224) */
void sub_001A69C0(int fmt, int hi);
void sub_001A5F50(R4dFillRect *r, int b);    /* regargs: r=ECX, b on the stack */

/* 0x001A7940: save the screen state, switch to a 640x480 full state, and draw four
   half-transparent black 16-pixel bars around the width x (2 * height) screen (top and
   bottom 32 high centred on the edges, left and right covering the corners), then restore.
   0x1A5F50 takes the rectangle in ECX; written here as an ordinary parameter. */
void r4d_DrawBorder(void)
{
    R4dScreenState st;
    R4dScreenState saved;
    R4dFillRect r;
    R4dFillRect volatile *rv = &r;   /* volatile view keeps each byte and word store */
    int w, h;
    st.mode = 1;
    st.x = 0;
    st.y = 0;
    st.z = 0;
    st.w = 640;
    st.h = 480;
    __stosd((unsigned long *)st.rest, 0, 28);
    sub_001A1FB0(&saved);
    sub_001A1F90(&st);
    w = sub_0003DE00();
    h = sub_0003DE10() * 2;
    sub_001A69C0(0x44, 0);
    rv->depth = 0x7FFFFF00;
    rv->c[1] = 0;
    rv->c[2] = 0;
    rv->c[3] = 0;
    rv->alpha = 0x80;
    rv->x = 0;
    rv->y = -16;
    rv->w = (int16_t)w;
    rv->h = 0x20;
    sub_001A5F50(&r, 1);
    rv->x = 0;
    rv->y = (int16_t)(h - 16);
    rv->w = (int16_t)w;
    rv->h = 0x20;
    sub_001A5F50(&r, 1);
    rv->x = -16;
    rv->y = -16;
    rv->w = 16;
    rv->h = (int16_t)(h + 0x20);
    sub_001A5F50(&r, 1);
    rv->x = (int16_t)w;
    rv->y = -16;
    rv->w = 16;
    rv->h = (int16_t)(h + 0x20);
    sub_001A5F50(&r, 1);
    sub_001A1F90(&saved);
}
