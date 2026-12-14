/* Area m1, /GS file 23: load an effect sound into its owner's table (0x00036860). Names inferred. */
#include <stdint.h>

typedef struct M1FxOwn23 { uint8_t unk000[0x12C]; void *tab12C; } M1FxOwn23;
int   m1_FxSndPath033F30(int mode, char *buf, int kind, int sub, int x);  /* regargs: mode=EAX buf=ECX kind=EBX */
void *sub_00053630(const char *name, void *a, int b);
char *sub_000363F0(void *table, int key);
void  sub_000358C0(void *slot, void *res);

/* 0x36860: build the effect sound path for (kind, sub, x), load the file and,
   when the owner's table has (or adds) entry x, attach the loaded data to it. */
void m1_FxSndLoad036860(M1FxOwn23 *o, int kind, int sub, int x)
{
    char path[0x80];
    void *res;
    char *slot;

    m1_FxSndPath033F30(0, path, kind, sub, x);
    res = sub_00053630(path, 0, 0);
    if (res == 0)
        return;
    slot = sub_000363F0(o->tab12C, x);
    if (slot)
        sub_000358C0(slot + 0x14, res);
}
