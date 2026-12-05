/* Area m1, file 468: face an object. Names inferred. */
#include <xmmintrin.h>
#include "m1_enemy.h"
#include "m1_mover.h"

extern float m1_dirYaw278428[];      /* yaw for each facing index */
extern float m1_yawBias318BCC;
extern uint8_t m1_snd3E1270[];
int   sub_000EF810(M1Actor *o);      /* regargs: o=EAX; facing index, < 0 = none */
void  sub_000A4270(int k, float *out);
void  sub_0001D960(M1Actor *o, int k);
int   sub_000E3380(void);
void  sub_00019000(void *snd, int k);
void  sub_000BCA50(int k);

/* 0xF0C80: stop mover m and turn it toward object o: its target yaw is o's facing index
   yaw plus the bias and the camera offset (or o's own yaw when o has no facing index).
   Unless the game is in mode 4 or 5, play the turn sound. Hangs on a null mover. */
void m1_FaceObject0F0C80(M1Actor *o, M1Mover *m) {
    float cam;
    int k;
    if (!m)
        for (;;);
    m->vel[0] = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameRate42C85C), _mm_setzero_ps()));
    m->vel[1] = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameRate42C85C), _mm_setzero_ps()));
    m->vel[2] = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameRate42C85C), _mm_setzero_ps()));
    m->vel[3] = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameRate42C85C), _mm_setzero_ps()));
    m->turnState = 0;
    m->targetYaw = 0.0f;
    k = sub_000EF810(o);
    if (k >= 0) {
        sub_000A4270(0, &cam);
        m->targetYaw = m1_dirYaw278428[k] + m1_yawBias318BCC + cam;
    } else {
        m->targetYaw = o->yaw;
    }
    m->yaw = o->yaw;
    sub_0001D960(o, 5);
    k = sub_000E3380();
    if (k != 4 && k != 5) {
        sub_00019000(m1_snd3E1270, 1);
        sub_000BCA50(3);
    }
}
