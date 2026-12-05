/* Area m1, file 501: sound-bank path builder at 0x5C000. Names inferred. */
#include <stdint.h>

extern const char m1_fmtSeChr26CC14[];    /* "host0:data/char/%02x/se/se%02x00.sel" */
extern const char m1_fmtSeChr26CBEC[];    /* "host0:data/char/%02x/se/se%02x%02x.sel" */
extern const char m1_fmtSeChr26CBC0[];    /* "host0:data/char/%02x%02x/se/se%02x%02x.sel" */
extern const char m1_fmtSeWld26CB8C[];    /* "host0:data/world/%02x%02x/bgobj/se/se%02x%02x.sel" */
extern const char m2_fmtSel26CB6C[];      /* "host0:data/se/se%02x%02x.sel" */
extern const char m2_fmtSel26CB50[];      /* "host0:data/se/se%02x00.sel" */
extern int32_t m1_worldA41316C, m1_worldB413170;
int sub_0007E070(char *buf, int max, const char *fmt, ...);

/* 0x5C000: build the .sel path of sound bank (kind, sub) into buf.  regargs: kind=EAX buf=ECX sub=EDX */
int m1_SeBankPath05C000(int kind, char *buf, int sub, int common)
{
    if (common != 0) {
        if (kind == 1)
            return sub_0007E070(buf, 0x7F, m2_fmtSel26CB50, 1);
        goto other;
    }
    switch (kind) {
    case 1:
        return sub_0007E070(buf, 0x7F, m1_fmtSeChr26CC14, kind, kind);
    case 2: case 3: case 4: case 5: case 6: case 7:
        return sub_0007E070(buf, 0x7F, m1_fmtSeChr26CBC0, kind, sub, kind, sub);
    case 8: case 9: case 11: case 13: case 15:
        return sub_0007E070(buf, 0x7F, m1_fmtSeChr26CBEC, kind, kind, sub);
    case 12:
        return sub_0007E070(buf, 0x7F, m1_fmtSeWld26CB8C, m1_worldA41316C, m1_worldB413170, kind, sub);
    }
other:
    return sub_0007E070(buf, 0x7F, m2_fmtSel26CB6C, kind, sub);
}
