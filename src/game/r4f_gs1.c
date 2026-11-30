/* Area r4f, /GS file 1: driver slot opens its sound-effect wave bank (0x001AD1B0). Names inferred. */
#include "r4f.h"

int  sub_001C7FDE(char *buf, const char *fmt, ...);                 /* CRT sprintf */
/* 0x001A3D60: open a stream file (thiscall, ECX=f); declared stdcall like the other r4f
   member callees. Returns nonzero on success. */
int  OOG_STDCALL sub_001A3D60(R4fStrFile *f, const char *path, int mode);
extern const char r4f_fmtXwb27B9B0[];          /* "d:\XACT_data\se_data\%s\%s.xwb" */
extern const char r4f_bankNames337F08[][20];   /* wave bank names, 20 bytes each */

/* 0x001AD1B0: reset the slot, take bank (negative = 0), build the wave bank path
   d:\XACT_data\se_data\NAME\NAME.xwb and open it as the first stream file (mode 10).
   On success sets fB0 and returns 0; on failure sets fAC and returns 1.
   thiscall: s=ECX, written as __fastcall with unused EDX. */
int R4D_FASTCALL r4f_SlotOpenBank(R4fSlot *s, int unusedEdx, int bank)
{
    char path[0x104];
    r4f_SlotReset(s);
    s->id00 = bank < 0 ? 0 : bank;
    sub_001C7FDE(path, r4f_fmtXwb27B9B0, r4f_bankNames337F08[s->id00], r4f_bankNames337F08[s->id00]);
    if (sub_001A3D60(&s->file08, path, 10)) {
        s->fB0 = 1;
        return 0;
    }
    s->fAC = 1;
    return 1;
}
