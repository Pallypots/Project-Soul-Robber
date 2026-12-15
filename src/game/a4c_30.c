/* Area a4c, file 30: unlock a debug chapter entry (0x00049A40). Names inferred. */
#include <stdint.h>

typedef struct A4cChap { int32_t a; int32_t b; int32_t unk08[2]; } A4cChap;   /* 0x10 bytes */
extern A4cChap  r1j_dbgChapters2C7E40[0x75];
extern int32_t  r1j_dbgChapB2C7E44[];       /* 0x002C7E44 = &r1j_dbgChapters2C7E40[0].b */
extern uint32_t r1j_dbgUnlocked413410[];

/* 0x00049A40: finds the entry (a, b) among the 0x75 debug chapter entries
   and sets its bit in the unlocked-flags array (signed /32 and %32). */
void a4c_ChapUnlock49A40(int a, int b)
{
    int32_t *p = r1j_dbgChapB2C7E44;
    int i, q, r;
    volatile int vi;            /* hides i's range so /32 and %32 stay signed */

    for (i = 0; (unsigned)i < 0x75; i++, p += 4) {
        if (p[-1] == a && *p == b) {
            vi = i;
            q = vi / 32;
            r = vi % 32;
            r1j_dbgUnlocked413410[q] |= 1u << r;
            return;
        }
    }
}
