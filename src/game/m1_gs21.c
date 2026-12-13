/* Area m1, /GS file 21: load an effect model pack (0x00189A80). Names inferred. */
#include <stdint.h>

typedef struct M1FxSlot21 {
    uint8_t  unk000[4];
    int32_t  state4;           /* +0x004 */
    int32_t  key8;             /* +0x008 */
    uint8_t  unk00C[0x20 - 0x0C];
    void    *data20;           /* +0x020 loaded pack, 0 = free */
    uint8_t  unk024[0x150 - 0x24];
} M1FxSlot21;
extern int32_t     m1_fxBones414444;      /* nonzero = loading blocked */
extern const char *m1_fxNames32C3C0[];    /* pack name per effect model id */
extern M1FxSlot21 *m1_fxObjs3FF584;       /* 11 slots */
extern const char  m3_fmtCharDir2783FC[];
void a6b_Printf2(char *dst, const char *fmt, ...);
void r1d_LoadPack(M1FxSlot21 *e, const char *path);
void sub_00036790(M1FxSlot21 *e);

/* 0x00189A80: load effect model id into a free slot: 0 while loading is
   blocked or id has no pack name or no slot is free; 1 when a slot
   already holds id or after loading it (state 5).  /GS with four cookie
   exits like the original: each separate exit returns a volatile of its
   own type (so cl neither merges nor moves them), the shared exit returns
   r through goto ok/out. */
int m1_FxModelLoad189A80(int id)
{
    char path[0x100];
    const char *name;
    M1FxSlot21 *pool, *e;
    int i, r;

    if (m1_fxBones414444 != 0) {
        volatile int16_t busy = 0;
        return busy;
    }
    name = m1_fxNames32C3C0[id];
    r = 0;
    if (name == 0)
        goto out;
    pool = m1_fxObjs3FF584;
    for (i = 0; i < 11; i++)
        if (pool[i].key8 == id)
            goto ok;
    for (i = 0; i < 11; i++)
        if (pool[i].data20 == 0)
            break;
    if (i >= 11) {
        volatile int none = 0;
        return none;
    }
    e = &pool[i];
    if (e == 0) {
        volatile int8_t bad = 0;
        return bad;
    }
    a6b_Printf2(path, m3_fmtCharDir2783FC, name);
    r1d_LoadPack(e, path);
    e->state4 = 5;
    e->key8 = id;
    sub_00036790(e);
ok:
    r = 1;
out:
    return r;
}
