/* Area m1, file 540: player grab/carry action state (0xC2BE0). Names inferred. */
#include <stdint.h>

/* Held object (0x10 = state bits: 0x04 hold, 0x80 busy, 0x200 broken). */
typedef struct M1Held540 { uint8_t unk00[0x10]; uint32_t bits10; } M1Held540;

typedef struct M1Player540 {
    uint8_t  unk000[0xE0];
    int32_t  stepE0;                  /* +0x0E0 */
    uint8_t  unk0E4[4];
    float    timerE8;                 /* +0x0E8 */
    union {                           /* +0x0EC */
        uint32_t actFlagsEC;
        uint8_t  actByteEC;           /* low byte: 0x40 = alternate effect */
    };
    uint8_t  unk0F0[0x110 - 0xF0];
    float    vel110[3];               /* +0x110 */
    uint8_t  unk11C[0x12C - 0x11C];
    int32_t  anim12C;                 /* +0x12C */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t flags150;                /* +0x150 */
    uint8_t  unk154[0x31C - 0x154];
    int32_t  slot31C;                 /* +0x31C */
    uint8_t  unk320[0x3A8 - 0x320];
    int32_t  kind3A8[0x60];           /* +0x3A8 */
    int32_t  item528[0x21];           /* +0x528 */
    int32_t  mode5AC;                 /* +0x5AC */
    uint8_t  unk5B0[0xEFC - 0x5B0];
    M1Held540 *held_EFC;              /* +0xEFC */
    uint8_t  unkF00[0xFA4 - 0xF00];
    int32_t  fFA4;                    /* +0xFA4 */
} M1Player540;

extern void *g_42C8EC;

int   m1_ActReady0CF070(M1Player540 *p);
void  sub_000BD4D0(M1Player540 *p, int mode);
void  sub_000CB990(M1Player540 *p, float t);
int   sub_000CF1A0(M1Player540 *p);
void  sub_000C44E0(M1Player540 *p);
void  sub_000CA400(M1Player540 *p);
void  sub_000C9B40(M1Player540 *p, int k);
int   m1_PadKeyCCD60(int pad, int mask, int edge);
void  m1_SceneFade0D4C10(void *s);
void  sub_000D45B0(void *s, int a, float b, float c);
void *r1d_NodeSpawnKey(int x, int y, int id);
int   r2d_ObjCompValue(M1Held540 *h, int k);
void  sub_00034F00(void *node, M1Held540 *h, int v);
void  sub_000338A0(void *node);
void  m1_SendActionC2AA0(int k, M1Player540 *p, int v);   /* regargs: k=EAX p=ECX */
int   m1_ActionReady0C9CE0(M1Player540 *p);
void  sub_000C9D20(M1Player540 *p);
int   sub_000CBC00(M1Player540 *p);
void  m1_PlayerReset0C03E0(void);

/* 0x000C2BE0: stop, then by step: 0 starts (mode 0x21+ when the slot item is kind 1, else
   anim 2/9 by 0xCF1A0), 1 waits, 4 waits for the button, 8 picks the held object up (effect
   0x1F/0x20, action 0xE; broken -> mode 0x2D) or ends (anim 0x15, step 0x20), 9 drops the
   hold bit (mode 0x29 via 0xCBC00), 10/11 carry (throw action 0xF, put-down 0xE after 32
   units), 32/33 finish. (regargs: none) */
void m1_GrabStateC2BE0(M1Player540 *p)
{
    M1Held540 *h;
    void *n;
    uint32_t b;
    uint8_t alt = 0x40;

    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    switch (p->stepE0) {
    case 0:
        if (p->kind3A8[p->item528[p->slot31C]] == 1) {
            p->flags150 |= 0x40;
            sub_000BD4D0(p, p->mode5AC + 0x21);
            return;
        }
        p->flags150 |= 0x18000001;
        sub_000CB990(p, 4.0f);
        if (sub_000CF1A0(p) > 0) {
            p->anim12C = 2;
            p->stepE0 = 4;
        } else {
            p->stepE0++;
            p->anim12C = 9;
        }
        p->timerE8 = 0.0f;
        sub_000C44E0(p);
        sub_000CA400(p);
        /* fall through */
    case 1:
        if (m1_ActReady0CF070(p)) p->stepE0 = 4;
        return;
    case 4:
        if (m1_PadKeyCCD60(0, 1, 1)) return;
        sub_000C9B40(p, 1);
        p->flags150 &= ~0x20000000u;
        p->anim12C = 0x13;
        p->stepE0 = 8;
        return;
    case 8:
        if (p->held_EFC) {
            m1_SceneFade0D4C10(g_42C8EC);
            sub_000D45B0(g_42C8EC, 0, 1.0f, -1.0f);
            p->fFA4 = 1;
            p->anim12C = 0x16;
            n = r1d_NodeSpawnKey(1, -1, ((p->actByteEC & *(volatile uint8_t *)&alt) != 0) + 0x1F);
            sub_00034F00(n, p->held_EFC, r2d_ObjCompValue(p->held_EFC, 0));
            sub_000338A0(n);
            m1_SendActionC2AA0(0xE, p, 0);
            if (p->held_EFC->bits10 & 0x200) {
                sub_000BD4D0(p, 0x2D);
                return;
            }
            p->stepE0++;
            return;
        }
        if (!m1_ActReady0CF070(p)) return;
        p->anim12C = 0x15;
        p->stepE0 = 0x20;
        return;
    case 9:
        h = p->held_EFC;
        b = h->bits10 & ~4u;
        h->bits10 = b;
        if ((int8_t)b >= 0 && sub_000CBC00(p) > 0) {
            sub_000BD4D0(p, 0x29);
            return;
        }
        p->anim12C = 0x16;
        p->stepE0++;
        return;
    case 10:
        if (m1_PadKeyCCD60(0, 0xB, 0) || m1_ActionReady0C9CE0(p) < 0) {
            p->anim12C = 0x15;
            p->stepE0 = 0x20;
            return;
        }
        if (m1_PadKeyCCD60(0, 1, 0)) {
            m1_SendActionC2AA0(0xF, p, 0);
            p->stepE0++;
            p->anim12C = 0x18;
            p->timerE8 = 0.0f;
            return;
        }
        if ((int8_t)p->held_EFC->bits10 < 0) return;
        p->stepE0 = 9;
        return;
    case 11:
        if (m1_PadKeyCCD60(0, 0xB, 0) || m1_ActionReady0C9CE0(p) < 0) {
            p->anim12C = 0x15;
            p->stepE0 = 0x20;
            return;
        }
        if (p->timerE8 > 32.0f) {
            m1_SendActionC2AA0(0xE, p, 0);
            p->stepE0--;
            p->anim12C = 0x16;
            return;
        }
        sub_000C9D20(p);
        return;
    case 0x20:
        if (p->held_EFC) m1_SendActionC2AA0(0x1A, p, 0);
        sub_000CA400(p);
        p->stepE0++;
        /* fall through */
    case 0x21:
        if (m1_ActReady0CF070(p)) m1_PlayerReset0C03E0();
        sub_000D45B0(g_42C8EC, 0, 0.0f, -1.0f);
        return;
    }
}
