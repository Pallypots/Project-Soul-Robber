/* Area m1, file 514: copy a character's node chain. Names inferred. */
#include <stdint.h>

typedef struct M1Kind514 { int32_t kind00; uint8_t unk04[4]; struct M1Kind514 *next08; } M1Kind514;
typedef struct M1Part514 { uint8_t unk00[0x88]; void *parts88; uint8_t unk8C[8]; float f94; } M1Part514;
typedef struct M1Node514 {
    uint8_t unk00[4];
    int32_t i04, i08;
    uint32_t flagsC;
    uint8_t unk10[4];
    int32_t i14, i18;
    uint8_t unk1C[4];
    M1Part514 *part20;
    uint8_t unk24[0x18];
    struct M1Node514 *next3C;
    M1Kind514 *kinds40;
    int32_t i44, i48;
    uint8_t unk4C[4];
    float rot50[4];     /* x, y, z in degrees */
    float pos60[4];
    float scale70[4];
    uint8_t unk80[0x10];
    float v90[4];
    uint8_t unkA0[0x8C];
    int32_t i12C, i130;
    void *slots134;
    int32_t i138;
    void *snd13C;
    uint8_t unk140[0xC];
    int32_t i14C;
} M1Node514;

extern float r1b_f37C4A0;   /* 0x0037C4A0 */

void sub_0001EB80(M1Node514 *chain);
void sub_0001FBD0(M1Node514 *u, M1Node514 *tmpl, M1Node514 *chain);   /* chain=EDX */
void sub_00022280(M1Node514 *o, M1Node514 *p);                        /* o=EAX */
void sub_0001C8A0(M1Node514 *b);
void sub_0001E8C0(M1Node514 *n, M1Node514 *o);                        /* n=ECX o=EBX */
void sub_000F5D40(float *d, const float *s);
int  sub_000AD090(void);
void sub_00033C20(void *slots);
void sub_0005BC50(void *snd);
void sub_001AD940(float *m);
void sub_001AD910(float *d, const float *s, float a);
void sub_001AD8B0(float *d, const float *s, float a);
void sub_001AD8E0(float *d, const float *s, float a);
void sub_001ADBA0(float *d, const float *s, float k);
void sub_001ADA40(M1Part514 *p, const float *m);
void sub_0001EC90(void *parts);

/* 0x22380: copy the settings of chain src onto chain dst, node by node, for the
   source nodes that have a kind-1 entry: ids and flags (plus flag 4), attachments,
   motion, rotation, position, scale and the rest; free dst's slots and sound owner;
   rebuild its part matrix (rotate y, x, z in degrees, scale rows, translate). Stack
   args (dst src); calls 0x1FBD0 with chain=EDX, 0x22280 with o=EAX and 0x1E8C0 with
   n=ECX o=EBX. */
void m1_ChainCopy22380(M1Node514 *dst, M1Node514 *src)
{
    M1Node514 *d, *s;
    M1Kind514 *k;
    float m[16];
    sub_0001EB80(dst);
    for (d = dst; d != 0; d = d->next3C)
        d->flagsC = 0;
    for (d = dst, s = src; d != 0; d = d->next3C, s = s->next3C) {
        if (s == 0) return;
        for (k = s->kinds40; k != 0; k = k->next08)
            if (k->kind00 == 1) break;
        if (k == 0) continue;
        d->i04 = s->i04;
        d->i08 = s->i08;
        d->flagsC = s->flagsC | 4;
        d->i14 = s->i14;
        d->i18 = s->i18;
        sub_0001FBD0(d, s, dst);
        sub_00022280(s, d);
        sub_0001C8A0(d);
        sub_0001E8C0(s, d);
        d->i44 = s->i44;
        d->i48 = s->i48;
        sub_000F5D40(d->v90, s->v90);
        d->i14C = s->i14C;
        sub_000AD090();
        sub_000F5D40(d->rot50, s->rot50);
        sub_000F5D40(d->pos60, s->pos60);
        sub_000F5D40(d->scale70, s->scale70);
        sub_000AD090();
        d->i12C = s->i12C;
        d->i130 = s->i130;
        d->i138 = s->i138;
        if (d->slots134) {
            sub_00033C20(d->slots134);
            d->slots134 = 0;
        }
        if (d->snd13C) {
            sub_0005BC50(d->snd13C);
            d->snd13C = 0;
        }
        if (d->part20) {
            sub_000AD090();
            sub_001AD940(m);
            sub_001AD910(m, m, d->rot50[2] * 3.1415927f * 0.0055555557f);
            sub_001AD8B0(m, m, d->rot50[0] * 3.1415927f * 0.0055555557f);
            sub_001AD8E0(m, m, d->rot50[1] * 3.1415927f * 0.0055555557f);
            sub_001ADBA0(m, m, d->scale70[0]);
            sub_001ADBA0(m + 4, m + 4, d->scale70[1]);
            sub_001ADBA0(m + 8, m + 8, d->scale70[2]);
            m[12] = d->pos60[0];
            m[13] = d->pos60[1];
            m[14] = d->pos60[2];
            sub_001ADA40(d->part20, m);
            sub_000AD090();
            if (d->part20) {
                d->part20->f94 = 0.0f;
                if (d->part20->parts88) {
                    r1b_f37C4A0 = 0.0f;
                    sub_0001EC90(d->part20->parts88);
                }
            }
        }
    }
}
