/* Area m1, file 538: player ring-pick action state (0xC05B0). Names inferred. */
#include <stdint.h>

typedef struct M1Anim538 { uint8_t unk00[8]; int32_t move08; } M1Anim538;
typedef struct M1Model538 { uint8_t unk00[0x30]; M1Anim538 *anim30; uint8_t unk34[0x60 - 0x34]; float pos60[4]; } M1Model538;

typedef struct M1Player538 {
    uint8_t  unk000[0xD8];
    int32_t  linkD8;                  /* +0x0D8 */
    uint8_t  unk0DC[0xE0 - 0xDC];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[4];
    float    timerE8;                 /* +0x0E8 */
    uint32_t actFlagsEC;              /* +0x0EC bit 0x100 busy, 0x200 armed */
    uint8_t  unk0F0[0x12C - 0xF0];
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0x1C0 - 0x154];
    int32_t  f1C0;                    /* +0x1C0 */
    uint8_t  unk1C4[0x1D8 - 0x1C4];
    int32_t  variant1D8;              /* +0x1D8 */
    uint8_t  unk1DC[0x204 - 0x1DC];
    int32_t  f204;                    /* +0x204 */
    uint8_t  unk208[0xFD8 - 0x208];
    M1Model538 *model_FD8;            /* +0xFD8 */
} M1Player538;

extern uint8_t abc_ring420EC0[];

int   m1_ActReady0CF070(M1Player538 *p);
void  sub_000BD4D0(M1Player538 *p, int mode);
void  sub_000BD4D0b(M1Player538 *p, int mode);      /* same function, second name */
int   sub_000BC650(void *ring);
void  sub_000BC670(void *ring);
void  sub_000BC670b(void *ring);                    /* same function, second name */
void  sub_000BC670c(void *ring);                    /* same function, third name */
void  m1_RingClear0BC5F0(void *ring);
void  sub_000BC6B0(void *ring, int k);
void  m1_PlayerReset0C03E0(void);
int   aab_StatGet(M1Player538 *p, int stat);
void  sub_000CA400(M1Player538 *p);
void  sub_000C9B40(M1Player538 *p, int k);
void  sub_000C44E0(M1Player538 *p);
void  m1_AddSlotTotalCD830(M1Player538 *p, int k);
void  sub_000CD430(M1Player538 *p, int k);
void  sub_000CB990(M1Player538 *p, float t);
void  sub_000CCC50(M1Player538 *p, int k);
int   sub_000494D0(int id, const float *pos, int k);

/* 0x000C05B0: step 0 starts the pick (anim 0x10, flags), step 1 waits for the action
   (sound 0x45 when armed, anim 0x12) or gives up after 7 units, step 2 after 14 units acts
   on the ring result (2 arm/cancel, 14 leave to mode 0x28, 36 mode 0xB, 46-49 mode 0x13+
   variant, 50 finish) and otherwise waits for the action to end. (regargs: none) */
void m1_RingPickC05B0(M1Player538 *p)
{
    switch (p->stepE0) {
    case 0:
        p->actFlagsEC |= 0x100;
        p->flags150 |= 0x10000000;
        p->model_FD8->anim30->move08 = -1;
        p->anim12C = 0x10;
        sub_000C9B40(p, 0);
        sub_000CB990(p, 4.0f);
        sub_000CCC50(p, 0);
        sub_000C44E0(p);
        break;
    case 1:
        if (m1_ActReady0CF070(p)) {
            if (p->actFlagsEC & 0x200) sub_000494D0(0x45, p->model_FD8->pos60, 0);
            p->anim12C = 0x12;
            break;
        }
        if (!(p->timerE8 >= 7.0f)) goto done;
    stop:
        sub_000CD430(p, 1);
        m1_AddSlotTotalCD830(p, 0);
        return;
    case 2:
        if (!(p->timerE8 >= 14.0f)) goto stop;
        switch (sub_000BC650(abc_ring420EC0)) {
        case 2:
            if (p->f204 == 0) {
                if (!(p->actFlagsEC & 0x200)) {
                    p->linkD8 = -1;
                    sub_000BD4D0(p, 0x25);
                    p->actFlagsEC |= 0x200;
                    m1_RingClear0BC5F0(abc_ring420EC0);
                    sub_000BC6B0(abc_ring420EC0, 1);
                    return;
                }
                if (aab_StatGet(p, 4) >= 1) {
                    sub_000BD4D0(p, 0x26);
                    return;
                }
                if (!m1_ActReady0CF070(p)) return;
                m1_PlayerReset0C03E0();
                return;
            }
            sub_000BD4D0(p, 0x2C);
            return;
        case 14:
            sub_000BD4D0(p, 0x28);
            p->flags150 &= ~0x20000000u;
            p->anim12C = 0x13;
            p->stepE0 = 8;
            sub_000CA400(p);
            sub_000C9B40(p, 1);
            sub_000C44E0(p);
            sub_000BC670(abc_ring420EC0);
            m1_AddSlotTotalCD830(p, 0);
            return;
        case 50:
            m1_PlayerReset0C03E0();
            p->f1C0 = 0;
            p->flags150 |= 0x80000000u;
            sub_000BC670(abc_ring420EC0);
            m1_AddSlotTotalCD830(p, 0);
            return;
        case 46:
        case 47:
        case 48:
        case 49:
            m1_PlayerReset0C03E0();
            sub_000BD4D0(p, p->variant1D8 + 0x13);
            sub_000BC670(abc_ring420EC0);
            m1_AddSlotTotalCD830(p, 0);
            return;
        case 36:
            m1_PlayerReset0C03E0();
            sub_000BD4D0b(p, 0xB);
            sub_000BC670c(abc_ring420EC0);
            m1_AddSlotTotalCD830(p, 0);
            return;
        default:
            if (m1_ActReady0CF070(p)) {
                m1_PlayerReset0C03E0();
                sub_000BC670b(abc_ring420EC0);
                m1_AddSlotTotalCD830(p, 0);
                return;
            }
            sub_000CD430(p, 1);
            return;
        }
    default:
        goto done;
    }
    p->stepE0++;
    p->timerE8 = 0.0f;
done:
    m1_AddSlotTotalCD830(p, 0);
}
