/* Area m1, file 722: arena spin slow-down (0x00182D20). Names inferred. */
#include <stdint.h>

typedef struct M1Cam722 { uint8_t unk000[0x128]; int32_t snd128; } M1Cam722;

extern int32_t  m1_spinDir3FE378;
extern float    m1_spinAng3FE380;
extern float    m1_spinSpd3FE384;
extern int32_t  m1_spinRev3FE388;
extern float    m1_spinTA27A994[3];
extern float    m1_spinTB27A9A0[3];
extern uint32_t m1_level413178;
extern float    m1_frameTime42C858;

M1Cam722 *m1_CamSync0F3F80(void);
void  m1_AngWrap0F5ED0(float *a);
int   m1_CamMode0F40B0(void);
void  m1_SndStop048250(int h);
void  m1_LinkAnim181CE0(int i, int a);
int   m1_AiGoto113040(void *o, void *e, int st);

/* 0x00182D20: spin the arena and brake toward a stop (1% of the level's
   top speed a frame); once stopped, stop the spin sound and go to state
   6, or with camera mode 2 reset the four links (anim 5) and go to 0. */
void m1_ArenaStop182D20(void *o, void *e)
{
    M1Cam722 *c = m1_CamSync0F3F80();
    uint32_t n;
    float t, sp, s;
    int i, stop;

    m1_spinAng3FE380 = m1_spinAng3FE380 + m1_spinSpd3FE384;
    m1_AngWrap0F5ED0(&m1_spinAng3FE380);
    n = m1_level413178;
    if (n > 2)
        n = 2;
    t = m1_spinDir3FE378 == 0 ? m1_spinTA27A994[n] : m1_spinTB27A9A0[n];
    sp = 3.14159274f / (t / m1_frameTime42C858) * 0.00999999978f;
    s = m1_spinSpd3FE384;
    if (m1_spinRev3FE388 == 0) {
        s = s - sp;
        stop = 0.0f > s;
    } else {
        s = s + sp;
        stop = s > 0.0f;
    }
    m1_spinSpd3FE384 = s;
    if (!stop)
        return;
    m1_spinSpd3FE384 = 0.0f;
    if (c->snd128 != -1) {
        m1_SndStop048250(c->snd128);
        c->snd128 = -1;
    }
    if (m1_CamMode0F40B0() != 2) {
        m1_AiGoto113040(o, e, 6);
        return;
    }
    for (i = 0; i < 4; i++)
        m1_LinkAnim181CE0(i, 5);
    m1_AiGoto113040(o, e, 0);
}
