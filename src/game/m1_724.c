/* Area m1, file 724: place the player at the chapter start (0x00097F70). Names inferred. */
#include <stdint.h>

extern uint8_t *g_playerObj;

void sub_000DFD40(int *chapter, int *part);
void sub_000F5D40(float *dst, const float *src);
void sub_001B2730(float *dst, const float *src);

/* 0x00097F70: copies one of three start points to the player position by
   the current chapter (1, or 6 with part 0 or 1). Any other value hangs
   in a wait loop, as in the original. */
void m1_PlaceStart97F70(void)
{
    volatile int part, chap;    /* volatile: keeps the wait loops cl would delete */
    float v[4];
    float a[4] = { -212.593994f, -0.832000017f, 393.596985f, 1.0f };
    float b[4] = { 163.917007f, -26.5837994f, 180.005997f, 1.0f };
    float c[4] = { -15.0229998f, 1.40699995f, -0.165999994f, 1.0f };
    const float *src;

    sub_000DFD40((int *)&chap, (int *)&part);
    for (;;) {
        if (chap == 1) {
            while (part != 0 && part != 1)
                ;
            src = a;
            goto go;
        }
        if (chap == 6)
            break;
    }
    for (;;) {
        if (part == 0) {
            src = b;
            goto go;
        }
        if (part == 1)
            break;
    }
    src = c;
go:
    sub_000F5D40(v, src);
    sub_001B2730((float *)(g_playerObj + 0x60), v);
}
