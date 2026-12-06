/* Area m1, file 536: player timed action sequence (0xBEF80). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1MotRec536 { uint8_t unk00[0x10]; float len10; } M1MotRec536;   /* motion record; +0x10 length */
typedef struct M1Anim536 { uint8_t unk00[8]; int32_t move08; uint8_t unk0C[8]; void *clip14; } M1Anim536;
typedef struct M1Model536 { uint8_t unk00[0x30]; M1Anim536 *anim30; } M1Model536;

/* Effect request passed to 0xEE010 (0x30 bytes). */
typedef struct M1FxReq536 {
    int32_t  kind;           /* +0x00 */
    int32_t  i04;            /* +0x04 */
    int32_t  i08;            /* +0x08 */
    float    f0C;            /* +0x0C */
    float    a10[4];         /* +0x10 */
    float    b20[4];         /* +0x20 */
} M1FxReq536;

typedef struct M1Player536 {
    uint8_t  unk000[0xE0];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[4];
    float    timerE8;                 /* +0x0E8 */
    uint8_t  unk0EC[0x110 - 0xEC];
    float    vel110[3];               /* +0x110 */
    uint8_t  unk11C[0x12C - 0x11C];
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0xD44 - 0x154];
    float    waitD44;                 /* +0xD44 */
    uint8_t  unkD48[0xD5C - 0xD48];
    void    *fxD5C;                   /* +0xD5C */
    uint8_t  unkD60[0xFD8 - 0xD60];
    M1Model536 *model_FD8;            /* +0xFD8 */
} M1Player536;

extern float m1_frameTime42C858;

int   m1_ActReady0CF070(M1Player536 *p);
void  sub_000CFF90(M1Player536 *p, int k, float t);
void  sub_000CCC50(M1Player536 *p, int k);
int   sub_000CCCE0(M1Player536 *p, int k);
int   sub_000CF1A0(M1Player536 *p);
void  sub_000BD4D0(M1Player536 *p, int mode);
void  sub_000BD4D0b(M1Player536 *p, int mode);    /* same function, second name */
M1MotRec536 *sub_00083120(M1Anim536 *a, int move);
void  sub_001AEDD0(void *clip, float len);
void  sub_000F5D40(float *d, const float *s);
void  sub_000EE010(void *fx, M1FxReq536 *req);

/* 0x000BEF80: stop, then by step: 0 start (flags 0x28042001, anim 0x6F, 0xCFF90 with 20),
   1 when ready wait 120 (anim 0x70), 2 count the wait down (twice as fast while 0xCCCE0
   holds, with the clip at double length) and at 0 play anim 0x71 (step 3), 3 after 10
   units release effect 0xD5C with request 0x2D, 4 when ready leave to mode 0x1D (flag
   0x10000) or 7/1 by 0xCF1A0. (regargs: none) */
void m1_PlayerSeqBEF80(M1Player536 *p)
{
    float a[4];
    M1FxReq536 r;

    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    switch (p->stepE0) {
    case 0:
        p->flags150 |= 0x28042001;
        p->anim12C = 0x6F;
        sub_000CFF90(p, 1, 20.0f);
        p->stepE0++;
        return;
    case 1:
        if (!m1_ActReady0CF070(p)) return;
        p->stepE0++;
        p->waitD44 = 120.0f;
        p->anim12C = 0x70;
        sub_000CCC50(p, 0);
        return;
    case 2:
        if (0.0f >= p->waitD44) {
            p->waitD44 = 0.0f;
            p->anim12C = 0x71;
            p->timerE8 = 0.0f;
            p->stepE0 = 3;
            sub_001AEDD0(p->model_FD8->anim30->clip14,
                         sub_00083120(p->model_FD8->anim30, p->model_FD8->anim30->move08)->len10);
            return;
        }
        p->waitD44 -= m1_frameTime42C858;
        if (sub_000CCCE0(p, 0)) {
            sub_001AEDD0(p->model_FD8->anim30->clip14,
                         _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(
                             sub_00083120(p->model_FD8->anim30, p->model_FD8->anim30->move08)->len10),
                             _mm_set_ss(2.0f))));
            p->waitD44 -= _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameTime42C858), _mm_set_ss(2.0f)));
            return;
        }
        sub_001AEDD0(p->model_FD8->anim30->clip14,
                     sub_00083120(p->model_FD8->anim30, p->model_FD8->anim30->move08)->len10);
        return;
    case 3:
        if (!(p->timerE8 >= 10.0f)) return;
        if (p->fxD5C) {
            a[0] = 0.0f;
            a[1] = 0.0f;
            a[2] = 0.0f;
            a[3] = 1.0f;
            r.kind = 0x2D;
            r.f0C = 0.0f;
            r.i08 = 0;
            r.i04 = 0;
            sub_000F5D40(r.a10, a);
            sub_000F5D40(r.b20, a);
            sub_000EE010(p->fxD5C, &r);
            p->fxD5C = 0;
        }
        p->stepE0++;
        return;
    case 4:
        if (!m1_ActReady0CF070(p)) return;
        if (!(p->flags150 & 0x10000)) {
            p->flags150 &= 0xFFFBDFFF;
            p->anim12C = 0;
            if (sub_000CF1A0(p) > 0) sub_000BD4D0(p, 7);
            else sub_000BD4D0b(p, 1);
            return;
        }
        sub_000BD4D0(p, 0x1D);
        return;
    }
}
