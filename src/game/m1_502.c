/* Area m1, file 502: spawn scene objects for script actors (0xA51C0). Names inferred. */
#include "m1_seq.h"
#include "m1_pool150.h"

extern void      *m1_coll42C8E4;
extern M1Pool150 *m1_poolB3ED530;      /* 32 entries */
extern M1Pool150 *m1_poolA3ED52C;      /* entry i holds the model of m1_handles423FEC[i] */
extern int32_t    m1_handles423FEC[16];
void sub_00053710(int k);
void sub_00053740(void);
void sub_00022380(M1Pool150 *o, M1Pool150 *model, void *coll);
void sub_0001E9B0(void *coll, M1Pool150 *o, int a, int b, int c);
void sub_0001EBF0(M1Pool150 *o, int k);
void sub_000F5D40(float *dst, const float *src);
void sub_000A1940(M1Actor260 *a, int k);
void m1_ApplyKindA4E50(void);
void sub_00083B70(float *a, float *b, int part);
void sub_00082D90(float (*box)[4], const float *a, const float *b);
void sub_001ADAF0(float *out, const float *a, const float *b);

/* 0xA51C0: for every active actor, claim a free pooled object and the model loaded for the actor's kind,
   build it (kinds 27/28/38/41/42/44-47/56/72/98-105/139 use variant 1, others the model's own), place it at
   the actor and compute the actor's world box corners. */
void m1_ActorsSpawnA51C0(void)
{
    void *coll = m1_coll42C8E4;
    M1Actor260 *a;
    int k;
    for (k = 0; k < 32; k++) {
        a = &m1_actors4242C0[k];
        if (a->flags00 < 0) {
            M1Pool150 *o = m1_poolB3ED530, *model;
            int i;
            float lo[4], hi[4];
            for (i = 0; i < 32; i++, o++)
                if (!(o->flags0C & 1))
                    break;
            if (i == 32)
                o = 0;
            a->obj120 = o;
            if (o == 0)
                goto next;
            for (i = 0; i < 16; i++)
                if (m1_handles423FEC[i] == a->kind04)
                    break;
            if (i == 16)
                goto next;
            model = &m1_poolA3ED52C[i];
            if (model == 0)
                goto next;
            sub_00053710(3);
            sub_00022380(a->obj120, model, coll);
            sub_00053740();
            switch (a->kind04) {
            case 27: case 28: case 38: case 41: case 42: case 44: case 45: case 46: case 47: case 56: case 72:
            case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 105: case 139:
                sub_0001E9B0(coll, a->obj120, 1, 5, 0x11);
                break;
            default:
                sub_0001E9B0(coll, a->obj120, a->obj120->i14C, 5, 0x11);
                break;
            }
            sub_0001EBF0(a->obj120, 2);
            a->obj120->flags0C |= 1;
            a->obj120->kind04 = 0xC;
            a->obj120->sub08 = a->kind04;
            a->obj120->i10 = 0;
            a->flags00 = (a->flags00 & 0x7FFFFFFE) | 1;
            sub_000F5D40(a->obj120->pos60, a->v70);
            sub_000F5D40(a->obj120->rot50, a->v80);
            sub_000A1940(a, -1);
            m1_ApplyKindA4E50();
            if (a->obj120->anim30 != 0)
                a->obj120->anim30->i08 = -1;
            sub_00083B70(hi, lo, a->obj120->rig20->partsBC[0]);
            sub_00082D90(a->box15C, hi, lo);
            for (i = 0; i < 8; i++)
                sub_001ADAF0(a->box1DC[i], a->box15C[i], a->v70);
            a->i25C = a->obj120->i14C;
        }
next:
        ;
    }
}
