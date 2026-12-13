/* Area r4i, /GS file 3: open a music stream (0x001AA6C0). Names inferred. */
#include "r4i.h"
#include "r4d.h"

typedef struct R4iStreamDesc { void *file; int32_t offset; int32_t packets; int32_t buffer; } R4iStreamDesc;
extern char  r4i_songNames3402E0[5][20];   /* tracks 3..7 */
extern const char r4i_fmtXwb27B6FC[];
extern void *r4d_drvDev40E690;
extern void *aac_g40E698;
int   sub_001C7FDE(char *buf, const char *fmt, ...);
void  sub_001A7A70(void);                 /* fatal file error */
int   OOG_STDCALL sub_00222463(void *dev, R4iStreamDesc *d, void *out);
void  aac_SendBlock(void *e, int id, int a, int b, int c);   /* 0x001AA590 */

/* 0x001AA6C0: when no sound bank is active, open the wave bank file of
   music track n (3..7) and create its stream (1000-packet buffers); on
   failure close the file, else start track n on the music engine. */
void r4i_MusicOpen1AA6C0(int n)
{
    char path[0x28];
    R4iStreamDesc d;
    void *h;

    if (r4i_drvMode40E348 != 0)
        return;
    {
        int32_t volatile vn = n;   /* keeps the signed 3..7 test as two compares */
        if (vn < 3 || vn > 7)
            return;
    }
    {
        int32_t volatile k = n * 5;        /* dword index of name n-3 as n*5-15; volatile */
        k += -15;                          /* keeps the table base unfolded */
        sub_001C7FDE(path, r4i_fmtXwb27B6FC, (char *)((int32_t *)r4i_songNames3402E0 + k));
    }
    h = sub_001BCD0D(path, 0x80000000, 1, 0, 3, 0x60000000, 0);
    if (h == (void *)-1)
        sub_001A7A70();
    d.file = h;
    d.offset = 0;
    d.packets = 1000;
    d.buffer = 1000;
    if (sub_00222463(r4d_drvDev40E690, &d, &aac_g40E698) != 0) {
        sub_001BC6FD(h);
        return;
    }
    aac_SendBlock(r4f_engines40C868, n, 0, 1, 0);
    sub_00222726((void *)r4f_engines40C868, n, 2, 0);
}
