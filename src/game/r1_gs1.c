/* Area r1, /GS file 1: load an entry into a record slot (0x00053400). Names inferred. */
#include "r1.h"

void  r1c_PtPackPath(char *dst);
void  a5b_BuildDemoEfaPath(char *dst, int kind, int id);
void  sub_00052FD0(char *dst, int kind, int id);        /* regargs: dst=EAX */
void *sub_00037570(const char *path, int flags);
int   r4b_TexGetGroup(void);
void  r4b_TexSetGroup(int g);
int   r1j_ModelBindTextures(void *data);

/* 0x53400: return the record already holding (kind, id) with one more reference, or
   load it. Slot -1 picks the slot from the kind (1: slot 0, 10: slot 15, others: first
   free of slots 4..14). The slot decides how the file name is built (and may change the
   kind). The loaded data is bound in texture group kind + 0x2000 and stored in the record
   if binding succeeds. regargs: slot=ECX (written as a plain parameter). */
R1Ent20 *r1_EntLoad053400(int slot, int kind, int id)
{
    char path[0x80];
    R1Ent20 *r, *e;
    int32_t *u;
    void *d;
    int g;

    r = sub_000531C0(kind, id);
    if (r) {
        r->life++;
        return r;
    }
    if (slot == -1) {
        switch (kind) {
        case 1:  slot = 0;   break;
        case 9:
        case 11: slot = 4;   break;
        case 10: slot = 0xF; break;
        case 12:
        default: slot = 4;   break;
        }
    }
    if (slot == 4) {
        for (u = &r1_ents3E2550[4].used; u <= &r1_ents3E2550[14].used; u += 5, slot++)
            if (!*u)
                break;
        while (*(volatile int *)&slot > 14)
            ;
    }
    e = &r1_ents3E2550[slot];
    switch (*(volatile int *)&slot) {   /* no jump threading from the slot pick */
    case 2:
        r1c_PtPackPath(path);
        kind = 0;
        goto load;
    case 3:
        kind = -2;
        goto load;
    case 15:
        kind = 10;
        a5b_BuildDemoEfaPath(path, kind, id);
        goto load;
    case 16:
        kind = 0x12;
        a5b_BuildDemoEfaPath(path, kind, id);
        goto load;
    case 1:
        sub_00052FD0(path, kind, id);
        goto load;
    default:
        sub_00052EC0(&kind, kind, &id, id);
        sub_00052FD0(path, kind, id);
        break;
    }
load:
    {
        d = sub_00037570(path, 0x40);
        if (d) {
            g = r4b_TexGetGroup();
            r4b_TexSetGroup(kind + 0x2000);
            if (!r1j_ModelBindTextures(d)) {
                e->flags = 0;
                e->a = kind;
                e->b = id;
                e->used = (int32_t)d;
                e->life = 1;
            }
            r4b_TexSetGroup(g);
        }
    }
    return e;
}
