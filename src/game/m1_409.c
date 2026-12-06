/* Area m1, file 409: signed angle from an actor's facing to the player. Names inferred. */
#include "m1_enemy.h"

void  sub_001AD7E0(float *d, const float *s);       /* normalise */
float m1_Acosf1A3F20(float x);

/* 0x183C40: the signed angle (wrapped to +-pi) the actor must turn to face the player: the
   flat direction from the player to the actor, normalised, gives the heading by acos of z
   (negated when x is not positive), minus the actor's yaw. Hangs on a null actor. The actor
   comes in ESI and the result goes back in XMM0; written as an ordinary function. */
float m1_AngleToPlayer183C40(M1Actor *o)
{
    float d[4];
    float a;
    if (!o)
        for (;;);
    d[0] = o->pos[0] - g_playerObj->pos[0];
    d[1] = 0.0f;
    d[2] = o->pos[2] - g_playerObj->pos[2];
    d[3] = 1.0f;
    sub_001AD7E0(d, d);
    if (d[2] > 1.0f)
        d[2] = 1.0f;
    else if (-1.0f > d[2])
        d[2] = -1.0f;
    if (d[0] > 0.0f)
        a = m1_Acosf1A3F20(d[2]);
    else
        a = -m1_Acosf1A3F20(d[2]);
    a -= o->yaw;
    while (a > 3.1415927f)
        a -= 6.2831855f;
    while (-3.1415927f > a)
        a += 6.2831855f;
    return a;
}

/* 0x10A140: as 0x183C40 but toward the point p: the signed angle (wrapped to
   +-pi) the actor must turn to face p. Hangs on a null actor. The actor comes
   in ESI, p in EAX and the result goes back in XMM0; written as an ordinary
   function. */
float m1_AngleToPoint10A140(M1Actor *o, const float *p)
{
    float d[4];
    float a;
    if (!o)
        for (;;);
    d[0] = o->pos[0] - p[0];
    d[1] = 0.0f;
    d[2] = o->pos[2] - p[2];
    d[3] = 1.0f;
    sub_001AD7E0(d, d);
    if (d[2] > 1.0f)
        d[2] = 1.0f;
    else if (-1.0f > d[2])
        d[2] = -1.0f;
    if (d[0] > 0.0f)
        a = m1_Acosf1A3F20(d[2]);
    else
        a = -m1_Acosf1A3F20(d[2]);
    a -= o->yaw;
    while (a > 3.1415927f)
        a -= 6.2831855f;
    while (-3.1415927f > a)
        a += 6.2831855f;
    return a;
}
