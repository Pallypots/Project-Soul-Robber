/* Area m1, file 577: boss leap phases (0x001056B0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Jnt577 { uint8_t unk00[0x70]; float pos70[4]; } M1Jnt577;
typedef struct M1Obj577 { uint8_t unk00[0x60]; float pos60[4]; } M1Obj577;
typedef struct M1Ctx577 { uint8_t unk00[0x68]; float h68; } M1Ctx577;
typedef struct M1Scr577 { uint8_t unk000[0x1A8]; int16_t phase1A8; uint8_t unk1AA[2]; float t1AC; } M1Scr577;
typedef struct M1Ball577 { float c[3]; float r; } M1Ball577;

extern M1Scr577 *m1_scr3F6130;
extern M1Obj577 *g_playerObj;
extern float a50_frameUnits;              /* 0x0042C858 */
extern float a50_frameSeconds;            /* 0x0042C85C */
extern float a50_framesPerSecond;         /* 0x0042C964 */
extern float m1_pt3194C8[4];
float  sub_000F7C40(M1Obj577 *o, M1Obj577 *tgt, float rate);   /* turn toward, returns the angle left */
float  sub_000F7720(M1Obj577 *o, const float *pt);             /* signed angle to a point */
float  rfl_ActorHeading(M1Obj577 *o);                          /* 0x000F76B0 */
float  sub_001A3EE0(float a);                                  /* sin */
float  sub_001A3ED0(float a);                                  /* cos */
void   sub_001ADAF0(float *d, const float *a, const float *b); /* d = a + b */
M1Jnt577 *sub_0001D0F0(M1Obj577 *o, int joint);
M1Jnt577 *sub_0001D0F0L(M1Obj577 *o, int joint);              /* same function; alias keeps the two lookups apart */
void   sub_000F5D40(void *d, const void *s);                   /* vec4 copy */
int    sub_000F61D0(M1Obj577 *o, M1Ball577 *b, int a, float *out);
void   sub_00101280(int msg);
int    sub_000F5D00(M1Obj577 *o);
void   sub_00102F10(void);
void   b10_ScrApply1(void);                                    /* 0x00102F10 alias: keeps phase 1's own finish call */
void   sub_00105330(void);
__m128 sub_00102E30(void);                                     /* boss gap, XMM0 */

/* 0x001056B0 (stack args o ctx): phase 0 turns toward the player until
   lined up and close, then starts the leap (message 0x30); phase 1 turns,
   moves forward during the leap window, checks two joints against the
   arena, and on landing in range sends message 0 and goes to phase 2;
   phase 2 waits half a second. Any phase may finish through 0x102F10. */
void m1_BossLeap1056B0(M1Obj577 *o, M1Ctx577 *ctx)
{
    M1Scr577 *s = m1_scr3F6130;
    float *t;
    float k, v[4];
    M1Ball577 b;
    int j;

    switch (s->phase1A8) {
    case 0:
        k = a50_frameUnits * 0.06981317f;
        if (g_playerObj->pos60[1] > -30.0f)
            break;
        if (53.0f > _mm_cvtss_f32(sub_00102E30())) {
            k = sub_000F7C40(o, g_playerObj, k);
            if (0.13962634f > k && k > -0.13962634f) {
                sub_00101280(0x30);
                s->phase1A8++;
                s->t1AC = 0.0f;
                return;
            }
        } else
            sub_00105330();
        if (!(s->t1AC > 3.0f)) {
            s->t1AC += a50_frameSeconds;
            return;
        }
        if (!sub_000F5D00(o))
            return;
        break;
    case 1:
        t = &s->t1AC;
        if (*t > 0.01f && 2.21f > *t)
            sub_000F7C40(o, g_playerObj, a50_frameUnits * 0.0069813174f);
        k = sub_000F7720(o, m1_pt3194C8);
        if (2.2340214f > k && k > -2.2340214f && *t > 2.482f && 2.785f > *t) {
            v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 0.0f;
            k = rfl_ActorHeading(o);
            v[0] = sub_001A3EE0(k) * (83.0f / a50_framesPerSecond);
            v[2] = sub_001A3ED0(k) * (83.0f / a50_framesPerSecond);
            sub_001ADAF0(o->pos60, o->pos60, v);
        }
        if (*t > 2.349f && 2.855f > *t) {
            b.r = 22.2f;
            for (j = 0; j < 2; j++) {
                if (j == 0)
                    sub_000F5D40(&b, sub_0001D0F0(o, 0x26)->pos70);
                else if (j == 1)
                    sub_000F5D40(&b, sub_0001D0F0L(o, 0x21)->pos70);
                if (sub_000F61D0(o, &b, 0, v) != -1)
                    *t = 2.855f;
            }
        }
        *t += a50_frameSeconds;
        if (ctx->h68 > 1.295f && 1.985f > ctx->h68 && g_playerObj->pos60[1] > -30.0f) {
            sub_00101280(0);
            s->phase1A8 = 2;
            *t = 0.0f;
            return;
        }
        if (!sub_000F5D00(o))
            return;
        b10_ScrApply1();
        return;
    case 2:
        if (s->t1AC > 0.5f)
            break;
        s->t1AC += a50_frameSeconds;
        return;
    default:
        return;
    }
    sub_00102F10();
}
