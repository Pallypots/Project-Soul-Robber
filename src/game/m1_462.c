/* Area m1, file 462: helper intro steps (0x000FD210). Names inferred. */
#include <stdint.h>
#include "m1_trio.h"

typedef struct M1IntroCue {
    uint8_t  unk00[0x0C];
    uint32_t flags0C;                 /* +0x0C */
    uint8_t  unk10[0x68 - 0x10];
    float    time68;                  /* +0x68 */
} M1IntroCue;
typedef struct M1IntroScene { uint8_t unk000[0x408]; int32_t started408; } M1IntroScene;

extern M1TrioHelper *m1_helper3F611C;            /* 0x003F611C */
extern uint8_t m1_snd3E1270[];                   /* 0x003E1270 */
M1Trio *sub_00100110(void);
M1Trio *sub_000FE3D0(void);
void  sub_000253D0(int kind, int amount);
void  sub_00185540(M1TrioModel *m);
void  m1_IntroStats0F7CF0(void);
void  m1_IntroCam0FC710(int v);
void  r1b_RecHideAll(M1IntroCue *c);
M1IntroScene *sub_000E0770(void);
void  sub_000E5070(M1IntroScene *s);
void  sub_00019000(void *snd, int v);
void  m1_ListAdd0192B0(void *snd, int v);
void  m1_IntroGo0F8170(void);
int   afc_NodeActive(M1IntroCue *c);
void  sub_000F3D10(M1TrioModel *m, M1TrioHelper *h, int v);
void  aab_Hide1D700(M1IntroCue *c);
void  sub_000F3B70(M1IntroCue *c, int v);

/* 0x000FD210: helper intro steps driven by cue c's time: past 0 drop the second helper's
   hold and clear stat 0; past 0.6 copy the first helper's life and power to stats 6 and 5
   (stat 4 cleared) and refresh; past 1.3 move the camera and hide the cue; past 1.649
   start the scene, the music and the helpers; then, once the cue is done, play the
   helper's clip 1 and retire the cue. */
void m1_HelperIntro0FD210(M1IntroCue *c)
{
    M1TrioHelper *h = m1_helper3F611C;
    int32_t *st = &h->step94;
    M1Trio *p;
    M1IntroScene *s;
    switch (*st) {
    case 0:
        if (!(c->time68 > 0.0f))
            return;
        p = sub_00100110();
        sub_000253D0(0, 0);
        if (p->hold1C0) {
            sub_00185540(p->model8C);
            p->hold1C0 = 0;
        }
        (*st)++;
        return;
    case 1:
        if (!(c->time68 > 0.6f))
            return;
        p = sub_000FE3D0();
        sub_000253D0(5, (int)p->power58);
        sub_000253D0(6, (int)p->life54);
        sub_000253D0(4, 0);
        m1_IntroStats0F7CF0();
        (*st)++;
        return;
    case 2:
        if (!(c->time68 > 1.3f))
            return;
        m1_IntroCam0FC710(3);
        r1b_RecHideAll(c);
        (*st)++;
        return;
    case 3:
        if (!(c->time68 > 1.64900005f))
            return;
        s = sub_000E0770();
        s->started408 = 1;
        sub_000E5070(s);
        sub_00019000(m1_snd3E1270, 1);
        m1_ListAdd0192B0(m1_snd3E1270, 0);
        m1_IntroGo0F8170();
        h->busyE8 = 1;
        (*st)++;
        return;
    case 4:
        if (!afc_NodeActive(c))
            return;
        sub_000F3D10(m1_helper3F611C->model8C, m1_helper3F611C, 1);
        aab_Hide1D700(c);
        sub_000F3B70(c, 5);
        c->flags0C &= ~0xe0;
        return;
    }
}
