/* Area r6e, /GS file 1: per-item effect file loader (0x0008E240). Names inferred. */
#include <stdint.h>

typedef struct R6eFxSlot { uint8_t unk00[0x34]; union { uint32_t w; uint8_t b[4]; } f34; uint8_t unk38[0x28]; } R6eFxSlot;  /* 0x60 */
typedef struct R6eFxSet { uint8_t unk00[0x1C]; int32_t count1C; uint8_t unk20[0x48]; R6eFxSlot *volatile slots68; } R6eFxSet;
typedef struct R6eFxCh { uint8_t unk00[4]; int32_t f4, f8; uint8_t unk0C[0x120]; void *set12C; } R6eFxCh;
typedef struct R6eFxId { uint8_t unk00[4]; int32_t f4; } R6eFxId;

extern const char r6e_fmtEfs270244[];          /* "%s/dt%02x/dt%02x%02x%02x%03x%02x.efs" */
void  a80_PrintId(R6eFxId *b, char *out);
int   sub_0007E070(char *dst, int n, const char *fmt, ...);
void  sub_00053710(int heap);                  /* push heap */
void  sub_00033B30(R6eFxCh *ch);
void  r1c_ObjAttach(R6eFxCh *ch, int i, const char *path);
R6eFxSet *sub_00033DC0(void *set, int i);
void  sub_00053740(void);                      /* pop heap */

/* 0x0008E240: build the path of item i's effect file from b's id and the
   channel numbers, load it into channel ch on heap 4, then clear byte 2 and set
   bits 0xA0000 of +0x34 in every slot of the item's effect set.  Returns 0.
   regargs: i=ECX b=EDX (ch a on the stack). */
int sub_0008E240(R6eFxCh *ch, int a, int i, R6eFxId *b)
{
    char id[64];
    char path[256];
    int x = ch->f4;
    int y = ch->f8;
    R6eFxSet *s;
    int k;
    uint32_t *volatile f;

    a80_PrintId(b, id);
    sub_0007E070(path, 0x3F, r6e_fmtEfs270244, id, b->f4, b->f4, i, x, y, a);
    sub_00053710(4);
    sub_00033B30(ch);
    r1c_ObjAttach(ch, i, path);
    s = sub_00033DC0(ch->set12C, i);
    sub_00053740();
    if (s && s->count1C > 0) {
        for (k = 0; k < s->count1C; k++) {
            f = &s->slots68[k].f34.w;
            ((uint8_t *)f)[2] = 0;
            f = &s->slots68[k].f34.w;
            *f |= 0xA0000;
        }
    }
    return 0;
}
