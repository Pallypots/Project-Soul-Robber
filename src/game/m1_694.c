/* Area m1, file 694: effect sound/light file names. Names inferred. */
#include <stdint.h>

int a6b_Printf3(char *buf, int size, const char *fmt, ...);   /* 0x0007E070 */
/* 0x33E50 takes mode in eax, sub in ecx, kind in edx and the buffer in esi;
   written as ordinary parameters (see m1_370.c). */
int sub_00033E50(int mode, int sub, int kind, char *buf);
extern const char m1_fxSndFmt261444[];    /* "efs/fx%02x%02x%02x.efs" */
extern const char m1_fxLitFmt26145C[];    /* "efs/fx%02x%02x.efl" */

/* 0x33F30: build an effect sound path "efs/fxKKSSXX.efs" after the folder
   prefix; kinds outside 2..9, 12 and 15 use sub-effect 0. Inputs mode in
   eax, buf in ecx, kind in ebx; written as ordinary parameters. */
int m1_FxSndPath033F30(int mode, char *buf, int kind, int sub, int x)
{
    int n = sub_00033E50(mode, sub, kind, buf);
    int volatile r;             /* keeps the two call sites apart */
    switch (kind) {
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 12: case 15:
        r = a6b_Printf3(buf + n, 0xFF, m1_fxSndFmt261444, kind, sub, x);
        return n + r;
    default:
        return n + a6b_Printf3(buf + n, 0xFF, m1_fxSndFmt261444, kind, 0, x);
    }
}

/* 0x33FC0: same for the light path "efs/fxKKSS.efl". */
int m1_FxLitPath033FC0(int mode, char *buf, int kind, int sub)
{
    int n = sub_00033E50(mode, sub, kind, buf);
    int volatile r;             /* keeps the two call sites apart */
    switch (kind) {
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 12: case 15:
        r = a6b_Printf3(buf + n, 0xFF, m1_fxLitFmt26145C, kind, sub);
        return n + r;
    default:
        return n + a6b_Printf3(buf + n, 0xFF, m1_fxLitFmt26145C, kind, 0);
    }
}
