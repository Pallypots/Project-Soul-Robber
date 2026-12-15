/* Area m1, file 714: player hit/reaction message handler (0x000F8330). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M1rMsg {
    int32_t kind00;            /* message kind 1..42 */
    uint8_t unk04[4];
    int32_t strong08;          /* kind 5: strong hit */
    int32_t arg0C;             /* passed to 0x000F69A0 */
    uint8_t unk10[0x10];
    float   dir20[4];          /* kind 42: push direction */
} M1rMsg;
typedef struct M1rSrc {
    uint8_t  unk00[8];
    int32_t  type08;           /* 3 = player, 4/5 = other owners */
    uint8_t  unk0C[4];
    uint32_t flags10;
    uint8_t  unk14[0x60 - 0x14];
    float    pos60[4];
} M1rSrc;
typedef struct M1rMot { uint8_t unk00[0x10]; uint32_t flags10; } M1rMot;
typedef struct M1rPly {
    uint8_t  unk00[0x6C];
    int32_t  state6C;
    int32_t  prev70;
    uint8_t  unk74[0x8C - 0x74];
    M1rMot  *mot8C;
    uint8_t  unk90[4];
    void    *obj94;
    uint8_t  unk98[4];
    int32_t  mode9C;
    uint8_t  unkA0[4];
    int16_t  lockA4;
    uint8_t  unkA6[0xBC - 0xA6];
    int16_t  wBC;
    uint8_t  unkBE[0xF8 - 0xBE];
    int32_t  busyF8;
    uint8_t  unkFC[0x118 - 0xFC];
    float    vel118[4];
    uint8_t  unk128[4];
    int32_t  kind12C;
    float    wait130;
    int32_t  snd134;
    uint8_t  unk138[4];
    int32_t  snd13C;
} M1rPly;
typedef struct M1rHelper { uint8_t unk00[0xE8]; int32_t onE8; } M1rHelper;
typedef struct M1rGame { uint8_t unk00[0xAA]; int16_t pauseAA; } M1rGame;

extern M1rSrc *g_playerObj;

M1rPly    *sub_000FE3D0(void);
M1rPly    *sub_00100110(void);
M1rPly    *sub_000FBAF0(void);
int        sub_0019BE60(int flag);
int        sub_000F3B50(void *o);
M1rHelper *afc_GetHelper(void);
int        sub_000F7850(M1rPly *p);
void       sub_000F5EA0(float *v, float *a, float *b);
void       sub_000F5EA0b(float *v, float *a, float *b);   /* same function, separate call site */
void       sub_000F5D40(float *v, float *d);
void       sub_000F3D10(M1rMot *m, M1rPly *p, int state);
void       sub_000FB580(M1rSrc *e, int a);
void       sub_000F62C0(M1rPly *p, int state);
float      rfl_ActorHeading(M1rSrc *e);
float      sub_001A3EE0(float a);
float      sub_001A3ED0(float a);
void       sub_000F6AA0(M1rPly *p);
void       sub_000F69A0(int a);
void       sub_0001D700(void *o);
void       m1_PlFlag0FE540(int a);
void       sub_00048250(int snd);
void       m1_Reattach0F65E0(M1rPly *p);
void       sub_00025D50(int a, int b);

/* 0x000F8330: hands message m from source e to the player that owns it:
   checks the player can react, then switches by message kind to set the
   reaction state (0x000F3D10), knock-back or push vector; afterwards stops
   the player's sounds and rumbles the pad for the hit kinds. Returns 1 if
   the player reacted. */
