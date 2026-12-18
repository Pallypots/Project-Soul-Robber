/* Area r4e, file 31: blended bone matrix (0x001AF660). Names inferred.
   When the animation has a second track, the bone rotation is a slerp
   between the two tracks' key rotations (unit quaternions) at the blend
   ratio, the position is a lerp, and the result is multiplied into out.
   Without the second track out just takes the first track's matrix. */
#include <stdint.h>

typedef struct R4eAnimDef31 {
    uint8_t  _00[0xBC];
    uint8_t  mode;               /* +0xBC bit 1: blend with the second track */
    uint8_t  _bd[0xCC - 0xBD];
    uint32_t blendLen;           /* +0xCC */
    uint32_t blendPos;           /* +0xD0 */
} R4eAnimDef31;
typedef struct R4eAnim31 {
    uint8_t       _000[0xB4];
    R4eAnimDef31 *def;           /* +0xB4 */
    uint8_t       _0b8[4];
    void         *keys;          /* +0xBC */
    uint8_t      *key;           /* +0xC0 current key: +0x10 matrix, +0x40 position */
    uint8_t       _0c4[0xD8 - 0xC4];
    uint8_t      *key2;          /* +0xD8 */
    uint8_t       _0dc[0x120 - 0xDC];
    float         pos[4];        /* +0x120 */
} R4eAnim31;

void  r4e_MatIdentity(float *m);
void  r4e_QuatFromMat1AF0A0(float *q, const float *m);       /* regarg m=ESI */
void  r4e_QuatFromMat1AF0A0b(float *q, const float *m);      /* same; keeps this call apart */
void  r4e_VecMul4(float *d, const float *a, const float *b);
float r4e_Sqrtf1A3F50(float x);
void  r4e_VecScale4(float *d, const float *s, float k);
void  sub_001AF3F0(float *d, const float *a, const float *b, float t);   /* slerp; regargs d=EBX a=EDI b=ESI */
void  r4e_VecLerp(float *d, float t, const float *a, const float *b);   /* regargs a=ESI b=EAX */
void  r4e_Vec3Copy1ADB40(float *d, const float *s);
void  r4e_Vec4Copy0F5D40(float *d, const float *s);
void  r4e_MatMul1AD7C0(float *d, const float *a, const float *b);

void r4e_BoneBlend1AF660(float *out, R4eAnim31 *a)
{
    volatile uint32_t v;                 /* unsigned converts keep test+jge */
    uint8_t which;                       /* which rotation was missing: 1 first, 2 second */
    float t, n;
    float q[4], sq[4], pos[4], qa[4], m[16], qb[4];
    volatile float two = 2.0f;            /* keeps the x * 2 multiplies */
    float x, y, z, w, x2, y2, z2, xx, xy, xz, yy, yz, zz, wx, wy, wz;

    r4e_MatIdentity(m);
    which = 0;
    if (a->def->mode & 2) {
        v = a->def->blendPos;
        t = (float)v;
        v = a->def->blendLen;
        t = t / (float)v;
        if (a->key) {
            r4e_QuatFromMat1AF0A0(q, (float *)(a->key + 0x10));
        } else {
            q[0] = -1.0f;
            q[1] = 0.0f;
            q[2] = 0.0f;
            q[3] = 0.0f;
            which = 1;
        }
        r4e_VecMul4(sq, q, q);
        n = r4e_Sqrtf1A3F50(sq[3] + sq[2] + sq[1] + sq[0]);
        r4e_VecScale4(qa, q, 1.0f / n);
        if (a->key2) {
            r4e_QuatFromMat1AF0A0b(q, (float *)(a->key2 + 0x10));
        } else {
            r4e_MatIdentity(m);
            r4e_QuatFromMat1AF0A0(q, m);
            which = 2;
        }
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        r4e_VecMul4(sq, q, q);
        n = r4e_Sqrtf1A3F50(sq[3] + sq[2] + sq[1] + sq[0]);
        r4e_VecScale4(qb, q, 1.0f / n);
        sub_001AF3F0(q, qa, qb, t);
        r4e_VecMul4(sq, q, q);
        n = r4e_Sqrtf1A3F50(sq[3] + sq[2] + sq[1] + sq[0]);
        r4e_VecScale4(qa, q, 1.0f / n);
        switch (which) {
        case 0:
            if (a->keys == 0) {
                r4e_VecLerp(pos, t, a->pos, (float *)(a->key2 + 0x40));
                r4e_Vec3Copy1ADB40(a->pos, pos);
                a->pos[3] = 1.0f;
            } else {
                r4e_VecLerp(pos, t, (float *)(a->key + 0x40), (float *)(a->key2 + 0x40));
                r4e_Vec4Copy0F5D40(a->pos, pos);
            }
            break;
        case 1:
            r4e_VecLerp(pos, t, pos, (float *)(a->key2 + 0x40));
            break;
        case 2:
            r4e_VecLerp(pos, t, (float *)(a->key + 0x40), pos);
            break;
        }
        x = qa[0];
        y = qa[1];
        z = qa[2];
        w = qa[3];
        z2 = z * two;
        x2 = x * two;
        y2 = y * two;
        xz = x * z2;
        xx = x * x2;
        wx = w * x2;
        yz = y * z2;
        xy = x * y2;
        yy = y * y2;
        wy = w * y2;
        zz = z * z2;
        wz = w * z2;
        m[0] = yy + xx - 1.0f;
        m[1] = yz - wx;
        m[2] = wy + xz;
        m[4] = wx + yz;
        m[5] = zz + xx - 1.0f;
        m[3] = 0.0f;
        m[6] = wz - xy;
        m[7] = 0.0f;
        m[8] = wy - xz;
        m[9] = wz + xy;
        m[10] = 1.0f - (zz + yy);
        m[11] = 0.0f;
        r4e_Vec3Copy1ADB40(&m[12], pos);
        m[15] = 1.0f;
        r4e_MatMul1AD7C0(out, m, out);
    } else if (a->key) {
        r4e_MatMul1AD7C0(out, (float *)(a->key + 0x10), out);
    }
}
