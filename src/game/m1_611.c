/* Area m1, file 611: give or animate the player from a command (0x000EB3A0). Names inferred. */
#include <stdint.h>

typedef struct M1Ctx611 {
    uint8_t unk000[0x51C];
    int32_t alt51C;            /* +0x51C set: use idC, clear: id10 */
} M1Ctx611;

typedef struct M1Cmd611 {
    uint8_t unk00[0xC];
    int32_t idC;
    int32_t id10;
} M1Cmd611;

extern uint8_t *g_playerObj;                     /* 0x00420E98 */
extern int32_t  m1_plKind420DB4;                 /* 0x00420DB4 */
extern uint8_t  m1_stats41FEC0[];                /* 0x0041FEC0 player stats */
void sub_000CF490(void *p, int a);
void sub_000CF490b(void *p, int a);              /* alias: keeps the two branches apart */
void sub_000D0200(void *p, int a, int b);
void sub_000D0200b(void *p, int a, int b);       /* alias */

/* 0x000EB3A0: with c's alt flag use the command's idC, else id10; if the
   player object is of the current player kind set that animation,
   otherwise give it through 0x000D0200. */
void m1_PlCmdEB3A0(M1Ctx611 *c, M1Cmd611 *m)
{
    if (c == 0 || m == 0)
        return;
    if (c->alt51C == 0) {
        if (*(int32_t *)(g_playerObj + 0x30) == m1_plKind420DB4) {
            sub_000CF490b(m1_stats41FEC0, m->id10);
            return;
        }
        sub_000D0200b(m1_stats41FEC0, 1, m->id10);
        return;
    }
    if (*(int32_t *)(g_playerObj + 0x30) == m1_plKind420DB4) {
        sub_000CF490(m1_stats41FEC0, m->idC);
        return;
    }
    sub_000D0200(m1_stats41FEC0, 1, m->idC);
}
