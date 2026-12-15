/* Area r1f, group 17: sound test menu step (0x0004B090). Names inferred. */
#include <stdint.h>

extern int32_t  r1f_state3E0000;        /* menu owner state */
extern int32_t  r1f_step3E0004;         /* sound test step */
extern int32_t  r1f_g3E0008, r1f_g3E000C;
extern int32_t  r1f_cursor3E0020;       /* row on the page */
extern int32_t  r1f_page3E0024;         /* page 0..3 */
extern float    r1f_timer3E0028;
extern uint32_t *m1_padMasks2C4AE8;     /* [0] accept, [1] cancel */
extern const int16_t r1f_sounds2C7C08[];   /* sound id per row + page */
extern uint8_t  a4c_obj428F40[];        /* screen fade */

int      sub_00079460(void);
uint32_t m1_PadHeld04ECD0(int pad);
uint32_t sub_0004ECE0(int pad);
uint32_t sub_0004ECF0(int pad);
uint32_t sub_0004ED00(int pad);
uint32_t sub_0004ED20(int pad);
uint32_t sub_0004ED40(int pad);
void     sub_00048AF0(int sound);
int16_t  sub_00072FA0(void *fade);
void     m1_FadeSet072F30(void *fade, int a, float t, int b, int c);
void     sub_000720A0(float *t, int a);
int      sub_00049B40(int snd);
void     sub_00048A00(int snd, int a);

/* 0x0004B090: one frame of the sound test menu: fade in, move the cursor
   over the rows (moving past an end changes the page), accept plays the
   sound, cancel fades out and hands back to the owner menu. */
void r1f_SoundTest4B090(void)
{
    uint32_t trg, rep;
    int16_t snd;
    volatile int v;             /* stops cl copying the shared page change into both paths */

    if (sub_00079460())
        return;
    m1_PadHeld04ECD0(0);
    trg = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    trg |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    switch (r1f_step3E0004) {
    case 0:
        r1f_step3E0004 = 1;
        return;
    case 1:
        if (sub_00072FA0(a4c_obj428F40))
            return;
        r1f_step3E0004++;
        return;
    case 2:
        if (rep & 0x1000) {
            if (r1f_cursor3E0020 > 0) {
                r1f_cursor3E0020--;
                sub_00048AF0(0);
                return;
            }
            if (r1f_page3E0024 <= 0)
                return;
            v = r1f_page3E0024 - 1;
            goto page;
        }
        if (rep & 0x4000) {
            if (r1f_cursor3E0020 < 6) {
                r1f_cursor3E0020++;
                sub_00048AF0(0);
                return;
            }
            if (r1f_page3E0024 >= 3)
                return;
            v = r1f_page3E0024 + 1;
        page:
            r1f_page3E0024 = v;
            sub_00048AF0(0);
            return;
        }
        if (trg & m1_padMasks2C4AE8[0]) {
            snd = r1f_sounds2C7C08[r1f_page3E0024 + r1f_cursor3E0020];
            if (sub_00049B40(snd)) {
                sub_00048A00(snd, 1000);
                r1f_step3E0004 = 0x10;
                sub_00048AF0(1);
            } else {
                sub_00048AF0(4);
            }
            return;
        }
        if (trg & m1_padMasks2C4AE8[1]) {
            sub_00048A00(0x20, 1000);
            sub_00048AF0(2);
            r1f_step3E0004++;
        }
        return;
    case 3:
        m1_FadeSet072F30(a4c_obj428F40, 1, 8.0f, 0, 2);
        r1f_step3E0004++;
        return;
    case 4:
        if (sub_00072FA0(a4c_obj428F40))
            return;
        r1f_state3E0000 = 5;
        r1f_step3E0004 = 0;
        r1f_g3E0008 = 0;
        r1f_g3E000C = 0;
        sub_00048A00(0x20, 1000);
        return;
    case 16:
        r1f_timer3E0028 = 60.0f;
        r1f_step3E0004 = 0x11;
        return;
    case 17:
        sub_000720A0(&r1f_timer3E0028, 0);
        if (0.0f >= r1f_timer3E0028)
            r1f_step3E0004 = 2;
        return;
    }
}
