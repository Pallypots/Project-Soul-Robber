/* Area m1, file 741: spawn the hit effect for an attack (0x00155D10). Names inferred. */
#include <stdint.h>

typedef struct M1HMdl741 { uint8_t unk00[0x20]; uint8_t *p20; uint8_t unk24[0x60 - 0x24]; float pos60[4]; } M1HMdl741;
typedef struct M1HTgt741 { uint8_t unk00[4]; int32_t kind04; uint8_t unk08[4]; uint32_t flags0C; } M1HTgt741;
typedef struct M1HAct741 {
    uint8_t    unk000[0x20];
    uint8_t    b020;            /* +0x020 */
    uint8_t    unk021[0xF8 - 0x21];
    int32_t    iF8;             /* +0x0F8 */
    uint8_t    unk0FC[8];
    M1HTgt741 *t104;            /* +0x104 */
} M1HAct741;

unsigned sub_00185420(M1HMdl741 *m);
float    sub_00145B60(uint8_t *p);
void    *m1_SpawnKindED630(int a, int b, const float *pos, const float *dir, int kind);
void     sub_001854D0(void *fx, M1HMdl741 *m);
void     sub_00185500(void *fx, M1HTgt741 *t);

/* 0x00155D10: unless the model already has 3 effects (mode 2 always
   spawns), spawns the hit effect for mode 0/1/other (kinds 5/8/10 when
   the actor is flagged, else 4/7/9), binds it to the model for modes 0
   and 1, and for mode 1 aims it at the actor's target when that is a
   kind-13 flagged target in state 1. m comes in EDI; written as an
   ordinary parameter. */
void m1_HitFx155D10(M1HMdl741 *m, M1HAct741 *a, int mode)
{
    float v[4];
    void *fx;
    M1HTgt741 *t;

    if (mode != 2 && sub_00185420(m) >= 3)
        return;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    v[1] = sub_00145B60(m->p20 + 0x20);
    if (a->b020 & 1) {
        switch (mode) {
        case 0:  fx = m1_SpawnKindED630(4, 2, m->pos60, v, 5); break;
        case 1:  fx = m1_SpawnKindED630(4, 2, m->pos60, v, 8); break;
        default: fx = m1_SpawnKindED630(4, 2, m->pos60, v, 10); break;
        }
    } else {
        switch (mode) {
        case 0:  fx = m1_SpawnKindED630(4, 2, m->pos60, v, 4); break;
        case 1:  fx = m1_SpawnKindED630(4, 2, m->pos60, v, 7); break;
        default: fx = m1_SpawnKindED630(4, 2, m->pos60, v, 9); break;
        }
    }
    if (!fx)
        return;
    if (mode != 0 && mode != 1)
        return;
    sub_001854D0(fx, m);
    if (mode != 1)
        return;
    if (a->iF8 == mode) {
        t = a->t104;
        if ((t->flags0C & 1) && t->kind04 == 0xD) {
            sub_00185500(fx, t);
            return;
        }
    }
    sub_00185500(fx, 0);
}
