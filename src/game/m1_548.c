/* Area m1, file 548: stage config parser 0x0007A030 (twin of m1_ScriptRun07AD20). Names inferred. */
#include <string.h>
#include "m1_world.h"
#pragma intrinsic(strcmp)

typedef struct M1Scr548 { char *text0; uint8_t unk04[0xE34]; } M1Scr548;   /* saved script, 0xE38 bytes */
extern M1Scr548 a60_save3E83F0;
extern M1Scr548 m1_scrCopy4326A0;
extern const char *m1_scrCmds2E0138[];
extern const char m1_fmtD25FB00[];        /* "%d" */
char *r1d_ReadLine(char **cur);
char *r1b_NextToken(char **cur);
float r1b_ParseFloat(char *s);
int   r1b_ParseInt(char *s);
int   sub_001C7C70(const char *s, const char *fmt, ...);   /* CRT sscanf */

/* 0x0007A030: apply the saved script's settings to world w: for each line look up its
   command word and store the value (floats, angles in degrees converted to radians,
   pose rows, flags, ints, four colour words). Returns r unchanged. */
int m1_ScriptApply07A030(M1World *w, int r)
{
    char *line, *cur, *tok;
    const char *s;
    int k;
    volatile int vk;
    if (a60_save3E83F0.text0 == 0)
        return r;
    m1_scrCopy4326A0 = a60_save3E83F0;
    cur = m1_scrCopy4326A0.text0;
    for (line = r1d_ReadLine(&cur); line != 0; line = r1d_ReadLine(&cur)) {
        tok = r1b_NextToken(&line);
        if (tok == 0)
            continue;
        k = 0;
        for (s = m1_scrCmds2E0138[0]; s != 0 && strcmp(s, tok) != 0; s = m1_scrCmds2E0138[++k]) ;
        vk = k;   /* volatile: stops cl threading a first-word match straight to case 0 */
        switch (vk) {
        case 0: w->f1A4[0] = r1b_ParseFloat(line); break;
        case 1: w->f1A4[1] = r1b_ParseFloat(line); break;
        case 2: w->f1A4[2] = r1b_ParseFloat(line); break;
        case 3: w->ang194[0] = r1b_ParseFloat(line) * 3.14159274f * 0.00555555569f; break;
        case 4: w->ang194[1] = r1b_ParseFloat(line) * 3.14159274f * 0.00555555569f; break;
        case 5: w->ang194[2] = r1b_ParseFloat(line) * 3.14159274f * 0.00555555569f; break;
        case 6: w->f1E4 = r1b_ParseFloat(line); break;
        case 7: w->f00C = r1b_ParseFloat(line); break;
        case 8: w->f020[0] = r1b_ParseFloat(line); break;
        case 9: w->f020[1] = r1b_ParseFloat(line); break;
        case 10: w->f020[2] = r1b_ParseFloat(line); break;
        case 11: w->f020[3] = r1b_ParseFloat(line); break;
        case 12: w->flags1B8 |= 1; break;
        case 13: w->flags1B8 &= ~1u; break;
        case 14: w->f1BC[0] = r1b_ParseFloat(line); break;
        case 15: w->f1BC[1] = r1b_ParseFloat(line); break;
        case 16: w->f1BC[2] = r1b_ParseFloat(line); break;
        case 17: w->f1BC[3] = r1b_ParseFloat(line); break;
        case 18: w->f1BC[4] = r1b_ParseFloat(line); break;
        case 19: case 20: case 21: w->tr[k - 19].r[0] = r1b_ParseFloat(line); break;
        case 22: case 23: case 24: w->tr[k - 22].r[1] = r1b_ParseFloat(line); break;
        case 25: case 26: case 27: w->tr[k - 25].t[0] = r1b_ParseFloat(line); break;
        case 28: case 29: case 30: w->tr[k - 28].t[1] = r1b_ParseFloat(line); break;
        case 31: case 32: case 33: w->tr[k - 31].t[2] = r1b_ParseFloat(line); break;
        case 34: case 35: case 36: w->v144[k - 34] = r1b_ParseFloat(line); break;
        case 37: case 38: case 39: w->i1D0[k - 37] = r1b_ParseInt(line); break;
        case 40: w->i1E0 = r1b_ParseInt(line); break;
        case 42:
            if ((tok = r1b_NextToken(&line)) != 0) sub_001C7C70(tok, m1_fmtD25FB00, &w->color40[0]);
            if ((tok = r1b_NextToken(&line)) != 0) sub_001C7C70(tok, m1_fmtD25FB00, &w->color40[1]);
            if ((tok = r1b_NextToken(&line)) != 0) sub_001C7C70(tok, m1_fmtD25FB00, &w->color40[2]);
            if ((tok = r1b_NextToken(&line)) != 0) sub_001C7C70(tok, m1_fmtD25FB00, &w->color40[3]);
            break;
        }
    }
    return r;
}
