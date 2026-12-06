/* Area m1, file 645: helper hit message (0x000FD420). Names inferred. */
#include <stdint.h>

typedef struct M1Helper645 {
    uint8_t  unk00[0x6C];
    int32_t  mode6C;        /* +0x6C */
    uint8_t  unk70[0x8C - 0x70];
    void    *body8C;        /* +0x8C */
    int32_t  link90;        /* +0x90 */
    uint8_t  unk94[0xD8 - 0x94];
    float    cool0D8;       /* +0xD8 */
} M1Helper645;
typedef struct M1Mgr645 { uint8_t unk000[0x8C]; int32_t id8C; uint8_t unk090[0x1C0 - 0x90]; int32_t busy1C0; } M1Mgr645;
typedef struct M1Msg645 { int32_t kind00; uint8_t unk04[8]; int32_t arg0C; } M1Msg645;
extern M1Helper645 *m1_helper3F611C;    /* 0x003F611C */
int   acb_GetBoss50(void *o);           /* 0x000F3B50 */
void  sub_000C75E0(void *o);
int   sub_00036750(void *o, int v);
void  sub_000F3BF0(void *o, int a, int b);
void  sub_000F3BF0b(void *o, int a, int b);   /* alias of 0x000F3BF0: keeps the kind-34 call apart */
M1Mgr645 *r4i_GetMgr(void);             /* 0x00100110 */
void  sub_00185540(int id);
/* regargs: v=EAX */
void  r2_PartCall3D10(int v);           /* 0x000FC6F0 */
void  r1g_ComboRequest(int a, int b);   /* 0x00025D50 */

/* 0x000FD420: hit message m for the helper (object o): ignored while the
   helper's cooldown runs or its body is not in state 2. Kinds 1-3, 29 and 32
   (32 after 0x000C75E0), 5, 11, 35 and 10 (not in mode 9; first clears the
   manager's busy effect and switches parts to 9) pass the message argument on;
   34 does so once, linking o. A handled hit starts a 0.5 cooldown and, for
   the combo kinds, a combo request. Returns 1 when handled. */
int m1_HelperHit0FD420(void *o, M1Msg645 *m)
{
    M1Helper645 *h = m1_helper3F611C;
    M1Mgr645 *g;
    void *b;

    if (h->cool0D8 > 0.0f)
        return 0;
    b = h->body8C;
    if (!b)
        for (;;) ;
    if (acb_GetBoss50(b) != 2)
        return 0;
    switch (m->kind00) {
    case 1: case 2: case 3: case 29: case 32:
        if (m->kind00 == 32)
            sub_000C75E0(o);
        break;
    case 34:
        if (h->link90 != 0)
            return 0;
        h->link90 = sub_00036750(o, 2);
        sub_000F3BF0b(o, m->arg0C, 1);
        goto done;
    case 10:
        if (h->mode6C == 9)
            return 0;
        g = r4i_GetMgr();
        if (g->busy1C0) {
            sub_00185540(g->id8C);
            g->busy1C0 = 0;
        }
        r2_PartCall3D10(9);
        break;
    case 5: case 11: case 35:
        break;
    default:
        return 0;
    }
    sub_000F3BF0(o, m->arg0C, 1);
done:
    h->cool0D8 = 0.5f;
    switch (m->kind00) {
    case 1: case 2: case 3: case 5: case 9: case 10: case 11: case 29: case 32: case 34: case 35:
        r1g_ComboRequest(1, 1);
        break;
    }
    return 1;
}
