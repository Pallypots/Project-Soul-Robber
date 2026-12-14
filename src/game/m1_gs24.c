/* Area m1, /GS file 24: recursive archive directory lookup (0x00051020). Names inferred. */
#include <stdint.h>
#include <intrin.h>

/* Directory entry (0x20 bytes): name, data offset/size; a sub-directory has
   attr 0x8000 and its entries at base + off18, count in the low word of +0x1C. */
typedef struct M1DirEnt24 {
    char     name[0x18];
    uint32_t off18;      /* +0x18 */
    uint16_t count1C;    /* +0x1C entry count (directory) / size low word */
    uint16_t attr1E;     /* +0x1E 0x8000 = directory */
} M1DirEnt24;
typedef struct M1Found24 { uint8_t *base; uint32_t off; uint32_t size; } M1Found24;

void m1_SplitPath4F810(const char *src, char *first, char *rest);   /* regargs: first=ESI rest=EDI */
int  sub_001C9A37(const char *a, const char *b);                    /* CRT string compare */

/* 0x51020: find path in directory dir of the archive at base: compare the first
   path part with each entry; a file fills out (base, offset, size) and returns 1,
   a matching directory is searched with the rest of the path. Returns 0 when
   not found. */
int m1_DirFind051020(M1Found24 *out, const char *path, uint8_t *base, const M1DirEnt24 *dir)
{
    __declspec(align(8)) char first[0x100];
    char rest[0x100];
    const M1DirEnt24 *e;
    int32_t volatile n;          /* the original keeps the count in a stack slot */
    int i;

    __stosd((unsigned long *)first, 0, sizeof first / 4);
    __stosd((unsigned long *)rest, 0, sizeof rest / 4);
    m1_SplitPath4F810(path, first, rest);
    e = (const M1DirEnt24 *)(base + dir->off18);
    n = dir->count1C;
    for (i = 0; i < n; i++, e++) {
        if (sub_001C9A37(e->name, first) != 0)
            continue;
        if (e->attr1E != 0x8000) {
            out->base = base;
            out->off = e->off18;
            out->size = *(const uint32_t *)&e->count1C;
            goto found;
        }
        if (m1_DirFind051020(out, rest, base, e) == 1)
            goto found;
    }
    return 0;
found:
    return 1;
}
