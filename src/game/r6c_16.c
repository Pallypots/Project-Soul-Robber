/* Area r6c, file 16: encoded text width (0x00076490). Names inferred. */
#include "r6c.h"
#include <xmmintrin.h>

typedef struct R6cGlyph16 { uint8_t unk00[6]; uint16_t w6; } R6cGlyph16;
R6cGlyph16 *r1c_PagedElem(uint32_t code);    /* 0x00037FF0 glyph record */

/* 0x00076490: width of encoded text s up to the end or a page break (1 or
   6): each character adds its glyph width times scale (24 times scale when
   mono; code 5 is glyph 0) plus sp; control codes 2-4 and 7 add nothing.
   The last sp is taken back off a positive width. */
int r6c_TextWidth(const uint8_t *s, float scale, int16_t sp, int mono)
{
    const uint8_t *p = s;
    int x = 0;
    int i = 0;
    uint16_t code;
    R6cGlyph16 *g;

    if (*p == 0)
        return 0;
    do {
        if (*p == 1 || *p == 6)
            break;
        switch (*p) {
        case 2: case 3: case 4: case 7:
            break;
        case 5:
            g = r1c_PagedElem(0);
            if (mono)
                x = _mm_cvtt_ss2si(_mm_set_ss(scale * 24.0f + (float)x + (float)sp));
            else
                x = _mm_cvtt_ss2si(_mm_set_ss((float)g->w6 * scale + (float)x + (float)sp));
            break;
        default:
            code = *p;
            if (code >= r6c_textFont->singleCount)
                code = (uint16_t)((code << 8) | p[1]);
            g = r1c_PagedElem(code);
            if (mono)
                x = _mm_cvtt_ss2si(_mm_set_ss(scale * 24.0f + (float)x + (float)sp));
            else
                x = _mm_cvtt_ss2si(_mm_set_ss((float)g->w6 * scale + (float)x + (float)sp));
            break;
        }
        R6C_TEXT_SKIP(s, i);
        i++;
        p = s + i;
    } while (*p != 0);
    if (x > 0)
        x -= sp;
    return x;
}
