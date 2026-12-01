/* Area m1, file 427: shove the player when facing it. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_mob.h"

typedef struct M1PlayerPos { uint8_t unk00[0x60]; float pos60[4]; } M1PlayerPos;
extern M1PlayerPos *g_playerObj;
extern uint8_t m1_stats41FEC0[];
extern float   m1_frameTime42C858, m1_frameRate42C85C, m1_fps42C964;
extern float   m1_pushK318BC8;
extern uint8_t m1_rumbleOn413142;
int    PlayerObj_GetState(void *p);
void   PlayerObj_Call1ADAF0(void *p, const float *d);   /* add d to the player's push */
__m128 sub_0010A140(M1Mob *o, const float *p);       /* regargs: o=ESI p=EAX; signed yaw in XMM0 */
float  sub_001A3F30(float v);                        /* fabsf */
void   r4e_VecSub4(float *d, const float *a, const float *b);
void   r4e_VecNormalize3(float *out, const float *in);
void   sub_001ADBA0(float *out, const float *in, float s);
void   a5b_ShockPlay(int pad, int strength);

/* 0x000F09E0: unless the player's state is 4 or 5, when the player is within 90 degrees of
   the mob's facing, push the player away along the flat direction from the player to the
   mob scaled by frame time * 0x318BC8; with rumble on, rumble once the push has lasted 6
   seconds' worth of frames (then restart the count), else count up. o arrives in EAX; the
   callees' register inputs are written as ordinary parameters. */
void m1_ShovePlayer0F09E0(M1Mob *o)
{
    M1MobState *s = (M1MobState *)sub_0001D960(o, 5);
    float d[4];
    int m = PlayerObj_GetState(m1_stats41FEC0);
    if (m == 4 || m == 5) return;
    if (!(1.5707964f >= sub_001A3F30(_mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos60))))) return;
    r4e_VecSub4(d, o->pos60, g_playerObj->pos60);
    r4e_VecNormalize3(d, d);
    sub_001ADBA0(d, d, m1_frameTime42C858 * m1_pushK318BC8);
    d[1] = 0.0f;
    PlayerObj_Call1ADAF0(m1_stats41FEC0, d);
    if (m1_rumbleOn413142) {
        if (m1_fps42C964 * s->rumble108 > 6.0f / m1_frameTime42C858) {
            a5b_ShockPlay(0, 10);
            s->rumble108 = 0.0f;
        } else {
            s->rumble108 += m1_frameRate42C85C;
        }
    }
}
