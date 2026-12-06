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

/* Object whose effect files are loaded by 0x368F0 (only the touched fields). */
typedef struct M1FxList16 { uint8_t unk00[0x0C]; void *buf0C; } M1FxList16;
typedef struct M1Mdl16 { uint8_t unk00[0x0C]; int32_t countC; } M1Mdl16;
typedef struct M1FxObj16 {
    uint8_t     unk000[0x30];
    M1Mdl16    *mdl30;       /* +0x030 model with countC nodes */
    uint8_t     unk034[0x12C - 0x34];
    M1FxList16 *list12C;     /* +0x12C */
} M1FxObj16;
typedef struct M1FxFile16 { uint8_t unk00[8]; int32_t count8; uint8_t unk0C[4]; void *items10[1]; } M1FxFile16;
extern const char r1d_srcName261534[];       /* 0x00261534 source file name */
int   sub_000535F0(int a, int b, int c);
void *sub_00053AB0(int size, int a, int tag);
void *a50_AllocTop(const char *name, int tag);
int   sub_00033FC0(int z, char *buf, int kind, const char *name);  /* regargs: z=EAX buf=ECX kind=EBX; builds the effect file path */
M1FxFile16 *r1e_FileLoadHigh(const char *path, int a, int b);
void  sub_00036860(M1FxObj16 *o, int kind, const char *name, void *item);
void  sub_00053880(void *p);
void *sub_00083140(M1Mdl16 *m, int i);
void  a80_PairSetB(void *rec, void (*fn)(void));
int   sub_00082F70(void *node, void (*fn)(void));
void  sub_00082F40(void *node, void *rec);
void  r1c_ObjRefreshMotion(void);
void  a5b_CurSlotEndTemp(void);

/* 0x000368F0: load the effect file of `name` (kind `kind`) for object o: make sure
   the list at +0x12C exists, allocate its buffer, build the path (0x33FC0), add every
   entry of the file (0x36860), then give each model node without the motion refresh
   callback (0x356A0) a 0x10-byte record with it. Always returns 0. Calls 0x33FC0 with
   z=EAX buf=ECX kind=EBX. */
int m1_FxLoadFile368F0(M1FxObj16 *o, int kind, const char *name)
{
    char path[0x100];
    M1FxFile16 *f;
    uint8_t *rec;
    void *node;
    int i, n;

    if (o == 0) return 0;
    sub_000535F0(-1, kind, (int)name);
    if (o->list12C == 0) {
        o->list12C = sub_00053AB0(0x10, 0, 0xD34);
        sub_0003D860(o->list12C);
    }
    o->list12C->buf0C = a50_AllocTop(r1d_srcName261534, 0xD38);
    sub_00033FC0(0, path, kind, name);
    f = r1e_FileLoadHigh(path, 0, 0);
    if (f) {
        n = f->count8;
        for (i = 0; i < n; i++) sub_00036860(o, kind, name, f->items10[i]);
        sub_00053880(f);
    }
    if (o->mdl30) {
        rec = sub_00053AB0(o->mdl30->countC << 4, 0, 0xD50);
        for (i = 0; i < o->mdl30->countC; i++) {
            node = sub_00083140(o->mdl30, i);
            a80_PairSetB(rec, r1c_ObjRefreshMotion);
            if (node && !sub_00082F70(node, r1c_ObjRefreshMotion)) {
                a80_PairSetB(rec, r1c_ObjRefreshMotion);
                sub_00082F40(node, rec);
            }
            rec += 0x10;
        }
    }
    a5b_CurSlotEndTemp();
    return 0;
}

/* 0x0004F980: does path name match pattern pat part by part (split at '/' by
   0x4F810)?  The first parts must compare equal; when name goes on, the rest is
   matched recursively.  A volatile result on the match path keeps the
   original's two cookie exits.  Calls 0x4F810 with first=ESI rest=EDI. */
__declspec(noinline) int sub_0004F980(const char *pat, const char *name)
{
    char nrest[0x100], prest[0x100], pfirst[0x100], nfirst[0x100];
    volatile int r;
    __stosd((unsigned long *)pfirst, 0, 0x40);
    __stosd((unsigned long *)prest, 0, 0x40);
    m1_SplitPath4F810(pat, pfirst, prest);
    m1_SplitPath4F810(name, nfirst, nrest);
    if (sub_001C9A37(pfirst, nfirst) != 0)
        return 0;
    if (nrest[0] && !sub_0004F980(prest, nrest))
        return 0;
    r = 1;
    return r;
}