int m1_PlyMsgF8330(M1rSrc *e, M1rMsg *m)
{
    M1rPly *p;
    volatile int st;        /* volatile keeps the two-sided 0x23..0x25 test */
    int ok = 0, k;
    float t;

    if (!e || e->type08 == 3)
        p = sub_000FE3D0();
    else if (e->type08 == 4)
        p = sub_00100110();
    else if (e->type08 == 5)
        p = sub_000FBAF0();
    else
        p = sub_000FE3D0();
    st = p->state6C;
    if (sub_0019BE60(0x10000))
        return 0;
    if (sub_000F3B50(e) != 2)
        return 0;
    if (p->lockA4 != 0)
        return 0;
    if (p->wait130 > 0.0f)
        return 0;
    if (e->type08 == 3 && m->kind00 != 0x23 && st >= 0x23 && st <= 0x25)
        return 0;
    if (!afc_GetHelper()->onE8)
        return 0;
    p->kind12C = m->kind00;
    if (sub_000F7850(p))
        return 0;
    switch (m->kind00) {
    case 1: case 10:
        sub_000F5EA0(p->vel118, e->pos60, g_playerObj->pos60);
        if (p->state6C == 0x14)
            goto done;
        k = 0x13;
        goto set;
    case 2:
        if (p->state6C == 0x14)
            goto done;
        k = 0x15;
        goto set;
    case 3:
        sub_000F3D10(p->mot8C, p, 0x14);
        p->wBC = 0;
        sub_000FB580(e, 0);
        goto done;
    case 35:
        sub_000F3D10(p->mot8C, p, 0x14);
        p->wBC = 0;
        sub_000FB580(e, 0);
        ok = 1;
        p->lockA4 = 1;
        p->mot8C->flags10 |= 0x44;
        p->mot8C->flags10 &= ~0x220;
        goto wait;
    case 34:
        if (p->state6C == 0x14)
            goto done;
        k = 0x12;
        goto set;
    case 5:
        if (e->type08 == 3) {
            if (st == 0x1F) {
                if (p->mode9C == 1 || p->mode9C == 2)
                    sub_000F62C0(p, 0x14);
            } else if (st == 0x25) {
                return 0;
            }
        }
        if (!m->strong08) {
            if (st == 0x15 || p->state6C == 0x14)
                goto done;
            k = 0x15;
            goto set;
        }
        if (p->state6C == 0x14)
            goto done;
        k = 0x14;
        goto set;
    case 29:
        t = rfl_ActorHeading(e);
        p->vel118[0] = sub_001A3EE0(t);
        p->vel118[2] = sub_001A3ED0(t);
        p->vel118[3] = 0.0f;
        p->vel118[1] = 0.0f;
        if (p->state6C == 0x14)
            goto done;
        k = 0x13;
        goto set;
    case 30: case 31:
        if (st == 0x1B)
            return 0;
        if (p->state6C == 0x14)
            goto done;
        k = 0x1B;
        goto set;
    case 32:
        if (st == 0x1A || p->state6C == 0x14)
            goto done;
        k = 0x1A;
        goto set;
    case 14: case 40:
        if (st == 0x16) {
            ok = 1;
            goto rumble;
        }
        sub_000F3D10(p->mot8C, p, 0x16);
        p->wBC = 0;
        ok = 1;
        goto post;
    case 26: case 27: case 28:
        sub_000F3D10(p->mot8C, p, 0x17);
        ok = 0;
        p->wBC = 0;
        goto post;
    case 42:
        sub_000F5D40(p->vel118, m->dir20);
        sub_000F3D10(p->mot8C, p, 0x18);
        p->wBC = 0;
        sub_000FB580(e, 0);
        ok = 1;
        goto post;
    case 11:
        if (p->state6C == 0x18)
            return 0;
        sub_000F5EA0b(p->vel118, e->pos60, g_playerObj->pos60);
        if (p->state6C == 0x14)
            goto done;
        k = 0x13;
    set:
        sub_000F3D10(p->mot8C, p, k);
        p->wBC = 0;
    case 12:
    done:
        ok = 1;
    wait:
        p->wait130 = 0.5f;
        break;
    default:
        return 0;
    }
post:
    if (p->prev70 == 0x1A && p->state6C != 0x1A)
        sub_000F6AA0(p);
    sub_000F69A0(m->arg0C);
    sub_0001D700(p->obj94);
    if (e->type08 == 3) {
        m1_PlFlag0FE540(0);
        e->flags10 = (e->flags10 & ~0x40) | 0x220;
    }
    if (p->snd134 != -1) {
        sub_00048250(p->snd134);
        p->snd134 = -1;
    }
    if (p->snd13C != -1) {
        sub_00048250(p->snd13C);
        p->snd13C = -1;
    }
    if (!p->busyF8 && !((M1rGame *)sub_000FE3D0())->pauseAA)
        m1_Reattach0F65E0(p);
    if (!ok)
        return ok;
rumble:
    switch (m->kind00) {
    case 1: case 2: case 3: case 5: case 7: case 9: case 10: case 11:
    case 29: case 32: case 34: case 35:
        sub_00025D50(1, 1);
        break;
    }
    return ok;
}
