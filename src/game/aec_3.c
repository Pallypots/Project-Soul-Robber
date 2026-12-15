/* Area aec, file 3: character type loaded check (0x000EE1B0). Names inferred. */
#include <stdint.h>

typedef struct AecCType3 {      /* 0x2C-byte character type row */
    int32_t kind00;             /* -1 ends the table */
    int32_t parts04;            /* number of parts */
    uint8_t unk08[0x2C - 8];
} AecCType3;
typedef struct AecKey3 { uint8_t unk00[4]; int32_t kind04; int32_t part08; } AecKey3;
typedef struct AecNode3 { struct AecNode3 *next00; uint8_t unk04[8]; AecKey3 *key0C; } AecNode3;

extern AecCType3 m3_charTypes278248[];
extern AecNode3 *aec_list3F5DC4;
void *r1d_NodeForKey(int kind, int part);

/* 0x000EE1B0: 1 when every part of character type kind is loaded (no
   pending node in 0x003F5DC4 and none found by 0x00034AF0), else 0.
   The first row's kind (2) is known at compile time, as the original
   compiler folded it. */
int aec_CTypeReady0EE1B0(int kind)
{
    AecCType3 * volatile vt = m3_charTypes278248;   /* keeps the walk pointer at the row start */
    AecCType3 *t = vt, *r;
    AecNode3 *n;
    int i = 0, k = 2, j;

    while (k != kind) {
        k = t[1].kind00;
        t++;
        i++;
        if (k < 0)
            break;
    }
    r = &m3_charTypes278248[i];
    if (!r)
        return 0;
    for (j = 0; j < r->parts04; j++) {
        if (kind >= 0 && j >= 0) {
            for (n = aec_list3F5DC4; n; n = n->next00)
                if (n->key0C->kind04 == kind && n->key0C->part08 == j)
                    return 0;
        }
        if (r1d_NodeForKey(kind, j))
            return 0;
    }
    return 1;
}
