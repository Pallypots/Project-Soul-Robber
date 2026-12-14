/* Area af0, group 4: suspend script thread lists (0x000E03E0). Names inferred. */
#include "adc.h"

typedef struct Af0ListW2 { int32_t worldA, worldB; int32_t ids[0x40]; } Af0ListW2;   /* 0x108 bytes */
typedef struct Af0ListW1 { int32_t worldA; int32_t ids[0x40]; } Af0ListW1;           /* 0x104 bytes */
extern Af0ListW2 af0_lists30DB20[];   /* worldA -1 ends */
extern int32_t   af0_ids31224C[];     /* room 1 list */
extern Af0ListW1 af0_lists312450[];
extern Af0ListW2 af0_lists312C70[];
extern int32_t   m1_worldA41316C, m1_worldB413170, m1_roomCur413164;

/* 0x000E03E0: pick a thread id list by kind (0: per world pair, 1: room 1
   only, 2: per world, 3: second per-world-pair table; the last matching
   entry wins) and set flag bit 0 of every listed script thread. Ids end
   at -1. Called from script op 0xE03E0 (af0_1.c). */
void af0_ThreadsHoldE03E0(int kind)
{
    int32_t *list = 0;
    Af0ListW2 *e;
    Af0ListW1 *w;
    int32_t a, b, next;

    switch (kind) {
    case 0:
        a = m1_worldA41316C;
        b = m1_worldB413170;
        if (af0_lists30DB20[0].worldA == -1)
            return;
        for (e = af0_lists30DB20; e->worldA != -1; e++)
            if (e->worldA == a && e->worldB == b)
                list = e->ids;
        break;
    case 1:
        if (m1_roomCur413164 != 1)
            return;
        list = af0_ids31224C;
        goto mark;
    case 2:
        a = m1_worldA41316C;
        if (af0_lists312450[0].worldA == -1)
            return;
        for (w = af0_lists312450; w->worldA != -1; w++)
            if (w->worldA == a)
                list = w->ids;
        break;
    case 3:
        a = m1_worldA41316C;
        b = m1_worldB413170;
        if (af0_lists312C70[0].worldA == -1)
            return;
        for (e = af0_lists312C70; e->worldA != -1; e++)
            if (e->worldA == a && e->worldB == b)
                list = e->ids;
        break;
    default:
        return;
    }
    if (list == 0)
        return;
mark:
    if (*list == -1)
        return;
    do {
        next = list[1];
        *(uint8_t *)&adc_threads[*list].flags |= 1;
        list++;
    } while (next != -1);
}
