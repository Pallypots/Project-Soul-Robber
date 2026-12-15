/* Area m1, file 719: rising platform control (0x00093150). Names inferred. */
#include <stdint.h>

typedef struct M1LiftBody719 { uint8_t unk00[0xC]; uint32_t flags0C; uint8_t unk10[0x50]; float pos60[4]; } M1LiftBody719;
typedef struct M1Lift719 {
    uint32_t flags000;          /* +0x000 0x200 moving */
    uint8_t  unk004[0x40 - 4];
    int32_t  step040;           /* +0x040 */
    uint8_t  unk044[0x48 - 0x44];
    int32_t  mode048;           /* +0x048 */
    uint8_t  unk04C[0x54 - 0x4C];
    float    top054;            /* +0x054 */
    uint8_t  unk058[0x74 - 0x58];
    float    y074;              /* +0x074 */
    uint8_t  unk078[0x100 - 0x78];
    float    push100;           /* +0x100 */
    uint8_t  unk104[0x120 - 0x104];
    M1LiftBody719 *body120;     /* +0x120 */
    uint8_t  unk124[0x154 - 0x124];
    int32_t  snd154;            /* +0x154 */
} M1Lift719;

extern float m1_fps42C964;

int   sub_000D9A70(int bit);                    /* test event bit */
void  sub_000D9AB0(int bit);                    /* set event bit */
void  sub_000A41D0(M1Lift719 *o, int a);
M1Lift719 *m1_SlotGet0A4290(int slot);
void  sub_000A4010(M1Lift719 *o, int mode);
void  m1_SndStop048250(int h);
void  m1_SndStop048250b(int h);                 /* same 0x00048250; own name keeps the calls apart */
int   sub_000494D0(int id, float *pos, int a);
void  sub_00036750(void *o, int a);

/* 0x00093150: step 0 lowers the platform 24 units when event 0x2B2 is set
   (and stops), else waits; step 1 is driven by the switch (slot 1) and
   the motor (slot 20): pushed, it rises 6/(2*fps) a frame with sound
   0x313 until 24 below the top, then hands over; released, it sinks back
   with sound 0x30C; step 2 sets the event and stops; step 10 stops. */
void m1_LiftStep93150(M1Lift719 *o)
{
    M1Lift719 *sw, *mo;

    switch (o->step040) {
    case 0:
        if (sub_000D9A70(0x2B2)) {
            o->y074 -= 24.0f;
            o->body120->flags0C &= ~0x20u;
            sub_000A41D0(o, -1);
        } else {
            o->push100 = 0.0f;
            o->step040++;
        }
        o->body120->flags0C &= ~0x80u;
        return;
    case 1:
        sw = m1_SlotGet0A4290(1);
        mo = m1_SlotGet0A4290(0x14);
        if (sw->flags000 & 0x200) {
            sw->flags000 &= ~0x200u;
            o->push100 -= 6.0f;
            o->flags000 |= 0x200;
        }
        if (sw->flags000 & 0x1000) {
            if (mo->mode048 == 0)
                return;
            sub_000A4010(mo, 0);
            m1_SndStop048250(o->snd154);
            return;
        }
        sw->flags000 &= ~0x400u;
        if (0.0f > o->push100) {
            o->y074 = (float)(o->y074 - 6.0 / (m1_fps42C964 + m1_fps42C964));
            if (mo->mode048 != 1) {
                sub_000A4010(mo, 1);
                o->snd154 = sub_000494D0(0x313, mo->body120->pos60, 0);
                sub_00036750(o->body120, 0);
            }
            o->push100 = (float)(o->push100 - -6.0 / (m1_fps42C964 + m1_fps42C964));
            if (o->push100 >= 0.0f) {
                o->push100 = 0.0f;
                sub_000A4010(mo, 0);
                m1_SndStop048250b(o->snd154);
            }
            if (o->top054 - 24.0f >= o->y074) {
                sub_000A41D0(sw, -1);
                sw->flags000 &= ~0x80u;
                sub_000A4010(mo, 0);
                o->step040++;
            }
            return;
        }
        if (!(o->flags000 & 0x200))
            return;
        if (o->y074 >= o->top054) {
            o->flags000 &= ~0x200u;
            sub_000A4010(o, 3);
            sub_000A4010(mo, 0);
            m1_SndStop048250(o->snd154);
            return;
        }
        o->y074 = (float)(o->y074 - -6.0 / (m1_fps42C964 * 4.0));
        if (mo->mode048 != 2) {
            sub_000A4010(mo, 2);
            m1_SndStop048250b(o->snd154);
            o->snd154 = sub_000494D0(0x30C, mo->body120->pos60, 0);
        }
        sw->flags000 |= 0x400;
        return;
    case 2:
        sub_000D9AB0(0x2B2);
        o->body120->flags0C &= ~0x20u;
        m1_SndStop048250b(o->snd154);
        sub_000A4010(o, 3);
        sub_000A41D0(o, -1);
        return;
    case 10:
        sub_000A41D0(o, -1);
        return;
    }
}
