/* Area m1, file 587: five steam vents (0x000AFF40). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Seq587 { uint32_t flags00; int32_t step04; int32_t t08; } M1Seq587;
typedef struct M1VentT587 { float t00, t04, t08, r0C; } M1VentT587;   /* phase times, fx radius */
typedef struct M1Model587 { uint8_t unk00[0x60]; float pos60[4]; } M1Model587;
typedef struct M1Vent587 {
    uint8_t     unk00[0x70];
    float       pos70[4];            /* +0x070 */
    uint8_t     unk80[0x120 - 0x80];
    M1Model587 *model120;            /* +0x120 */
    uint8_t     unk124[0x154 - 0x124];
    int32_t     snd154;              /* +0x154 looping sound, -1 none */
} M1Vent587;
typedef union M1Msg587 { int32_t i; float f; } M1Msg587;   /* message; reused as a phase timer */
typedef struct M1Pl587 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl587;

extern float a50_framesPerSecond;
extern int32_t m1_level413178;
extern M1Pl587 *g_playerObj;
extern M1VentT587 m1_vent2E5060[5];
extern int32_t m1_ventKind2E50B0[];
int   r2b_TestBit(int bit);
M1Vent587 *m1_SlotGet0A4290(int slot);
void  sub_000A2E50(int slot, int on);
void  m1_SndStop048250(int h);
int   m1_SndPlayAt49700(int id, int r, int g, int b, float *pos, int loop, float range, int x);
int   sub_000A2CE0(int slot, int mask);
void  sub_000A2CC0(int slot, int mask);
void  sub_000A2CA0(int slot, int mask);
void  sub_000A2DD0(int slot, int a, int b);
float sub_000A34E0(int slot, int k);
void  sub_000A3480(int slot, float t, int k);
void  sub_000F5D40(float *d, const float *s);
float sub_001B2730(const float *a, const float *b);
void  m1_FxAdd0C4DF0(int a, int kind, float s, int fx, float r1, int b, float r2, float *pos, float *dir, float *up);

/* 0x000AFF40: message 0 resets, 1 starts at step 10, 3 clears and returns 0.
   Step 10 (story bit 0xF2 set) loads each vent's three phase timers and arms
   it, else jumps to 20. Step 11: with bit 0xBA clear all vents are shut and
   silenced; otherwise each vent counts down its phases (idle -> 0x400 burst
   -> rest), starting the hiss sound and, while bursting near the player,
   spawning steam. Step 20 clears and returns 0. */
int m1_SteamVentsAFF40(M1Msg587 msg, M1Seq587 *q)
{
    float pos[4], up[4], dir[4];
    M1Vent587 *o;
    M1VentT587 *e;
    float r;
    int s, n, kind;

    _mm_store_ss(&pos[0], _mm_setzero_ps());
    _mm_store_ss(&pos[1], _mm_setzero_ps());
    _mm_store_ss(&pos[2], _mm_setzero_ps());
    _mm_store_ss(&pos[3], _mm_set_ss(1.0f));
    _mm_store_ss(&dir[0], _mm_setzero_ps());
    _mm_store_ss(&dir[1], _mm_setzero_ps());
    _mm_store_ss(&dir[2], _mm_setzero_ps());
    _mm_store_ss(&dir[3], _mm_set_ss(1.0f));
    _mm_store_ss(&up[0], _mm_setzero_ps());
    _mm_store_ss(&up[1], _mm_setzero_ps());
    _mm_store_ss(&up[2], _mm_setzero_ps());
    _mm_store_ss(&up[3], _mm_set_ss(1.0f));
    if (msg.i == 0) {
        q->flags00 = 0;
        q->step04 = 0;
        return 1;
    }
    if (msg.i == 1) {
        q->flags00 |= 1;
        q->step04 = 10;
        q->t08 = 0;
        return 1;
    }
    if (msg.i == 3) {
        q->flags00 = 0;
        q->step04 = 0;
        return 0;
    }
    switch (q->step04) {
    case 10:
        if (!r2b_TestBit(0xF2)) {
            q->step04 = 20;
            return 1;
        }
        s = 0x18;
        e = m1_vent2E5060;
        n = 5;
        do {
            sub_000A3480(s, e->t00 * a50_framesPerSecond, 0);
            sub_000A3480(s, e->t04 * a50_framesPerSecond, 1);
            sub_000A3480(s, e->t08 * a50_framesPerSecond, 2);
            sub_000A2CC0(s, 0x200);
            sub_000A2CC0(s, 0x400);
            e++;
            s++;
        } while (--n);
        q->step04++;
        return 1;
    case 11:
        s = 0x18;
        if (!r2b_TestBit(0xBA)) {
            n = 5;
            do {
                o = m1_SlotGet0A4290(s);
                sub_000A2E50(s, 0);
                m1_SndStop048250(o->snd154);
                s++;
                o->snd154 = -1;
            } while (--n);
            return 1;
        }
        kind = m1_ventKind2E50B0[m1_level413178];
        e = m1_vent2E5060;
        n = 5;
        do {
            o = m1_SlotGet0A4290(s);
            if (!sub_000A2CE0(s, 0x200)) {
                msg.f = sub_000A34E0(s, 0) - 1.0f;
                sub_000A3480(s, msg.f, 0);
                if (msg.f <= 0.0f) {
                    sub_000A2CA0(s, 0x200);
                    sub_000A2CA0(s, 0x400);
                    sub_000A2DD0(s, 0, 0);
                    o->snd154 = m1_SndPlayAt49700(0x2B5, 0x80, 0x80, 0x80, o->model120->pos60, 1, 90.0f, 0);
                }
            } else {
                if (sub_000A2CE0(s, 0x400)) {
                    msg.f = sub_000A34E0(s, 1) - 1.0f;
                    sub_000A3480(s, msg.f, 1);
                    if (msg.f <= 0.0f) {
                        sub_000A2CC0(s, 0x400);
                        sub_000A3480(s, e->t04 * a50_framesPerSecond, 1);
                        sub_000A2E50(s, 0);
                        m1_SndStop048250(o->snd154);
                        o->snd154 = -1;
                    }
                } else {
                    msg.f = sub_000A34E0(s, 2) - 1.0f;
                    sub_000A3480(s, msg.f, 2);
                    if (msg.f <= 0.0f) {
                        sub_000A2CA0(s, 0x400);
                        sub_000A3480(s, e->t08 * a50_framesPerSecond, 2);
                        sub_000A2DD0(s, 0, 0);
                        o->snd154 = m1_SndPlayAt49700(0x2B5, 0x80, 0x80, 0x80, o->model120->pos60, 1, 90.0f, 0);
                    }
                }
                if (sub_000A2CE0(s, 0x400)) {
                    sub_000F5D40(pos, o->pos70);
                    if (sub_001B2730(g_playerObj->pos60, pos) <= 50.0f) {
                        r = e->r0C;
                        m1_FxAdd0C4DF0(0, 3, 1.0f, kind, r, 0, r, pos, up, dir);
                    }
                }
            }
            s++;
            e++;
        } while (--n);
        return 1;
    case 20:
        q->flags00 = 0;
        q->step04 = 0;
        return 0;
    }
    return 1;
}
