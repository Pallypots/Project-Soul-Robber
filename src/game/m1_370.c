/* Area m1, file 370: effect file names. Names inferred. */
#include <stdint.h>

int a6b_Printf3(char *buf, int size, const char *fmt, ...);   /* 0x0007E070 */
/* 0x33E50 takes mode in eax, sub in ecx, kind in edx and the buffer in esi;
   written as ordinary parameters. Writes the effect folder prefix and returns its length. */
int sub_00033E50(int mode, int sub, int kind, char *buf);
extern const char m1_fxNameFmt261484[];   /* "efs/fx%02x%02x.efr" */
extern const char m1_fxNameFmt261470[];   /* "efs/fx%02x00.efr" */
/* The kind-1 path uses its own copy of the "%02x%02x" literal; the linker pooled the two strings. */
extern const char m1_fxNameFmt261484b[];

/* 0x34050: build an effect file path: the folder prefix, then "efs/fxKKSS.efr"
   (kind 1 always uses sub-effect 0 of kind 1, kind 11 has no sub-effect).
   Inputs mode in eax, buf in ecx, kind in ebx; written as ordinary parameters. */
int m1_FxPath034050(int mode, char *buf, int kind, int sub) {
    int n = sub_00033E50(mode, sub, kind, buf);
    switch (kind) {
    default:
        return n + a6b_Printf3(buf + n, 0xFF, m1_fxNameFmt261484, kind, sub);
    case 11:
        return n + a6b_Printf3(buf + n, 0xFF, m1_fxNameFmt261470, 11);
    case 1:
        return n + a6b_Printf3(buf + n, 0xFF, m1_fxNameFmt261484b, 1, 0);
    }
}
