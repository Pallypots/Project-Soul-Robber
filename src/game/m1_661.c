/* Area m1, file 661: carry-and-drop sequence (0x0012C500). Names inferred. */
#include <stdint.h>

typedef struct M1CdLink661 { uint8_t unk00[0x60]; float pos60[4]; } M1CdLink661;
typedef struct M1CdT661 {
    uint8_t      unk00[8];
    M1CdLink661 *link08;    /* +0x08 */
    float        blend0C;   /* +0x0C */
    uint8_t      unk10[0x10];
    float        v20[4];    /* +0x20 */
} M1CdT661;
typedef struct M1CdO661 {
    uint8_t   unk00[0x58];
    int32_t   step58;       /* +0x58 */
    uint8_t   unk5C[0x74 - 0x5C];
    float     wait74;       /* +0x74 */
    uint8_t   unk78[0x278 - 0x78];
    M1CdT661 *t278;         /* +0x278 */
} M1CdO661;
typedef struct M1CdE661 {
    uint8_t unk00[0x30];
    void   *anim30;         /* +0x30 */
    uint8_t unk34[0x60 - 0x34];
    float   pos60[4];       /* +0x60 */
} M1CdE661;
extern float m1_frameUnits42C858;
extern float m1_frameRate42C85C;
extern float m1_fps42C964;
int  sub_000833E0(void *anim);
void sub_001ADBA0(float *d, const float *s, float k);
void rtc_RecMatrixApply(void *rec, const float *v);
void sub_001456E0(M1CdE661 *e, M1CdO661 *o, int st, int k);
void r2_BodySetMotionC(M1CdO661 *o, int a, float b, int c, float t);  /* regargs: o=EAX */
void sub_000F5D40(void *d, const void *s);
void sub_00145F40(void *o, int bone, float *m);
void r4e_VecLerp3(float *d, const float *a, const float *b, float t);
void r4_LinkSetMatrix(void *link, const float *m);
void sub_000ED780(void *o);

/* 0x0012C500: o carries e's link through five steps: 0 grows the link in
   (scale up to 1) until e's animation ends, 1 sets state 0x19 and the
   motion and waits 10 frames, 2 remembers e's position and waits 3 more,
   3 eases the link from bone 0x11 to its own spot over half a second, 4
   destroys the link and e. */
void m1_CarryDrop12C500(M1CdE661 *e, M1CdO661 *o)
{
    float v[4];
    float m[16];
    M1CdT661 *t;

    v[0] = 1.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;
    t = o->t278;
    switch (o->step58) {
    case 0:
        if (sub_000833E0(e->anim30) == 0) {
            if (o->step58 == 0) {
                t->blend0C = m1_frameUnits42C858 * 0.0125000002f + t->blend0C;
                if (t->blend0C > 1.0f)
                    t->blend0C = 1.0f;
                sub_001ADBA0(v, v, t->blend0C);
                rtc_RecMatrixApply(t->link08, v);
            }
            return;
        }
        o->step58++;
    case 1:
        sub_001456E0(e, o, 0x19, 0);
        r2_BodySetMotionC(o, 0, m1_frameRate42C85C * -40.0f, 0, m1_frameUnits42C858 * 0.0333333351f);
        o->wait74 = m1_frameRate42C85C * 10.0f;
        o->step58++;
        return;
    case 2:
        if (0.0f < o->wait74)
            return;
        o->wait74 = 3.0f;
        sub_000F5D40(t->v20, e->pos60);
        t->blend0C = 0.0f;
        o->step58++;
        return;
    case 3:
        if (0.0f >= o->wait74) {
            o->step58 = 4;
            return;
        }
        sub_00145F40(e, 0x11, m);
        r4e_VecLerp3(&m[12], &m[12], t->link08->pos60, t->blend0C);
        r4_LinkSetMatrix(t->link08, m);
        t->blend0C = 1.0f / (m1_fps42C964 * 0.5f) + t->blend0C;
        if (t->blend0C > 1.0f)
            t->blend0C = 1.0f;
        return;
    case 4:
        sub_000ED780(t->link08);
        t->link08 = 0;
        sub_000ED780(e);
        return;
    }
}
