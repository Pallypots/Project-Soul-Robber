/* Area m1, file 395: thrower enemy releases its shot. Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy5.h"

void  sub_001AD940(float *m);                              /* identity */
void  sub_001AD8E0(float *d, const float *s, float a);     /* d = s rotated about Y by a */
void  m1_VecXform1AD9B0(float *d, const float *m, const float *v);
void  sub_0018E740(void *shot, const float *dir);
void  sub_00113190(M1Actor *o, M1EnemyAi *e, int k);

/* 0x13D3F0: throw the held shot forward: the direction (0,0,-1) is turned by the actor's
   yaw and handed to the shot, which moves to the first free released slot (1 or 2); then
   the AI is told (0x113190 with 0). Returns the slot used. The actor comes in EBX; written
   as an ordinary parameter. Hangs if nothing is held. */
int m1_E5Throw13D3F0(M1Actor *o, M1EnemyAi *e)
{
    float dir[4];
    float m[16];
    M1Enemy5State *s;
    int k;
    dir[0] = 0.0f;
    dir[1] = 0.0f;
    dir[2] = -1.0f;
    dir[3] = 1.0f;
    s = (M1Enemy5State *)e->st;
    if (!s->shot[0]) for (;;);
    sub_001AD940(m);
    sub_001AD8E0(m, m, o->yaw);
    m1_VecXform1AD9B0(dir, m, dir);
    dir[3] = 1.0f;
    sub_0018E740(s->shot[0], dir);
    k = (s->shot[1] != 0) + 1;
    s->shot[k] = s->shot[0];
    s->shot[0] = 0;
    sub_00113190(o, e, 0);
    return k;
}
