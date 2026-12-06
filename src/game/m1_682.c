/* Area m1, file 682: helper state step (0x0FDD70). Names inferred. */
#include <stdint.h>

/* Per-file views. */
typedef struct M1Part682 {
    uint8_t  unk00[0x0C];
    uint8_t  flags0C;       /* +0x0C bit 0 alive */
    uint8_t  unk0D[0x10 - 0x0D];
    uint32_t flags10;       /* +0x10 bit 3 */
    uint8_t  unk14[0x54 - 0x14];
    int32_t  i54;           /* +0x54 */
} M1Part682;
typedef struct M1Helper682 {
    uint8_t    unk000[0x8C];
    void      *p8C;         /* +0x8C */
    uint8_t    unk090[0x98 - 0x90];
    float      pos98[4];    /* +0x98 */
    uint8_t    unk0A8[0xB4 - 0xA8];
    M1Part682 *parts[3];    /* +0xB4 */
    uint8_t    unk0C0[0xC4 - 0xC0];
    float      headingC4;   /* +0xC4 */
    uint8_t    unk0C8[0xF8 - 0xC8];
    int32_t    iF8;         /* +0xF8 */
} M1Helper682;
typedef struct M1Obj682 {
    uint8_t  unk00[0x10];
    uint32_t flags10;       /* +0x10 */
    uint8_t  unk14[0x60 - 0x14];
    float    pos60[4];      /* +0x60 */
    uint8_t  unk70[0xD0 - 0x70];
    int32_t  iD0;           /* +0xD0 */
} M1Obj682;
typedef struct M1Sys682 {
    uint8_t  unk000[0x324];
    int32_t  i324;          /* +0x324 */
    uint8_t  unk328[0x408 - 0x328];
    int32_t  i408;          /* +0x408 */
} M1Sys682;

extern M1Helper682 *m1_helper3F611C;      /* 0x003F611C */
extern float    aec_fps42C964;            /* 0x0042C964 frames per second */
extern void    *aab_player;               /* 0x00420E98 */
extern uint8_t  aab_stats[];              /* 0x0041FEC0 */
extern uint8_t  m1_snd3E1270[];           /* 0x003E1270 */
extern float    m1_helperPos319180[3][4]; /* 0x00319180 */
extern int32_t  m1_helperArg278C04[3];    /* 0x00278C04 */
extern const float afc_vec318E18[4];      /* 0x00318E18 */
extern const float m1_vec278B74[4];       /* 0x00278B74 */
void r2c_Vec4Copy(float *d, const float *s);                 /* 0x000F5D40 */
int  acb_GetBoss50(M1Obj682 *o);                             /* 0x000F3B50 */
void acb_SetBoss50(M1Obj682 *o, int st);                     /* 0x000F3B70 */
M1Sys682 *sub_000E0770(void);
M1Part682 *m1_SpawnKindED630(int a, int kind, float *pos, int b, int c);
void a1b_SetSub14(M1Part682 *p, int n);                      /* 0x0001EBF0 */
void afc_ChangeState(void *a, M1Helper682 *h, int st);       /* 0x000F3D10 */
void r2d_PlayerPlace(void *stats, float *pos);               /* 0x000D1CA0 */
void rfl_ClampToArena(M1Obj682 *o);                          /* 0x000FB4D0 */
float r2c_DistTo(M1Obj682 *o, void *target, float k);        /* 0x000F7C40 */
void m1_AimAt0CF330(void *stats, float *pos, float k);       /* 0x000CF330 */
float rfl_ActorHeading(M1Obj682 *o);                         /* 0x000F76B0 */
void sub_00019000(void *s, int n);
void m1_ListAdd0192B0(void *s, M1Obj682 *o);
void sub_0001AB00(void *s, int a, int b, int c, int d);
void m1_ComboChainFC740(void);
void m1_HelperAttackFD710(void);
void acb_RunState(M1Obj682 *o, M1Helper682 *h);             /* 0x000F3CD0 */
int  acb_PlayerState45(void);                                /* 0x000F6A80 */
int  m2_Classify1BC40(M1Obj682 *o);                          /* 0x0001BC40 */
void sub_000FC580(void);
void sub_000FC660(void);
void sub_000FD870(void);

/* 0x000FDD70: per-frame helper step: the helper takes o's position, o's
   +0x64 rises 34 units per second, then by o's state: 0 spawns the three
   helper parts and places o and the player; 4 turns o toward the player
   and, once the scene allows, hands control back (state 2); 2 runs the
   helper's attack logic and drops parts that died; 3 runs the state.
   Always ends by keeping o inside the arena. */
void m1_HelperStep0FDD70(M1Obj682 *o)
{
    M1Helper682 *h = m1_helper3F611C;
    M1Part682 **slot;
    float v[4];
    int k;

    r2c_Vec4Copy(h->pos98, o->pos60);
    o->pos60[1] += 34.0f / aec_fps42C964;
    switch (acb_GetBoss50(o)) {
    case 0:
        sub_000E0770()->i408 = 0;
        slot = h->parts;
        for (k = 0; k < 3; k++) {
            *slot = m1_SpawnKindED630(4, 0x1A, m1_helperPos319180[k], 0, 0);
            if (*slot) {
                (*slot)->i54 = m1_helperArg278C04[k];
                a1b_SetSub14(*slot, 2);
                (*slot)->flags10 |= 8;
            }
            slot++;
        }
        afc_ChangeState(m1_helper3F611C->p8C, m1_helper3F611C, 1);
        r2c_Vec4Copy(o->pos60, afc_vec318E18);
        r2c_Vec4Copy(v, m1_vec278B74);
        r2d_PlayerPlace(aab_stats, v);
        acb_SetBoss50(o, 4);
        rfl_ClampToArena(o);
        return;
    case 4:
        r2c_DistTo(o, aab_player, 3.14159274f);
        m1_AimAt0CF330(aab_stats, o->pos60, 1.0f);
        if (sub_000E0770()->i324 == 0)
            break;
        o->flags10 &= ~1u;
        h->headingC4 = rfl_ActorHeading(o);
        acb_SetBoss50(o, 2);
        afc_ChangeState(m1_helper3F611C->p8C, m1_helper3F611C, 2);
        sub_00019000(m1_snd3E1270, 2);
        m1_ListAdd0192B0(m1_snd3E1270, o);
        sub_0001AB00(m1_snd3E1270, 2, 3, 6, 0);
        if (h->parts[0])
            h->parts[0]->flags10 &= ~8u;
        if (h->parts[1])
            h->parts[1]->flags10 &= ~8u;
        if (h->parts[2]) {
            h->parts[2]->flags10 &= ~8u;
            rfl_ClampToArena(o);
            return;
        }
        break;
    case 2:
        if (m1_helper3F611C->iF8 != 0)
            m1_ComboChainFC740();
        else
            m1_HelperAttackFD710();
        acb_RunState(o, h);
        if (acb_PlayerState45())
            o->iD0 = 0;
        else
            o->iD0 = m2_Classify1BC40(o);
        sub_000FC580();
        sub_000FC660();
        sub_000FD870();
        if (h->parts[0] && !(h->parts[0]->flags0C & 1))
            h->parts[0] = 0;
        if (h->parts[1] && !(h->parts[1]->flags0C & 1))
            h->parts[1] = 0;
        if (h->parts[2] && !(h->parts[2]->flags0C & 1)) {
            h->parts[2] = 0;
            rfl_ClampToArena(o);
            return;
        }
        break;
    case 3:
        acb_RunState(o, h);
        break;
    }
    rfl_ClampToArena(o);
}
