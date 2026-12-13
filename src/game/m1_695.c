/* Area m1, file 695: particle file names. Names inferred. */
#include <stdint.h>

int a6b_Printf3(char *buf, int size, const char *fmt, ...);   /* 0x0007E070 */
int m1_CharDataPath052F30(int sub, int kind, char *buf);      /* regargs sub=EAX kind=EDX buf=ESI */
/* 0x52EC0 takes &kind in EAX, kind in EDX, &sub in EBX and sub on the stack; maps a
   character kind/costume to the one whose particles it shares. Ordinary parameters. */
void sub_00052EC0(int *pkind, int kind, int *psub, int sub);
extern const char m1_ptFmt26BE04[];       /* "efa/pt%02x%02x.efa" */
extern const char m1_ptFmt26BDF0[];       /* "efa/pt%02x00.efa" */

/* 0x52FD0: write "<data folder>efa/ptKKSS.efa" for character kind/costume
   sub after remapping them with 0x52EC0. Kind 6 has no costume part; kind 1
   keeps costume 0xFF only; kinds 10, 11 and unknown kinds use costume 0.
   Input buf in EAX; written as an ordinary parameter. Volatile results keep
   the separate printf sites the original has. */
int m1_PartPath052FD0(char *buf, int kind, int sub)
{
    int n = m1_CharDataPath052F30(sub, kind, buf);
    int x;
    int volatile r;
    sub_00052EC0(&kind, kind, &sub, sub);
    x = 0;
    switch (kind) {
    case 1:
        if (sub == 0xFF) {
            r = a6b_Printf3(buf + n, 0xFF, m1_ptFmt26BE04, kind, 0xFF);
            return n + r;
        }
        r = a6b_Printf3(buf + n, 0xFF, m1_ptFmt26BE04, kind, 0);
        return n + r;
    case 2:
        x = sub;
        break;
    case 3: case 4: case 5: case 7: case 8: case 9: case 12:
        r = a6b_Printf3(buf + n, 0xFF, m1_ptFmt26BE04, kind, sub);
        return n + r;
    case 6:
        r = a6b_Printf3(buf + n, 0xFF, m1_ptFmt26BDF0, kind);
        return n + r;
    }
    return n + a6b_Printf3(buf + n, 0xFF, m1_ptFmt26BE04, kind, x);
}
