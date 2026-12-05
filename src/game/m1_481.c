/* Area m1, file 481: picture page viewer step (0x73C80). Names inferred. */
#include <stdint.h>

extern uint8_t  m1_meter428F82;            /* viewer state */
extern uint8_t  r6d_b428F84;               /* 0x428F84 */
extern uint8_t  m1_b428F85, m1_b428F86, m1_b428F87;
extern int32_t  r6g_g428F20;       /* 0x428F20 */
extern int32_t  r6d_g42A818, r6d_g42A824;  /* row = sum */
extern uint32_t m1_page42A81C;             /* current page */
extern float    r6i_timer42A828;
extern uint8_t  r6i_alpha42A82C, m1_alpha42A82E;
extern int32_t  m1_pageDir3E695C;          /* -1 back, 1 forward */
extern int32_t  a60_h3E6940[];             /* page texture handles */
extern int32_t  m1_pageTex42AA44;
extern int8_t   r6d_counts2DF390[][12];    /* pages per video mode and row */
extern uint32_t *m1_mnKeys2C4AE8;
int  m1_PadHeld04ECD0(int p);
int  sub_0004ECE0(int p);
int  sub_0004ECF0(int p);
int  sub_0004ED00(int p);
int  sub_0004ED20(int p);
int  sub_0004ED40(int p);
int  sub_000529F0(void);
void sub_00048AF0(int k);
void sub_000720A0(float *t, int a);

/* 0x73C80: state 0 turns the page with 0x8000 / 0x2000 (within the row's page count) or
   backs out on cancel; 0x10/0x11 fade in over 30 units, 0x30/0x31 fade out and set fade
   state 3; 0x40..0x42 swap the page: fade the picture out over 10, switch texture, fade in. */
void m1_PageView073C80(void) {
    int pad, row;
    uint8_t v;
    m1_PadHeld04ECD0(0);
    pad = sub_0004ECE0(0);
    sub_0004ECF0(0);
    sub_0004ED00(0);
    pad |= sub_0004ED20(0);
    sub_0004ED40(0);
    row = r6d_g42A818 + r6d_g42A824;
    switch (m1_meter428F82) {
    case 0:
        if (pad & 0x8000) {
            if (m1_page42A81C <= 0u)
                return;
            m1_pageDir3E695C = -1;
        } else if (pad & 0x2000) {
            if (m1_page42A81C >= (uint32_t)(r6d_counts2DF390[sub_000529F0()][row] - 1))
                return;
            m1_pageDir3E695C = 1;
        } else {
            if (!(m1_mnKeys2C4AE8[1] & pad))
                return;
            r6d_b428F84 = 3;
            m1_b428F85 = 0;
            m1_b428F86 = 0x40;
            m1_b428F87 = 0;
            m1_meter428F82 = 0x30;
            sub_00048AF0(2);
            return;
        }
        m1_meter428F82 = 0x40;
        sub_00048AF0(0);
        return;
    case 0x10:
        r6i_timer42A828 = 30.0f;
        m1_alpha42A82E = 0;
        r6i_alpha42A82C = 0;
        m1_meter428F82++;
        /* fall through */
    case 0x11:
        sub_000720A0(&r6i_timer42A828, 0);
        v = (uint8_t)(int32_t)((30.0f - r6i_timer42A828) * 4.26666689f);
        m1_alpha42A82E = v;
        r6i_alpha42A82C = v;
        if (!(0.0f >= r6i_timer42A828))
            return;
        m1_meter428F82 = 0;
        m1_alpha42A82E = 0x80;
        r6i_alpha42A82C = 0x80;
        return;
    case 0x30:
        m1_alpha42A82E = 0x80;
        r6i_alpha42A82C = 0x80;
        m1_meter428F82++;
        r6i_timer42A828 = 30.0f;
        /* fall through */
    case 0x31:
        sub_000720A0(&r6i_timer42A828, 0);
        v = (uint8_t)(int32_t)(r6i_timer42A828 * 4.26666689f);
        m1_alpha42A82E = v;
        r6i_alpha42A82C = v;
        if (!(0.0f >= r6i_timer42A828))
            return;
        m1_alpha42A82E = 0;
        r6i_alpha42A82C = 0;
        r6g_g428F20 = 3;
        return;
    case 0x40:
        m1_meter428F82++;
        r6i_timer42A828 = 10.0f;
        m1_alpha42A82E = 0x80;
        /* fall through */
    case 0x41:
        sub_000720A0(&r6i_timer42A828, 0);
        m1_alpha42A82E = (uint8_t)(int32_t)(r6i_timer42A828 * 12.8f);
        if (!(0.0f >= r6i_timer42A828))
            return;
        m1_page42A81C += m1_pageDir3E695C;
        m1_pageTex42AA44 = a60_h3E6940[m1_page42A81C];
        m1_meter428F82++;
        m1_alpha42A82E = 0;
        r6i_timer42A828 = 10.0f;
        return;
    case 0x42:
        sub_000720A0(&r6i_timer42A828, 0);
        m1_alpha42A82E = (uint8_t)(int32_t)((10.0f - r6i_timer42A828) * 12.8f);
        if (!(0.0f >= r6i_timer42A828))
            return;
        m1_alpha42A82E = 0x80;
        m1_meter428F82 = 0;
        return;
    }
}
