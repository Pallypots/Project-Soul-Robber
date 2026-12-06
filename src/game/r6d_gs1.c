/* Area r6d, /GS file 1: title gallery page file loader 0x00074510.
   Names inferred. */
#include "r6d.h"

extern uint8_t *a60_work42C5E8;               /* 0x0042C5E8 */
extern const char *const r6d_files2DF368[];   /* 0x002DF368 file names / formats */
extern const char r1c_fmtS25FF04[];           /* 0x0025FF04 */
int  a6b_Printf2(char *buf, const char *fmt, ...);
void sub_00053E20(void *img, void *dst);
int  sub_000529F0(void);

/* 0x00074510: load the files of the gallery page: mode 0 the frame and
   cursor images, mode 1 the picked entry and its pages (count per video mode
   from 0x002DF390), mode 2 the three overlay images. */
void r6d_GalleryLoad74510(int mode)
{
    char name[0x40];

    switch (mode) {
    case 0:
        a6b_Printf2(name, r6d_files2DF368[1], r1c_fmtS25FF04, 0, 0);
        sub_00053ED0(name, a60_work42C5E8 + 0x40080);
        sub_00053E20((void *)r6d_files2DF368[2], a60_work42C5E8 + 0x80100);
        sub_00053ED0((void *)r6d_files2DF368[6], a60_work42C5E8 + 0x81180);
        sub_00053ED0((void *)r6d_files2DF368[7], a60_work42C5E8 + 0x81280);
        sub_00053ED0((void *)r6d_files2DF368[8], a60_work42C5E8 + 0x83280);
        sub_00053ED0((void *)r6d_files2DF368[9], a60_work42C5E8 + 0x88280);
        break;
    case 1: {
        int e = r6d_g42A818 + r6d_g42A824;
        int i;
        a6b_Printf2(name, r6d_files2DF368[0], e);
        sub_00053E20(name, a60_work42C5E8 + 0x88680);
        for (i = 0; i < r6d_counts2DF390[sub_000529F0()][e]; i++) {
            a6b_Printf2(name, r6d_files2DF368[1], r1c_fmtS25FF04, e, i);
            sub_00053ED0(name, a60_work42C5E8 + 0x98700 + i * 0x20080);
        }
        break;
    }
    case 2:
        sub_00053ED0((void *)r6d_files2DF368[3], a60_work42C5E8 + 0x88680);
        sub_00053E20((void *)r6d_files2DF368[4], a60_work42C5E8 + 0x98700);
        sub_00053E20((void *)r6d_files2DF368[5], a60_work42C5E8 + 0xB8780);
        break;
    }
}
