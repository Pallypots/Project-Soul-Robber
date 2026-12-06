/* Area m1, file 539: boot sequence step (0x6D350). Names inferred. */
#include <stdint.h>
#include <intrin.h>

extern int32_t  a60_v3E6620;         /* boot step */
extern int32_t  a60_cmd3E6610;       /* what to start after the movies */
extern int32_t  a60_arg3E661C;       /* its argument */
extern int32_t  a60_flag428F78;
extern uint32_t a60_b428F80[0xD9A];
extern void    *a60_work42C5E8;
extern int32_t  r6h_g42A014;
extern int32_t  r6g_menuItem42A018;
extern int32_t  r6h_g42A01C;
extern int32_t  r6d_g42A818;
extern int32_t  r6d_g42A824;

int   a5b_GetVideoMode(void);
int   sub_0004F6D0(int id);
int   sub_0004F680(int id);
int   sub_0004F6B0(int id);
int   sub_0004F4D0(void);
void *a50_Alloc(int pool, int size, int a, int b);
void  r1e_MovieStartA(int id, void *buf);
void  r1e_MovieStartB(int id, void *buf);
void  r6d_LoadTexSet(int k);
void  m1_LoadNum65A50(int k);
void  r6d_AreaLoadImages(void);
void  a60_Set3E65FC(int k);
void  sub_00064CE0(int k);
void  sub_00074510(int k);
void  sub_00074510b(int k);                 /* same function, second name */
void  sub_0006E6B0(int k);
void  sub_0006EA20(int k);
void  sub_0004F700(int id);
int   sub_00053CA0(int k);
void  sub_0004F720(void);
int   sub_0006CAB0(void);

/* 0x0006D350: one boot step per call. Steps 2-9 play the start-up movies (ids picked by
   the video mode, 0xA7, 0xAF) and wait for each to finish; step 100 clears the work block,
   allocates 0xF9210 bytes and starts what a60_cmd3E6610 asks for (texture set or number
   page, area images, menu page, list page, option page), then waits on loading (101) and
   0x6CAB0 (102) before finishing with step 10000 and returning 0. (regargs: none) */
int m1_BootStep6D350(void)
{
    int ok = 1;
    int id, k, c;

    switch (a60_v3E6620) {
    case 0:
        a60_v3E6620 = ok;
        return ok;
    case 1:
        a60_v3E6620 = 2;
        return ok;
    case 2:
        id = a5b_GetVideoMode() + 0xA0;
        if (!sub_0004F6D0(id)) r1e_MovieStartA(id, a50_Alloc(ok, sub_0004F680(id), 0, 0));
        a60_v3E6620 = 3;
        return ok;
    case 3:
        if (sub_0004F4D0()) return ok;
        a60_v3E6620 = 4;
        return ok;
    case 4:
        if (!sub_0004F6D0(0xA7)) r1e_MovieStartB(0xA7, a50_Alloc(ok, sub_0004F6B0(0xA7), 0, 0));
        a60_v3E6620 = 5;
        return ok;
    case 5:
        if (sub_0004F4D0()) return ok;
        a60_v3E6620 = 6;
        return ok;
    case 6:
        id = a5b_GetVideoMode() + 0xA8;
        if (!sub_0004F6D0(id)) r1e_MovieStartA(id, a50_Alloc(5, sub_0004F680(id), 0, 0));
        a60_v3E6620 = 7;
        return ok;
    case 7:
        if (sub_0004F4D0()) return ok;
        a60_v3E6620 = 8;
        return ok;
    case 8:
        if (!sub_0004F6D0(0xAF)) {
            r1e_MovieStartB(0xAF, a50_Alloc(ok, sub_0004F6B0(0xAF), 0, 0));
            a60_v3E6620 = 9;
            return ok;
        }
        a60_flag428F78 = ok;
        a60_v3E6620 = 9;
        return ok;
    case 9:
        if (sub_0004F4D0()) return ok;
        a60_v3E6620 = 100;
        return ok;
    case 100:
        __stosd((unsigned long *)a60_b428F80, 0, 0xD9A);
        a60_work42C5E8 = a50_Alloc(ok, 0xF9210, 0, 0);
        switch (a60_cmd3E6610) {
        case 0:
            a60_v3E6620 = 0x66;
            goto movie;
        case 1:
            k = a60_arg3E661C;
            if (k >= 0x38 && *(volatile int32_t *)&a60_arg3E661C <= 0x3F && k != 0x3D) r6d_LoadTexSet(k);
            else m1_LoadNum65A50(k);
            break;
        case 2:
            r6d_AreaLoadImages();
            a60_Set3E65FC(ok);
            break;
        case 3:
            sub_00064CE0(0);
            k = a60_arg3E661C;
            if (k >= 0xD) { c = 2; k -= 0xD; }
            else if (k >= 9) { c = ok; k -= 9; }
            else c = 0;
            r6h_g42A014 = c;
            r6g_menuItem42A018 = k;
            r6h_g42A01C = k;
            sub_00064CE0(c + 1);
            break;
        case 4:
            k = a60_arg3E661C;
            if (k < 7) {
                r6d_g42A818 = 0;
                r6d_g42A824 = 0;
                sub_00074510(0);
                sub_00074510(2);
            } else {
                k -= 6;
                r6d_g42A818 = k;
                if ((uint32_t)k > 9) {
                    r6d_g42A824 = k - 9;
                    r6d_g42A818 = 9;
                }
                sub_00074510b(0);
                sub_00074510b(ok);
            }
            break;
        case 5:
            sub_0006E6B0(0);
            if (a60_arg3E661C) sub_0006E6B0(a60_arg3E661C);
            else sub_0006EA20(ok);
            break;
        default:
            goto movie;
        }
        a60_v3E6620 = 0x65;
    movie:
        sub_0004F700(0xA7);
        /* fall through */
    case 101:
        if (sub_00053CA0(ok)) return ok;
        sub_0004F720();
        a60_v3E6620 = 0x66;
        /* fall through */
    case 102:
        if (sub_0006CAB0()) return ok;
        a60_v3E6620 = 10000;
        ok = 0;
        break;
    }
    return ok;
}
