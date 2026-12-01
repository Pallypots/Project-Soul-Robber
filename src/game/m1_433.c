/* Area m1, file 433: pickup and hit event handler. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_evself.h"

void  sub_000C61B0(M1EvSelf *s, M1Actor *o);                  /* lock on to a shot */
void  sub_000C4960(M1EvSelf *s, M1EvMsg *m, int k, int a, int b);   /* forward the event */
float sub_00171B40(M1EvSelf *s);                              /* power parameter */
void  sub_000CAE20(M1EvSelf *s, float add);                   /* add power */
void  r2d_PlayerGuardOn(M1EvSelf *s);
int   sub_000A8ED0(int n, const float *pos, int a, int b);    /* spawn pickups */
void  sub_000A8D10(M1Actor *o);
void  sub_000A9090(const float *pos, int a);
void  PlayerObj_D0030(M1EvSelf *s, int k);
int   sub_001C7EE1(void);                                     /* rand */

/* 0x000C64D0: handle message kinds: 5 locks on to a kind-5 object; 9 forwards the event and,
   for a marked object, adds 5% of the power parameter; 10/11 forward the event; 31 (unless the
   object is kind 6) breaks the object, dropping one pickup, or 1 in 256 a jackpot, or after
   more than one hit just breaks it (sparing kind 3 subkinds 1, 6, 11); 36 turns guard on when
   carrying nothing (unless the object is kind 6 or kind 4 subkind 5) or drops 1 pickup (1 in
   256: 100) at the object, then updates the carried-item display. */
void m1_ItemEvent0C64D0(M1EvSelf *s, M1Actor *o, M1EvMsg *m, int a4, int a5, int a6)
{
    int n;
    switch (m->kind) {
    case 5:
        if (o->kind == 5)
            sub_000C61B0(s, o);
        break;
    case 10:
    case 11:
        sub_000C4960(s, m, 1, a5, a6);
        break;
    case 9:
        sub_000C4960(s, m, 1, a5, a6);
        if (o->bodyFlags & 8)
            sub_000CAE20(s, sub_00171B40(s) * 0.05f);
        break;
    case 36:
        if (s->item1B8 == 0) {
            if (o->kind != 6 && !(o->kind == 4 && o->subKind == 5))
                r2d_PlayerGuardOn(s);
        } else {
            n = 1;
            if (sub_001C7EE1() % 256 == 0)
                n = 100;
            sub_000A8ED0(n, o->pos, a6, 0);
        }
        PlayerObj_D0030(s, s->item1B8 + 0x53);
        break;
    case 31:
        if (o->kind == 6) break;
        if (s->hitCountD4 <= 1) {
            if (sub_001C7EE1() % 256 != 0) {
                sub_000A8ED0(1, o->pos, a6, 0);
                sub_000A8D10(o);
            } else {
                sub_000A9090(o->pos, a6);
            }
            break;
        }
        if (o->kind == 3 && (o->subKind == 1 || o->subKind == 6 || o->subKind == 0xB))
            break;
        sub_000A8D10(o);
        break;
    }
}
