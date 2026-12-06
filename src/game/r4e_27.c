/* Area r4e, file 27: bone key sampling (0x001AFFF0). Names inferred. */
#include "r4e.h"

extern const float r4e_rest367DF8[4];    /* 0x00367DF8 rest rotation (-1, 0, 0, 0) */
extern const float r4e_zero367E08[4];    /* 0x00367E08 */
extern const float r4e_one367E18[4];     /* 0x00367E18 */
extern const float r1i_vec3781A8[4];     /* 0x003781A8 (0, 0, 0, 1) */
extern float       aac_g40F130[4];       /* 0x0040F130 last sampled position */
extern float       aac_g40F140[4];       /* 0x0040F140 last blend target position */
void sub_000F5D40(void *d, const void *s);                       /* 16-byte copy */
void r6_Mat1ADB40(float *dst, const float *src);                 /* 0x001ADB40 */
void sub_001AF660(R4eBoneAnim *d, R4eBoneAnim *s);
/* regargs: out=EAX */
void sub_001AFAF0(float *out, const uint8_t *k0, const uint8_t *k1, uint32_t flags, float t);
/* regargs: out=EBX a=EDI b=ESI (quaternion slerp) */
void sub_001AF3F0(float *out, const float *a, const float *b, float t);
/* regargs: m=ESI rot=EDI order=EBX (euler angles to matrix) */
void sub_001AEAF0(float (*m)[4], const float *rot, uint32_t order);

/* 0x001AFFF0: sample bone b's key track at its current key (rotation,
   position and scale; the key holds 1 + extra channel slots), blend toward
   the second track by the motion's frame fraction when one is active, keep
   the result in the bone and rebuild its local matrix: rotation from the
   quaternion (flag 1) or euler angles (flag 2), rows scaled, then
   0x001AF660. */
void r4e_BoneSample(R4eBoneAnim *b)
{
    uint32_t mask;
    uint32_t sixteen;
    int n;
    uint8_t *k0, *k1;
    float t;
    float rot[4], pos[4], scl[4], d[4];
    float m[4][4];
    float rot2[4], pos2[4], scl2[4];
    float xz2, zz2, wx2, xx2, yz2, xy2, yy2, wy2, wz2, x2, y2, z2;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */

    mask = 0;
    sub_000F5D40(rot, r4e_rest367DF8);
    sub_000F5D40(pos, r4e_zero367E08);
    sub_000F5D40(scl, r4e_one367E18);
    if (b->keysBC != 0) {
        mask = b->trackC0->flags08;
        sixteen = mask & 0x10;
        n = 1;
        if (sixteen == 0) {
            if (mask & 1)
                n = 2;
            else if (mask & 2) {
                sub_000F5D40(rot, r4e_zero367E08);
                n = 2;
            }
            if (mask & 4)
                n++;
            if (mask & 8)
                n++;
        }
        k0 = b->keysBC + b->keyCC * n * 16;
        if (b->trackC0->mode04 == 1)
            k1 = k0;
        else
            k1 = b->keysBC + (b->keyCC + 1) * n * 16;
        if (sixteen)
            t = b->timeD0 / (float)*(uint16_t *)k0;
        else
            t = b->timeD0 / (float)*(uint32_t *)k0;
        sub_001AFAF0(rot, k0, k1, mask, t);
        sub_000F5D40(aac_g40F130, pos);
        b->mask11C = mask;
    } else if (b->motionB4->flagsBC & 2) {
        if (b->blendD4 != 0) {
            sub_000F5D40(rot, b->rotEC);
            b->posFC[3] = 0.0f;
            sub_000F5D40(pos, b->posFC);
            sub_000F5D40(scl, b->scl10C);
            sub_000F5D40(aac_g40F130, pos);
        } else {
            sub_000F5D40(rot, r4e_rest367DF8);
            sub_000F5D40(pos, r4e_zero367E08);
            sub_000F5D40(scl, r4e_one367E18);
        }
    }
    if (b->motionB4->flagsBC & 2) {
        sub_000F5D40(rot2, (b->trackC0->flags08 & 1) ? r4e_rest367DF8 : r4e_zero367E08);
        sub_000F5D40(pos2, r4e_zero367E08);
        sub_000F5D40(scl2, r4e_one367E18);
        if (b->blendD4 != 0) {
            mask = b->trackD8->flags08;
            if (mask & 0x10)
                t = b->timeE8 / (float)*(uint16_t *)b->keyDC;
            else
                t = b->timeE8 / (float)*(uint32_t *)b->keyDC;
            sub_001AFAF0(rot2, b->keyDC, b->keyE0, mask, t);
        }
        t = (float)(uint32_t)b->motionB4->frameD0 / (float)(uint32_t)b->motionB4->framesCC;
        if (mask & 1) {
            sub_001AF3F0(rot, rot, rot2, t);
        } else if (mask & 2) {
            r4e_VecSub4(d, rot2, rot);
            r4e_VecScale4(d, d, t);
            r4e_VecAdd4(rot, d, rot);
        }
        r4e_VecSub4(d, pos2, pos);
        r4e_VecScale4(d, d, t);
        r4e_VecAdd4(pos, d, pos);
        r4e_VecSub4(d, scl2, scl);
        r4e_VecScale4(d, d, t);
        r4e_VecAdd4(scl, d, scl);
        sub_000F5D40(aac_g40F140, pos2);
    }
    sub_000F5D40(b->rotEC, rot);
    sub_000F5D40(b->posFC, pos);
    sub_000F5D40(b->scl10C, scl);
    if (mask & 1) {
        two = 2.0f;
        x2 = rot[0] * two;
        y2 = rot[1] * two;
        z2 = rot[2] * two;
        xz2 = rot[0] * z2;
        zz2 = rot[2] * z2;
        wx2 = rot[3] * x2;
        xx2 = rot[0] * x2;
        yz2 = rot[1] * z2;
        xy2 = rot[0] * y2;
        yy2 = rot[1] * y2;
        wy2 = rot[3] * y2;
        wz2 = rot[3] * z2;
        m[0][0] = yy2 + xx2 - 1.0f;
        m[0][1] = yz2 - wx2;
        m[0][2] = wy2 + xz2;
        m[0][3] = 0.0f;
        m[1][0] = wx2 + yz2;
        m[1][1] = zz2 + xx2 - 1.0f;
        m[1][2] = wz2 - xy2;
        m[1][3] = 0.0f;
        m[2][0] = wy2 - xz2;
        m[2][1] = wz2 + xy2;
        m[2][2] = 1.0f - (zz2 + yy2);
        m[2][3] = 0.0f;
    } else if (mask & 2) {
        sub_000F5D40(m[3], r1i_vec3781A8);
        sub_001AEAF0(m, rot, mask & 0x70000);
    } else {
        r4e_MatIdentity(m[0]);
    }
    r6_Mat1ADB40(b->m[3], pos);
    r4e_VecScale4(b->m[0], m[0], scl[0]);
    r4e_VecScale4(b->m[1], m[1], scl[1]);
    r4e_VecScale4(b->m[2], m[2], scl[2]);
    sub_001AF660(b, b);
}
