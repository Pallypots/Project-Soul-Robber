/* Area m1, file 751: player spin action (0xC3730). Names inferred; register-argument
   callees are written as ordinary C calls per docs/verification.md. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_player.h"

typedef struct M1PlBody { uint8_t unk00[0x60]; float pos[4]; } M1PlBody;
typedef struct M1Held751 { uint8_t unk00[0x10]; uint32_t flags10; } M1Held751;

extern float m1_frameTime42C858;
extern void *m1_scene2_42C8EC;
float sub_000CD050(M1Player *o);
void  sub_000F5D40(float *d, const float *s);
void  m1_StickClearCCC50(M1Player *o, int k);
void  m1_ClearWordsC44E0(M1Player *o);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_SendActionC2AA0(int k, M1Player *o, int a);        /* regargs k=EAX o=ECX */
void  sub_000CFF90(M1Player *o, int k, float t);
void  sub_000193C0(void);
void  sub_00019370(int k, float t);
void  sub_000D5620(int k);
int   m1_ActReady0CF070(M1Player *o);
void  sub_000CA0E0(int k);
void  sub_000C7D90(M1Player *o);
void  m1_FxOnHeld0BD670(M1Player *o, int kind);             /* regargs o=EBX kind=EDI */
int   sub_000C9CE0(M1Player *o);
int   m1_PadKeyCCD60(int a, int b, int c);
void  sub_00082A30(float *d, const float *rot, const float *s);
void  sub_001ADBA0(float *d, const float *s, float k);
void  m1_FeedLimitsCAB30(M1Player *o, float k);
void  sub_000CB990(M1Player *o, float t);
void  m1_ShootAt0C5F80(M1Player *o, void *h, int k);
void  sub_000CA400(M1Player *o);
void  m1_SceneCam0D45B0(void *c, int a, int b, float t);
int   m1_PlayerRestart0CD750(M1Player *o);
void  m1_PlayerReset0C03E0(void);                           /* regargs o=ESI */
void  m1_CounterBump0CD970(M1Player *o, int k);

#define M1_PI751N _mm_cvtss_f32(_mm_set_ss(-3.14159274f))   /* keeps the wrap test in SSE */

/* 0xC3730: the spin action. 0 starts it (sounds, animation 0x12, camera shake on mode
   1); 1 waits until ready, then spins (rate by frame time, reversed for action 0x2A);
   2 spins: each second a stick push adds speed (up to 50) unless the input stops
   (state 0x18), a pad stop or a held object's flag ends it (state 8 after a 4-frame
   pause), the angle wraps at +-pi with a whoosh, the wrong-way input drops to state
   0x10, and the body tilts by the angle; 8 throws or drops the held object after 12
   frames; 9 recovers; 10 resets after 4; 16/24 end the turn; 17/25 restore the camera. */
