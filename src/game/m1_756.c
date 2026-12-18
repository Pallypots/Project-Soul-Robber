/* Area m1, file 756: throw aim check (0x00103B20). Names inferred. */
#include <stdint.h>

typedef struct M1Scr756 {
    uint8_t  unk000[0x8C];
    void    *obj08C;            /* +0x08C */
    uint8_t  unk090[0x1A8 - 0x90];
    int16_t  aim1A8;            /* +0x1A8 */
    uint8_t  unk1AA[2];
    float    t1AC;              /* +0x1AC */
    uint8_t  unk1B0[0x1C0 - 0x1B0];
    int32_t  i1C0;              /* +0x1C0 */
    uint8_t  unk1C4[0x1CC - 0x1C4];
    int32_t  side1CC;           /* +0x1CC */
} M1Scr756;
typedef struct M1Msg756 { uint8_t unk00[0x6C]; int32_t kind6C; } M1Msg756;

extern M1Scr756 *m1_scr3F6130;
extern uint8_t  *g_playerObj;
extern float     m1_pt3194C8[];

float sub_000F7720(void *a, const float *target);           /* angle to target */
void  sub_00102560(void);
int   sub_00102660(void);
void  b10_ScrApply(int a);
void  b10_ScrSend(int a);
void  b10_ScrSendb(int a);                 /* same 0x00101280; own name stops cl merging the calls */
void  sub_000F3D10(void *o, void *from, int state);

/* 0x00103B20: with message kind 10, aims at the fixed point: within
   +-32 degrees it sends aim 4, else it changes state 5 on the script's
   object; otherwise, if 0x00102660 allows it, aims at the player: within
   +-35 degrees aim 4, else left (1) or right (2). Clears +0x1AC after
   an aim. */
void m1_ThrowAim103B20(void *a, M1Msg756 *m)
{
    M1Scr756 *s = m1_scr3F6130;
    float d, d2;
    void *p;

    d = sub_000F7720(a, (float *)(g_playerObj + 0x60));
    if (m->kind6C == 10) {
        d2 = sub_000F7720(a, m1_pt3194C8);
        if (0.5585054f > d2 && d2 > -0.5585054f) {
            sub_00102560();
            s->aim1A8 = 2;
            b10_ScrSendb(4);
        } else {
            p = m1_scr3F6130->obj08C;
            if (p == 0)
                for (;;) ;
            sub_000F3D10(p, m1_scr3F6130, 5);
            m1_scr3F6130->i1C0 = 0;
            return;
        }
    } else {
        if (!sub_00102660()) {
            b10_ScrApply(1);
            return;
        }
        if (0.6108652f > d && d > -0.6108652f) {
            s->aim1A8 = 2;
            b10_ScrSendb(4);
        } else {
            s->aim1A8 = 0;
            if (d > 0.0f) {
                b10_ScrSend(1);
                s->side1CC = 0;
            } else {
                b10_ScrSend(2);
                s->side1CC = 1;
            }
        }
    }
    s->t1AC = 0.0f;
}
