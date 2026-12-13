/* Area ac0: camera target update (ac0_12). Names inferred. */
#include "ac0.h"

float r3c_ParamF171B90(Ac0Actor *a);              /* x87 float return */
void  m1_Forward0CF2C0(Ac0Actor *a, float *out);
void  r4e_VecScale4(float *d, const float *s, float k);
void  r4e_VecAdd4(float *d, const float *a, const float *b);
void  m1_CamLimits0BC1D0(int wide);
void  r2d_ObjTopA(void *obj, float *out);
void  r2d_ObjCompValue(void *obj, uint8_t **out);
void  m1_RaisedPosA1F50(void *obj, float *out);
void  m1_KindSlots0A2050(void *obj, uint8_t **out);
void  abc_SetPoint54(float *p);
void  abc_SetPoint90(float *p);

/* 0x000CB640: keep the lock-on selection pointing at the current target
   (re-find it in the order list when the option byte is clear), then aim the
   camera: with no targets, look 10 x param ahead of Jack (height -11.25) and
   set the narrow limits; otherwise take the target's points by kind (1: the
   fixed point at +0x5B0; 6: top only; 12: raised point and part +0x70;
   10/11 and others: the model origin lowered by 11.25; the rest: top and
   part +0x70), hand them to the camera, copy them into Jack's position and
   look point, set the limits from flag 0x20000000 and remember the target.
   Also known as sub_000CB640. */
void ac0_CamTarget0CB640(Ac0Actor *a)
{
    float pt[3][4];
    uint8_t *part;
    int32_t tgt;
    int32_t e, i;

    pt[0][0] = 0.0f; pt[0][1] = 0.0f; pt[0][2] = 0.0f; pt[0][3] = 1.0f;
    pt[1][0] = 0.0f; pt[1][1] = 0.0f; pt[1][2] = 0.0f; pt[1][3] = 1.0f;
    pt[2][0] = 0.0f; pt[2][1] = 0.0f; pt[2][2] = 0.0f; pt[2][3] = 1.0f;
    if (!(a->flags150 & 0x10000000)) {
        if (g_ac0_413144 != 0) {
            a->cycIndex = 0;
        } else {
            e = a->cycOrder[a->cycIndex];
            if (a->cycKind[e] != 1 && a->cycValue != 0 && a->cycValue != a->cycVal[e]) {
                a->cycIndex = 0;
                for (i = 0; i < a->cycCount; i++) {
                    if (a->cycValue == a->cycVal[a->cycOrder[i]]) {
                        a->cycIndex = i;
                        break;
                    }
                }
            }
        }
    }
    e = a->cycOrder[a->cycIndex];
    if (a->cycCount == 0) {
        float k = r3c_ParamF171B90(a) * 10.0f;
        m1_Forward0CF2C0(a, a->pos24);
        r4e_VecScale4(a->pos24, a->pos24, k);
        a->pos24[1] = -11.25f;
        r4e_VecAdd4(a->pos24, a->pos24, (float *)(a->subFD8 + 0x60));
        ac0_VecCopy(a->look34, a->pos24);
        a->cycValue = 0;
        m1_CamLimits0BC1D0(0);
        return;
    }
    switch (a->cycKind[e]) {
    case 1:
        tgt = 0;
        ac0_VecCopy(pt[0], a->vec5B0);
        ac0_VecCopy(pt[1], a->vec5B0);
        ac0_VecCopy(pt[2], pt[1]);
        break;
    case 2: case 3: case 4: case 5: case 7: case 8: case 9:
        tgt = a->cycVal[e];
        r2d_ObjTopA((void *)tgt, pt[0]);
        ac0_VecCopy(pt[1], pt[0]);
        part = 0;
        r2d_ObjCompValue((void *)tgt, &part);
        ac0_VecCopy(pt[2], part + 0x70);
        break;
    case 6:
        tgt = a->cycVal[e];
        r2d_ObjTopA((void *)tgt, pt[0]);
        ac0_VecCopy(pt[1], pt[0]);
        ac0_VecCopy(pt[2], pt[1]);
        break;
    case 12:
        tgt = a->cycVal[e];
        m1_RaisedPosA1F50((void *)tgt, pt[0]);
        ac0_VecCopy(pt[1], pt[0]);
        part = 0;
        m1_KindSlots0A2050((void *)tgt, &part);
        ac0_VecCopy(pt[2], part + 0x70);
        break;
    default:
        tgt = a->cycVal[e];
        ac0_VecCopy(pt[0], *(uint8_t **)((uint8_t *)tgt + 0x20) + 0x30);
        ac0_VecCopy(pt[1], pt[0]);
        ac0_VecCopy(pt[2], pt[1]);
        pt[0][1] -= 11.25f;
        pt[0][3] = 1.0f;
        break;
    }
    abc_SetPoint54(pt[1]);
    abc_SetPoint90(pt[0]);
    ac0_VecCopy(a->pos24, pt[0]);
    ac0_VecCopy(a->look34, pt[2]);
    if (a->flags150 & 0x20000000) {
        m1_CamLimits0BC1D0(0);
    } else {
        int32_t volatile one = 1;   /* stops cl turning the bit test into a shift */
        m1_CamLimits0BC1D0(one);
    }
    a->cycValue = tgt;
}
