/* Area m2, file gs3: light-set file parser (0x000902A0, compiled with /GS). Names inferred. */
#include <stdint.h>
#include <string.h>
#include "r6e.h"

/* one chunk header as read by 0x90100 */
typedef struct M2Chunk3 {
    char    name[0x100];         /* +0x000 */
    uint8_t head100;             /* +0x100 header bytes */
    uint8_t body101;             /* +0x101 body bytes */
    uint8_t unk102[2];
    int32_t kind104;             /* +0x104 0 select, 1 add, 3 end */
} M2Chunk3;

extern const int32_t m2_hashTbl270730[];   /* 0x00270730 per-character hash values */
extern const char *m2_setNames2707E0[4];   /* 0x002707E0 */
uint8_t *r6b_LookupSelect(const char *path, uint32_t *len);
void     sub_00090100(const uint8_t *p, M2Chunk3 *c);     /* regargs: p=EAX */
uint8_t *sub_0008FFE0(R6eArr *a, const void *key);
void     r6e_ArrPush(R6eArr *a, const void *rec);

/* 0x000902A0: read the chunks of file path: a kind-0 chunk names which of the
   four sets in tbl later chunks go to; a kind-1 chunk hashes its name and adds
   the hash to that set unless already there; kind 3 ends the file. */
void sub_000902A0(R6eArr *tbl, const char *path)
{
    M2Chunk3 c;
    uint32_t len;
    uint32_t h;
    uint8_t *p, *end;
    const char *s;
    R6eArr *a;
    int sel = 0;
    int i;

    p = r6b_LookupSelect(path, &len);
    if (!p)
        return;
    end = p + len;
    for (; p != end; p += c.head100 + c.body101) {
        sub_00090100(p, &c);
        switch (c.kind104) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (strcmp(c.name, m2_setNames2707E0[i]) == 0) {
                    sel = i;
                    break;
                }
            }
            break;
        case 1:
            h = 0;
            for (s = c.name; *s; s++)
                h = (h << 4) + m2_hashTbl270730[*s];
            if (h) {
                a = &tbl[sel];
                if (sub_0008FFE0(a, &h) == a->data + a->count * a->stride)
                    r6e_ArrPush(a, &h);
            }
            break;
        case 3:
            return;
        }
    }
}
