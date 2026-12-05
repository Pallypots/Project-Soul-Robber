/* Area m1, file 495: banner sprite row draw at 0x6DC00. Names inferred. */
#include <stdint.h>

typedef struct M1Spr495 { float x0, y4; uint8_t unk08[0x84]; uint32_t col8C; uint8_t unk90[0xC]; } M1Spr495;   /* 0x9C */
extern uint8_t r6i_alpha42AC84;
extern M1Spr495 m1_banner42AE5C[5];
void *m1_TextDraw017C00(void *dl, void *spr);
void  r1i_SeqPlayUpdate(void *spr);

/* 0x6DC00: if the global alpha is non-zero, place all five banner sprites at (x, y), tint them and draw them.
   regargs: dl=EAX */
void *m1_BannerDraw06DC00(void *dl, float x, float y)
{
    M1Spr495 *s;
    if (r6i_alpha42AC84 == 0)
        return dl;
    s = m1_banner42AE5C;
    do {
        s->x0 = x;
        s->y4 = y;
        s->col8C = ((uint32_t)r6i_alpha42AC84 << 24) + 0x808080;
        dl = m1_TextDraw017C00(dl, s);
        r1i_SeqPlayUpdate(s);
        s++;
    } while ((intptr_t)s < (intptr_t)(m1_banner42AE5C + 5));   /* signed pointer compare (jl) */
    return dl;
}
