/* Area m1, file 516: two-wave ambush script event. Names inferred. */
#include <stdint.h>

typedef struct M1Ev516 { uint8_t unk00[0xC]; float **pts0C; int32_t state10; uint32_t flags14; } M1Ev516;
typedef struct M1Pl516 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl516;

extern uint8_t  m1_stats41FEC0[];     /* 0x0041FEC0 */
extern M1Pl516 *abc_model;            /* 0x00420E98 */
extern float    m1_cueTimer3ED520;    /* 0x003ED520 */
extern float    a50_frameSeconds;     /* 0x0042C85C */
extern uint8_t  m1_farTbl2E0758[];    /* 0x002E0758 */

void  sub_000D2A50(void *pl, int mode);
void  sub_00048A00(int a, int b);
void  sub_000DE330(int a);
void  sub_001AD9F0(float *d, const float *a, const float *b);
float sub_001B27C0(const float *a, const float *b);
void *sub_000ED630(int kind, int a, const float *pos, const float *rot, int b);
void  sub_000EDF30(void *o, int a, int b);
void  sub_000EDF90(void *o);
void  sub_000DE6D0(int a, int b, int c);
int   sub_000EDAD0(int kind, int a);
void  sub_000252A0(int a, int b);
void  sub_00088EE0(const void *tbl, int count, const float *from, float *dst);   /* tbl=EAX */
void  sub_00088FB0(float *pos);

/* 0x89080: while flag 1 is set: state 0 locks the player, streams and cues music and
   spawns three kind-2 enemies at the event's points facing the player; 10 waits until
   they are gone, then a 2 s timer (15); 20 spawns three more at far points from table
   0x2E0758; 30 waits again and 35 times out; 40 unlocks the player and marks the event
   done (flag 2). Stack arg ev; calls 0x88EE0 with tbl=EAX. */
void m1_AmbushEvent89080(M1Ev516 *ev)
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float fwd[4] = { 0.0f, 0.0f, -1.0f, 1.0f };
    float d[4], pos[4];
    float *p;
    void *o;
    int n;
    if (!(ev->flags14 & 1)) return;
    switch (ev->state10) {
    case 0:
        sub_000D2A50(m1_stats41FEC0, 1);
        sub_00048A00(0, 1000);
        sub_000DE330(1);
        p = *ev->pts0C;
        n = 3;
        do {
            sub_001AD9F0(d, abc_model->pos60, p);
            rot[1] = sub_001B27C0(fwd, d);
            o = sub_000ED630(2, 0, p, rot, 10);
            if (o) {
                sub_000EDF30(o, 0, 1);
                sub_000EDF30(o, 1, 0);
                sub_000EDF90(o);
            }
            p += 9;
        } while (--n);
        sub_000DE6D0(0, 0, 1);
        ev->state10 = 10;
    case 10:
        if (sub_000EDAD0(2, -1) > 0) return;
        m1_cueTimer3ED520 = 2.0f;
        sub_000252A0(0, 0);
        ev->state10 = 15;
        return;
    case 15:
        if (0.0f > (m1_cueTimer3ED520 = m1_cueTimer3ED520 - a50_frameSeconds))
            ev->state10 = 20;
        return;
    case 20:
        sub_00088EE0(m1_farTbl2E0758, 0x1B, abc_model->pos60, pos);
        n = 3;
        do {
            sub_001AD9F0(d, abc_model->pos60, pos);
            rot[1] = sub_001B27C0(fwd, d);
            o = sub_000ED630(2, 0, pos, rot, 8);
            if (o) {
                sub_000EDF30(o, 0, 1);
                sub_000EDF30(o, 1, 0);
                sub_000EDF90(o);
            }
            sub_00088FB0(pos);
        } while (--n);
        sub_000DE6D0(0, 1, 1);
        ev->state10 = 30;
    case 30:
        if (sub_000EDAD0(2, -1) > 0) return;
        ev->state10 = 35;
        m1_cueTimer3ED520 = 2.0f;
        return;
    case 35:
        if (0.0f > (m1_cueTimer3ED520 = m1_cueTimer3ED520 - a50_frameSeconds))
            ev->state10 = 40;
        return;
    case 40:
        sub_000D2A50(m1_stats41FEC0, 0);
        ev->flags14 = (ev->flags14 & ~1u) | 2;
        ev->state10 = 0;
        return;
    }
}
