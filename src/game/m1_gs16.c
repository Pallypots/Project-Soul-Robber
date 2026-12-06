/* Area m1, /GS file 16: stream path matching (register-argument callers per docs/verification.md). Names inferred. */
#include <stdint.h>
#include <intrin.h>

/* Per-file view of the stream table (layout of M1Stream in m1.h with the path named). */
typedef struct M1StreamG16 {
    int32_t     packed;      /* +0x00 */
    const char *name;        /* +0x04 */
    const char *path8;       /* +0x08 "dir/sub/..." */
    uint8_t     unk0C[0x14];
} M1StreamG16;               /* 0x20 */
/* Match records filled by 0x51110 (0x10 bytes, linked into the list at 0x003E11E0). */
typedef struct M1StreamHit {
    uint8_t      unk00[0x0C];
    M1StreamG16 *stream;     /* +0x0C */
} M1StreamHit;
extern M1StreamG16 m1_streams2C8900[0x21E];  /* 0x002C8900 */
extern uint8_t     m1_hitList3E11E0[];        /* 0x003E11E0 */
extern M1StreamHit m1_hits3E0DD8[];           /* 0x003E0DD8 */
void m1_SplitPath4F810(const char *src, char *first, char *rest);   /* regargs: first=ESI rest=EDI */
int  sub_001C9A37(const char *a, const char *b);                    /* CRT string compare */
void sub_0003D860(void *list);
void sub_0003D880(void *list, void *node);
int  sub_0004F980(const char *pat, const char *name);           /* 0x4F980: rest of the path matches pat part by part */

/* 0x00051110: clear the list at 0x003E11E0 and add a record (0x003E0DD8, 0x10 bytes
   each) for every one of the 541 streams whose path matches `pat` in its first part
   and, if the stream path goes on, in the rest (0x4F980). Calls 0x4F810 with
   first=ESI rest=EDI. */
void m1_StreamsMatch51110(const char *pat)
{
    char pfirst[0x100], prest[0x100], nrest[0x100], nfirst[0x100];
    M1StreamHit *volatile out;
    M1StreamG16 **ps;
    M1StreamG16 *e;
    int i;

    sub_0003D860(m1_hitList3E11E0);
    __stosd((unsigned long *)pfirst, 0, 0x40);
    __stosd((unsigned long *)prest, 0, 0x40);
    m1_SplitPath4F810(pat, pfirst, prest);
    out = m1_hits3E0DD8;
    ps = &m1_hits3E0DD8[0].stream;
    for (i = 0; i < 541; i++) {
        e = &m1_streams2C8900[i];
        m1_SplitPath4F810(e->path8, nfirst, nrest);
        if (sub_001C9A37(pfirst, nfirst) != 0) continue;
        if (nrest[0] && !sub_0004F980(prest, nrest)) continue;
        *ps = e;
        sub_0003D880(m1_hitList3E11E0, out);
        ps += 4;
        out++;
    }
}
