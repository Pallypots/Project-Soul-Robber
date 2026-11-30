/* Area m1, file 403: enemy hands over to the scene camera. Names inferred. */
#include "m1_enemy.h"
#include "m1_script.h"

/* 0x1023A0 takes k in ecx and t in xmm1; written as ordinary parameters. */
void sub_001023A0(int k, float t);
int  afc_NodeActive(M1Actor *o);
void afc_SetLaunch(M1Actor *o, float a, float b, float c, const void *tbl);
void m1_CamHold102310(void);
void afc_ChangeState(void *cam, M1Script *s, int k);
extern const uint8_t m1_launchTbl278DF0[];

/* 0x103A80: after less than 3.4 s held, clear the script's +0x1AC; run 0x1023A0 (1, 3.5);
   when the actor's node is active, launch it (1, -84, 23.5), hold the camera, switch the
   scripted camera's state (hangs without one) and mark the camera taken. */
void m1_CamHandover103A80(M1Actor *o, M1EnemyAi *e)
{
    if (3.4f > e->holdTime)
        m1_scr3F6130->timer = 0.0f;
    sub_001023A0(1, 3.5f);
    if (!afc_NodeActive(o))
        return;
    afc_SetLaunch(o, 1.0f, -84.0f, 23.5f, m1_launchTbl278DF0);
    m1_CamHold102310();
    if (!m1_scr3F6130->cam)
        for (;;);
    afc_ChangeState(m1_scr3F6130->cam, m1_scr3F6130, 1);
    m1_scr3F6130->camTaken = 1;
}
