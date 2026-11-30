/* Area m1, file 372: character data folder names. Names inferred. */
#include <stdint.h>

int a6b_Printf3(char *buf, int size, const char *fmt, ...);   /* 0x0007E070 */
const char *sub_00052E60(int kind);                           /* regargs: kind=EDX; named folder or 0 */
extern char m1_charDataRoot2DCD78[];     /* "host0:data/char" */
extern const char m1_charDirFmt26142C[]; /* "host0:data/char/%02x/" */
extern const char m1_charDirFmt261410[]; /* "host0:data/char/%02x%02x/" */
extern const char m1_dirDirFmt2613E4[];  /* "%s/%s/" */
extern const char m1_dirFmt2613E0[];     /* "%s/" */

/* 0x52F30: write the data folder for character kind (and costume sub) into buf: kinds 2-5
   and 7 have per-costume folders, kinds 1, 8, 9, 11 and 13 one folder, the rest a named
   folder under the character root (or the root itself).
   Inputs sub in EAX, kind in EDX, buf in ESI; written as ordinary parameters. */
int m1_CharDataPath052F30(int sub, int kind, char *buf) {
    const char *name;
    switch (kind) {
    case 1: case 8: case 9: case 11: case 13:
        return a6b_Printf3(buf, 0xFF, m1_charDirFmt26142C, kind);
    case 2: case 3: case 4: case 5: case 7:
        return a6b_Printf3(buf, 0xFF, m1_charDirFmt261410, kind, sub);
    default:
        name = sub_00052E60(kind);
        if (name)
            return a6b_Printf3(buf, 0xFF, m1_dirDirFmt2613E4, m1_charDataRoot2DCD78, name);
        return a6b_Printf3(buf, 0xFF, m1_dirFmt2613E0, m1_charDataRoot2DCD78);
    }
}
