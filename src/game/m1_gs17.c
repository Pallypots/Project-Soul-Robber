/* Area m1, /GS file 17: sound-bank set loader (0x0005CEB0). Names inferred. */
#include <stdint.h>

typedef struct M1SeList { uint8_t unk00[0x0C]; int32_t count0C; } M1SeList;
typedef struct M1SeOwner {
    uint8_t   unk000[4];
    int32_t   kind04;            /* +0x004 */
    int32_t   set08;             /* +0x008 */
    uint8_t   unk00C[0x24];
    M1SeList *list30;            /* +0x030 */
    uint8_t   unk034[0x104];
    void     *table138;          /* +0x138 */
} M1SeOwner;

void *sub_00053AB0(int size, int a, int tag);         /* allocate */
void  sub_0003D860(void *t);
int32_t *sub_00083140(M1SeList *l, int i);
void  m1_SeBankPath5BF00(int32_t k, int32_t c, char *buf, int32_t s, int32_t mode);  /* regargs: k=EAX c=ECX buf=EDX s=ESI */
void *sub_00037570(const char *path, int flags);
uint8_t *sub_0005CC70(void *t, int32_t id);
void  sub_0005C380(void *slot, void *bank);
void *sub_00083120(M1SeList *l, int i);
int   sub_00082F70(void *e, void (*fn)(void));
void  sub_00082F20(void *p, void (*fn)(void));
void  sub_00082F40(void *e, void *p);
void  sub_0005C2E0(void);

/* 0x0005CEB0: load the sound banks of every entry in o's list into its bank
   table (created on first use), then give each entry that accepts the 0x5C2E0
   handler a 16-byte record from one block allocated for the whole list. */
#pragma optimize("s", on)
int m1_SeLoadBanks5CEB0(M1SeOwner *o)
{
    char path[256];
    int32_t *e;
    void *bank;
    uint8_t *slot;
    uint8_t *rec;
    void *it;
    int i;

    if (o) {
        if (!o->table138) {
            o->table138 = sub_00053AB0(0x10, 0, 0x3DF);
            sub_0003D860(o->table138);
        }
        if (o->list30) {
            for (i = 0; i < o->list30->count0C; i++) {
                e = sub_00083140(o->list30, i);
                if (!e)
                    continue;
                m1_SeBankPath5BF00(o->kind04, *e, path, o->set08, 0);
                bank = sub_00037570(path, 0x40);
                if (!bank)
                    continue;
                slot = sub_0005CC70(o->table138, *e);
                if (slot)
                    sub_0005C380(slot + 0x20, bank);
            }
            rec = 0;
            for (i = 0; i < o->list30->count0C; i++) {
                it = sub_00083120(o->list30, i);
                if (!it || !sub_00082F70(it, sub_0005C2E0))
                    continue;
                if (!rec)
                    rec = sub_00053AB0(o->list30->count0C << 4, 0, 0x3F9);
                sub_00082F20(rec, sub_0005C2E0);
                sub_00082F40(it, rec);
                rec += 0x10;
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
