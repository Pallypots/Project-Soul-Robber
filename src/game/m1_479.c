/* Area m1, file 479: load progress caption (0xE8690). Names inferred. */
#include "m1_sprite.h"

extern int32_t  m1_q3F43E0, m1_q3F43E4, m1_q3F43E8, m1_q3F43EC;   /* caption stages */
extern int32_t  m1_qState3F43F0;
extern uint8_t  m1_qAlpha3F43F8;
extern uint32_t m1_qDone3F43FC;            /* units loaded */
extern uint32_t m1_qTotal3F4400;           /* units to load */
extern float    m1_qLeft3F4404;            /* fraction left */
extern float    m1_qT3F4408;               /* fraction added this step */
extern M1Sprite m1_qBar3F440C, m1_qIcon3F44A8, m1_qMark3F4718;
void sub_00048AF0(int snd);

/* 0xE8690: progress caption commands: 0 resets, 1 toggles the caption in or out, 2 adds
   n units (clamped to the total; beep and stop the mark when full) and shows the bar,
   3 sets the total to n, 4 sets the loaded count to n (hangs if n exceeds the total). */
void m1_LoadBarE8690(int cmd, int n) {
    uint32_t total, done;
    int k;
    switch (cmd) {
    case 0:
        m1_q3F43E4 = 0;
        m1_qState3F43F0 = 0;
        m1_q3F43E0 = 2;
        return;
    case 1:
        m1_qState3F43F0 = 0;
        if (m1_q3F43E0) {
            m1_q3F43E8 = 0;
            m1_q3F43E0 = 3;
            m1_q3F43E4 = 2;
            m1_qAlpha3F43F8 = 0x80;
            return;
        }
        m1_q3F43EC = 0;
        m1_q3F43E0 = 1;
        m1_q3F43E4 = 3;
        m1_q3F43E8 = 2;
        return;
    case 2:
        total = m1_qTotal3F4400;
        switch (m1_q3F43E0) {
        case 3:
            done = m1_qDone3F43FC;
            if (done + n > total)
                n = total - done;
            done += n;
            m1_qDone3F43FC = done;
            m1_qLeft3F4404 = (float)((double)(total - done) / (double)total);
            m1_qState3F43F0 = 0;
            m1_qT3F4408 = (float)((double)n / (double)total);
            break;
        case 4:
            done = m1_qDone3F43FC;
            if (done + n > total)
                n = total - done;
            done += n;
            m1_qDone3F43FC = done;
            m1_qLeft3F4404 = (float)((double)(total - done) / (double)total);
            m1_qT3F4408 = (float)((double)n / (double)total + m1_qT3F4408);
            break;
        default:
            done = m1_qDone3F43FC;
            break;
        }
        if (total == done) {
            sub_00048AF0(0x3A3);
            k = 0;
        } else
            k = 1;
        sub_00014E30(&m1_qMark3F4718, k, 0, 0, 0);
        sub_000150B0(&m1_qBar3F440C, 1);
        m1_qBar3F440C.flags &= ~0x80u;
        sub_000150B0(&m1_qIcon3F44A8, 12);
        m1_qIcon3F44A8.flags &= ~0x80u;
        m1_q3F43EC = 0;
        m1_q3F43E0 = 4;
        m1_q3F43E4 = 3;
        m1_q3F43E8 = 2;
        return;
    case 3:
        m1_qTotal3F4400 = n;
        m1_qLeft3F4404 = 0.0f;
        m1_qT3F4408 = 0.0f;
        m1_qState3F43F0 = 0;
        return;
    case 4:
        total = m1_qTotal3F4400;
        if ((uint32_t)n > total)
            for (;;)
                ;
        m1_qDone3F43FC = n;
        m1_qLeft3F4404 = (float)((double)(total - n) / (double)total);
        m1_qT3F4408 = 0.0f;
        m1_qState3F43F0 = 0;
        return;
    }
}
