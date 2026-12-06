/* Area m1, /GS file 18: sound-bank selection loader (0x0005CD00). Names inferred.
   Twin of 0x5CEB0 (m1_gs17.c), driven by a .sel file instead of the owner's list. */
#include <stdint.h>

typedef struct M1SeList18 { uint8_t unk00[0x0C]; int32_t count0C; } M1SeList18;
typedef struct M1SeTable18 { uint8_t unk00[0x0C]; void *name0C; } M1SeTable18;
typedef struct M1SeOwner18 {
    uint8_t      unk000[0x30];
    M1SeList18  *list30;          /* +0x030 */
    uint8_t      unk034[0x104];
    M1SeTable18 *table138;        /* +0x138 */
} M1SeOwner18;
typedef struct M1SeSel18 { uint8_t unk00[8]; int32_t count08; uint8_t unk0C[4]; int32_t ids10[1]; } M1SeSel18;

extern const char m1_seTableName26CC88[];   /* 0x0026CC88 */
void *sub_00053AB0(int size, int a, int tag);         /* allocate */
void  sub_0003D860(void *t);
void *sub_00053BC0(const char *name, int tag);
void  sub_00053BE0(void);
int   m1_SeBankPath05C000(int kind, char *buf, int sub, int common);   /* regargs: kind=EAX buf=ECX sub=EDX */
void  m1_SeBankPath5BF00(int32_t k, int32_t c, char *buf, int32_t s, int32_t mode);  /* regargs: k=EAX c=ECX buf=EDX s=ESI */
void *sub_00037570(const char *path, int flags);
uint8_t *sub_0005CC70(void *t, int32_t id);
void  sub_0005C380(void *slot, void *bank);
void *sub_00083140(M1SeList18 *l, int i);
int   sub_00082F70(void *e, void (*fn)(void));
void  sub_00082F20(void *p, void (*fn)(void));
void  sub_00082F40(void *e, void *p);
void  sub_0005C2E0(void);

/* 0x0005CD00: create o's bank table on first use, name it, read the .sel file
   of (kind, sub) and load each listed sound bank into its table slot, then give
   each list entry a 16-byte record (from one block) unless it already carries
   the 0x5C2E0 handler. */
int m1_SeLoadSel5CD00(M1SeOwner18 *o, int kind, int sub)
{
    char path[256];
    M1SeSel18 *sel;
    void *bank;
    uint8_t *slot;
    uint8_t *rec;
    void *it;
    int n;
    int i;

    if (o) {
        if (!o->table138) {
            o->table138 = sub_00053AB0(0x10, 0, 0x395);
            sub_0003D860(o->table138);
        }
        o->table138->name0C = sub_00053BC0(m1_seTableName26CC88, 0x399);
        m1_SeBankPath05C000(kind, path, sub, 0);
        sel = sub_00037570(path, 0x40);
        if (sel) {
            n = sel->count08;
            for (i = 0; i < n; i++) {
                m1_SeBankPath5BF00(kind, sel->ids10[i], path, sub, 0);
                bank = sub_00037570(path, 0x40);
                if (!bank)
                    continue;
                slot = sub_0005CC70(o->table138, sel->ids10[i]);
                if (slot)
                    sub_0005C380(slot + 0x20, bank);
            }
        }
        if (o->list30) {
            rec = sub_00053AB0(o->list30->count0C << 4, 0, 0x3B6);
            for (i = 0; i < o->list30->count0C; i++) {
                it = sub_00083140(o->list30, i);
                sub_00082F20(rec, sub_0005C2E0);
                if (it && !sub_00082F70(it, sub_0005C2E0)) {
                    sub_00082F20(rec, sub_0005C2E0);
                    sub_00082F40(it, rec);
                }
                rec += 0x10;
            }
        }
        sub_00053BE0();
    }
    return 0;
}