void m1_Spin0C3730(M1Player *o) {
    float a, b, x;
    float tilt[4] = { 0.0f, 0.0f, -1.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float zero[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int r;

    a = sub_000CD050(o);
    sub_000F5D40(o->vel110, zero);
    switch (o->phase) {
    case 0:
        o->stateFlags = (o->stateFlags & 0xEFFFFFFF) | 0x20000000;
        o->animReq = o->action - 0xD;
        o->phaseTimeC = 1.0f;
        m1_StickClearCCC50(o, 0);
        m1_ClearWordsC44E0(o);
        sub_000494D0(0x23, o->body->pos, 0);
        m1_SendActionC2AA0(0x12, o, 0);
        sub_000CFF90(o, 1, 32.0f);
        sub_000494D0(0x83, o->body->pos, 0);
        sub_000193C0();
        if (o->mode == 1)
            sub_00019370(3, 30.0f);
        sub_000D5620(1);
        o->phase++;
        break;
    case 1:
        if (!m1_ActReady0CF070(o))
            break;
        o->animReq = 0x1F;
        o->phaseTime = 0.0f;
        sub_000494D0(0x23, o->body->pos, 0);
        x = m1_frameTime42C858 * 0.157079637f;
        o->spinRate = x;
        if (o->action == 0x2A)
            o->spinRate = x * -1.0f;
        m1_SendActionC2AA0(0x13, o, 0);
        sub_000CA0E0(1);
        sub_000C7D90(o);
        o->spinBoost = 0;
        o->phase++;
        break;
    case 2:
        sub_000193C0();
        if (o->mode == 1)
            sub_00019370(2, 1.0f);
        o->fxKind = 2;
        m1_FxOnHeld0BD670(o, 9);
        r = sub_000C9CE0(o);
        if (r < 0)
            goto stop;
        if (o->phaseTime >= 60.0f) {
            if (o->f204 == 0) {
                sub_000CA0E0(0);
                o->phaseTime = 0.0f;
                o->phase = 0x18;
                break;
            }
            o->spinBoost += o->f204 < 0 ? -o->f204 : o->f204;
            if (o->spinBoost >= 0x32)
                o->spinBoost = 0x32;
            x = ((float)o->spinBoost * 0.0199999996f + 1.0f) * 0.157079637f * m1_frameTime42C858;
            o->spinRate = x;
            if (o->action == 0x2A)
                o->spinRate = x * -1.0f;
            m1_StickClearCCC50(o, 0);
            o->phaseTime = 0.0f;
            break;
        }
        if (m1_PadKeyCCD60(0, 0xB, 0) || (((M1Held751 *)o->held)->flags10 & 0x800)) {
            m1_ClearWordsC44E0(o);
            sub_000CA0E0(0);
            sub_000CB990(o, 4.0f);
            o->animReq = 0x20;
            o->phaseTime = 0.0f;
            o->phase = 8;
            return;
        }
        if (o->f18C == 0 && m1_PadKeyCCD60(0, 0, 0)) {
        stop:
            sub_000CA0E0(0);
            o->phaseTime = 0.0f;
            o->phase = 0x18;
            return;
        }
        x = o->spinRate + o->spin;
        o->spin = x;
        if (-3.14159274f > x || x > 3.14159274f) {
            if (-3.14159274f > x)
                x += 6.28318548f;
            else
                x -= 6.28318548f;
            o->spin = x;
            sub_000494D0(0x23, o->body->pos, 0);
            m1_ClearWordsC44E0(o);
        }
        if (o->f204 && !o->f18C && (o->action == 0x2A ? o->f204 > 0 : o->f204 < 0)) {
            sub_000CA0E0(0);
            o->phaseTime = 0.0f;
            o->phase = 0x10;
        }
        b = a * -1.0f;
        rot[1] = b;
        if (b > 3.14159274f) {
            b -= 6.28318548f;
            rot[1] = b;
        }
        if (-3.14159274f > b)
            rot[1] = b + 6.28318548f;
        sub_00082A30(tilt, rot, tilt);
        sub_001ADBA0(tilt, tilt, 0.0399999991f);
        sub_000F5D40(o->vel110, tilt);
        m1_FeedLimitsCAB30(o, (float)o->spinBoost * 0.1f + 1.0f);
        break;
    case 8:
        if (!(o->phaseTime >= 12.0f))
            break;
        if (o->held)
            m1_ShootAt0C5F80(o, o->held, 1);
        sub_000CA400(o);
        m1_SceneCam0D45B0(m1_scene2_42C8EC, 0, 0, -1.0f);
        o->phase++;
        break;
    case 9:
        if (m1_ActReady0CF070(o)) {
            o->animReq = 0x16;
            o->phaseTime = 0.0f;
            o->phase++;
            break;
        }
        if (!(o->phaseTime >= 48.0f))
            break;
        if (m1_PlayerRestart0CD750(o) > 0)
            return;
        break;
    case 10:
        if (!(o->phaseTime >= 4.0f))
            break;
        m1_PlayerReset0C03E0();
        break;
    case 0x10: case 0x18:
        if (o->phaseTime > 4.0f) {
            if (o->held) {
                if (o->phase != 0x18)
                    m1_SendActionC2AA0(0x1C, o, 0);
                else
                    m1_ShootAt0C5F80(o, o->held, 0);
            }
            o->animReq = 0x16;
            sub_000CA400(o);
            o->phaseTime = 0.0f;
            o->phase++;
        }
        {
            __m128 v = _mm_add_ss(_mm_set_ss(o->spinRate), _mm_set_ss(o->spin));   /* SSE as in the original */
            x = _mm_cvtss_f32(v);
            o->spin = x;
            if (_mm_comigt_ss(_mm_set_ss(-3.14159274f), v) || x > 3.14159274f) {
                if (_mm_comigt_ss(_mm_set_ss(-3.14159274f), v))
                    o->spin = _mm_cvtss_f32(_mm_add_ss(v, _mm_set_ss(6.28318548f)));
                else
                    o->spin = _mm_cvtss_f32(_mm_sub_ss(v, _mm_set_ss(6.28318548f)));
            }
        }
        break;
    case 0x11: case 0x19:
        if (o->phaseTime > 15.0f)
            m1_PlayerReset0C03E0();
        m1_SceneCam0D45B0(m1_scene2_42C8EC, 0, 0, -1.0f);
        /* fall through */
    default:
        m1_CounterBump0CD970(o, 0);
        return;
    }
    m1_CounterBump0CD970(o, 0);
}
