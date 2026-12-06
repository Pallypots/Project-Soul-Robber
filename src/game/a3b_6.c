/* Area a3b, file 6: door-loading screen loader (0x00031560). Names inferred. */
#include "a3b.h"
#include "m1_sprite.h"
#include <intrin.h>

/* Loading-screen block at 0x00381828 (0x234 bytes, cleared on load). */
typedef struct A3bLoad6 {
    int32_t  unk00;
    int32_t  sel04;            /* +0x04 picture set 0..13 */
    int32_t  stage08;          /* +0x08 stage text 0..0x38 (0 = none) */
    uint8_t  unk0C[0x5C - 0x0C];
    int32_t  frame5C;          /* +0x5C */
    M1Sprite spr60[3];         /* +0x60 */
} A3bLoad6;

extern A3bLoad6 a3b_load381828;
extern uint8_t *a3b_heap381A5C;          /* 0x003D4C0-byte load buffer */
extern char     a3b_name3817E8[];        /* stage text path */
extern char     a3b_path381A70[];        /* picture path */
extern int32_t  a3b_tex381AB4, a3b_tex381AB0, a3b_tex381A60, a3b_tex381A64, a3b_tex381A68;
extern const char a3b_fmtText283614[];   /* "host0:data/2d/doorload/pig%s/dloadf%02x.pig" */
extern const char a3b_fmtPic2835E8[];    /* "host0:data/2d/doorload/pig/dloadm%02x.pig" */
extern const char *a3b_files283640[5];   /* fixed loading-screen files */

int   sub_0004F6D0(int id);
int   sub_0004F6B0(int id);
void *sub_00053820(int pool, int size, void *a, int b);
int   sub_0004FAE0(int id, void *buf);
int   sub_0004F4D0(void);
void  sub_00053C70(void);
const char *sub_00052A10(void);
int   sub_0007E0A0(char *buf, const char *fmt, ...);
void  sub_00053E20(const char *path, void *dst);
void  sub_00053ED0(const char *path, void *dst);
int   sub_00053CA0(int a);
int   sub_00084C00(const void *p, int a);
void  sub_00014DA0(void *p);
void  sub_00014D00(M1Sprite *s, void *bank, int tex);
void  sub_00014E30(M1Sprite *s, int a, int b, int c, int d);

/* 0x00031560: one step of the loading screen loader for picture set sel and stage text
   stage: load pack 0xB0, allocate the buffer and queue the files, build the textures and
   sprites (state 100 = ready; later calls re-queue a changed picture or text).
   Returns 0 when ready. */
int a3b_DoorLoad31560(int sel, int stage)
{
    int ret = 1;

    switch (a3b_mode381AB8) {
    case 0:
        if (!sub_0004F6D0(0xB0))
            sub_0004FAE0(0xB0, sub_00053820(3, sub_0004F6B0(0xB0), 0, 0));
        a3b_mode381AB8++;
        return ret;
    case 1:
        if (sub_0004F4D0())
            break;
        a3b_heap381A5C = sub_00053820(3, 0x3D4C0, 0, 0);
        __stosd((unsigned long *)&a3b_load381828, 0, 0x8D);
        a3b_load381828.sel04 = sel;
        a3b_load381828.stage08 = stage;
        if ((unsigned)sel >= 0xE)
            a3b_load381828.sel04 = 0;
        if ((unsigned)stage >= 0x39)
            a3b_load381828.stage08 = 0;
        sub_00053C70();
        sub_0007E0A0(a3b_name3817E8, a3b_fmtText283614, sub_00052A10(), a3b_load381828.stage08);
        sub_0007E0A0(a3b_path381A70, a3b_fmtPic2835E8, a3b_load381828.sel04);
        sub_00053E20(a3b_path381A70, a3b_heap381A5C);
        if (a3b_load381828.stage08)
            sub_00053E20(a3b_name3817E8, a3b_heap381A5C + 0x4080);
        sub_00053E20(a3b_files283640[0], a3b_heap381A5C + 0x14100);
        sub_00053E20(a3b_files283640[1], a3b_heap381A5C + 0x14340);
        sub_00053E20(a3b_files283640[2], a3b_heap381A5C + 0x243C0);
        sub_00053ED0(a3b_files283640[3], a3b_heap381A5C + 0x34440);
        sub_00053ED0(a3b_files283640[4], a3b_heap381A5C + 0x3C4C0);
        a3b_tex381AB4 = -1;
        a3b_tex381AB0 = -1;
        a3b_tex381A60 = -1;
        a3b_tex381A64 = -1;
        a3b_tex381A68 = -1;
        a3b_load381828.frame5C = 0;
        a3b_mode381AB8 = 2;
        /* fall through */
    case 2:
        if (sub_00053CA0(1))
            break;
        if (a3b_tex381AB4 >= 0) sub_001B9FC0(a3b_tex381AB4);
        if (a3b_tex381AB0 >= 0) sub_001B9FC0(a3b_tex381AB0);
        if (a3b_tex381A60 >= 0) sub_001B9FC0(a3b_tex381A60);
        if (a3b_tex381A64 >= 0) sub_001B9FC0(a3b_tex381A64);
        if (a3b_tex381A68 >= 0) sub_001B9FC0(a3b_tex381A68);
        a3b_tex381AB4 = sub_00084C00(a3b_heap381A5C, 0);
        if (a3b_load381828.stage08)
            a3b_tex381AB0 = sub_00084C00(a3b_heap381A5C + 0x4080, 0);
        a3b_tex381A60 = sub_00084C00(a3b_heap381A5C + 0x14340, 0);
        a3b_tex381A64 = sub_00084C00(a3b_heap381A5C + 0x243C0, 0);
        a3b_tex381A68 = sub_00084C00(a3b_heap381A5C + 0x34440, 0);
        sub_00014DA0(a3b_heap381A5C + 0x14100);
        sub_00014DA0(a3b_heap381A5C + 0x3C4C0);
        sub_00014D00(&a3b_load381828.spr60[0], a3b_heap381A5C + 0x14100, a3b_tex381AB0);
        sub_00014E30(&a3b_load381828.spr60[0], 0, 0, 0, 0);
        sub_00014D00(&a3b_load381828.spr60[1], a3b_heap381A5C + 0x3C4C0, a3b_tex381A68);
        sub_00014E30(&a3b_load381828.spr60[1], 0, 0, 0, 0);
        a3b_load381828.spr60[2] = a3b_load381828.spr60[1];
        ret = 0;
        a3b_mode381AB8 = 100;
        break;
    case 100:
        if ((unsigned)sel >= 0xE)
            sel = 0;
        if ((unsigned)stage >= 0x39)
            stage = 0;
        if (a3b_load381828.sel04 != sel) {
            a3b_load381828.sel04 = sel;
            sub_0007E0A0(a3b_path381A70, a3b_fmtPic2835E8, sel);
            sub_00053E20(a3b_path381A70, a3b_heap381A5C);
            a3b_mode381AB8 = 2;
        }
        if (a3b_load381828.stage08 != stage) {
            a3b_load381828.stage08 = stage;
            sub_0007E0A0(a3b_name3817E8, a3b_fmtText283614, sub_00052A10(), stage);
            if (a3b_load381828.stage08)
                sub_00053E20(a3b_name3817E8, a3b_heap381A5C + 0x4080);
            a3b_mode381AB8 = 2;
        }
        ret = a3b_mode381AB8 != 100;
        break;
    }
    return ret;
}
