/* Area m1, file 717: add to a player stat with clamping (0x000D1E10). Names inferred. */
#include <stdint.h>

typedef struct M1Stats717 {
    uint8_t unk000[0xD5C];
    union {
        int32_t byId[1];        /* +0xD5C indexed by stat id (ids 4..11) */
        struct {
            int32_t unkD5C[2];
            int32_t hp;         /* +0xD64 id 0, max 30 */
            int32_t cur;        /* +0xD68 id 1, max = hp */
            int32_t unkD6C[2];
            int32_t items[1];   /* +0xD74 indexed by item id + 13 */
        } f;
    } u;
} M1Stats717;

extern M1Stats717 g_stats;
extern int32_t  g_statMaxTable[0x50];
extern uint32_t g_eventFlagBits[];
int sub_00171CD0(M1Stats717 *s);

/* 0x000D1E10: adds n to stat id of s, clamps it to [0, max] and returns
   it. 0 health (max 30), 1 current (max health), 2/3 none (0), 4..6 and
   8..11 counters (max 3), 12 money (max 99999); 7 and 13+ are items
   (index id-13; max from the table, item 0x17 has 10 per 0x00171CD0),
   and a gain also sets the item's seen bit. */
int m1_StatAddD1E10(M1Stats717 *s, int id, int n)
{
    int32_t *p;
    int v = 0, max = 0, k;
    volatile int vk;            /* read twice: keeps the signed /32 and %32 */

    switch (id) {
    case 0:
        v = s->u.f.hp;
        p = &s->u.f.hp;
        max = 30;
        break;
    case 1:
        v = s->u.f.cur;
        max = s->u.f.hp;
        p = &s->u.f.cur;
        break;
    case 2: case 3:
        p = 0;
        n = max;
        break;
    case 4: case 5: case 6: case 8: case 9: case 10: case 11:
        p = &s->u.byId[id];
        v = *p;
        max = 3;
        break;
    case 12:
        v = *(int32_t *)((uint8_t *)s + 0xDA4);
        p = (int32_t *)((uint8_t *)s + 0xDA4);
        max = 99999;
        break;
    default:
        p = &s->u.f.items[id];
        v = *p;
        k = id - 13;
        if (k < 0x50) {
            if (k == 0x17)
                max = sub_00171CD0(&g_stats) * 10;
            else
                max = g_statMaxTable[k];
        }
        if (n > 0) {
            vk = k;
            g_eventFlagBits[vk / 32] |= 1u << (vk % 32);
        }
        break;
    }
    v += n;
    if (v >= max)
        v = max;
    if (v <= 0)
        v = 0;
    if (p)
        *p = v;
    return v;
}
