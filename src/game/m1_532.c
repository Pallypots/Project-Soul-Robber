/* Area m1, file 532: three-boss intro. Names inferred. */
#include <stdint.h>

typedef struct M1V4532 { float v[4]; } M1V4532;
typedef struct M1Body532 {
    uint8_t  unk00[0x30];
    void    *anim30;                  /* +0x30 */
    uint8_t  unk34[0x54 - 0x34];
    float    yaw54;                   /* +0x54 */
    uint8_t  unk58[0x60 - 0x58];
    M1V4532  pos60;                   /* +0x60 */
} M1Body532;
typedef struct M1Trio532 {
    uint8_t  unk000[0x8C];
    M1Body532 *body8C;                /* +0x08C */
    M1Body532 *part90;                /* +0x090 */
    uint8_t  unk094[0xBC - 0x94];
    int16_t  readyBC;                 /* +0x0BC */
    uint8_t  unk0BE[0xE0 - 0xBE];
    float    timerE0;                 /* +0x0E0 */
    int32_t  kindE4;                  /* +0x0E4 */
    int32_t  stepE8;                  /* +0x0E8 */
    uint8_t  unk0EC[0x140 - 0xEC];
    int32_t  fx140;                   /* +0x140 */
} M1Trio532;
typedef struct M1Obj532 { uint8_t unk00[0xC]; uint8_t flags0C; } M1Obj532;
typedef struct M1Helper532 { uint8_t unk00[0xB4]; M1Obj532 *slotsB4[3]; } M1Helper532;

extern float a50_frameSeconds;
extern uint8_t g_stats[];
extern uint8_t m1_snd3E1270[];
extern const float afc_vec318E18[4];
extern const M1V4532 m1_trioPos278970[3];
extern const float m1_trioYaw2789A0[3];
M1Trio532 *sub_000FE3D0(void);
M1Trio532 *r4i_GetMgr(void);
M1Trio532 *sub_000FBAF0(void);
M1Helper532 *afc_GetHelper(void);
void  sub_00019000(void *snd, int v);
void  sub_0001AB00(void *snd, int a, int b, int c, int d);
void  r2d_PlayerPlace(void *p, const float *pos);
void  m1_AimAt0CF330(void *p, const float *at, float dist);
int   aab_Effect494D0(int id, M1V4532 *pos, int v);
void  r2d_ObjDestroy(M1Obj532 *o);
void  aab_SetAnim832D0(void *anim, int v);
void  aab_Attach36750(M1Body532 *b, int v);
void  acb_SetBoss50(M1Body532 *b, int m);
void  aab_Release48250(int h);
void  acb_Clear3F0A78(void);
void  sub_000CFF90(void *p, int a, float t);

/* 0x000F7390: three-boss intro: 1 waits for all three to be ready (wait 1.5 for kind 1, 1.8 for kind 0, else 0);
   2 starts the music when the wait runs out; 3 places the player, aims at 0x318E18, waits 4.2, starts effect 0x174
   once, destroys the helper's flagged objects and places the three bosses (position, yaw, animation 0x14);
   4 when the wait runs out sets all three to mode 5, releases the effect and ends. The wait counts down. */
void m1_TrioIntroF7390(void)
{
    M1Trio532 *t = sub_000FE3D0();
    M1Body532 *b = t->body8C;
    M1Helper532 *h;
    M1Obj532 **pp;
    volatile int n;
    int i, k;
    float v[4];
    switch (t->stepE8) {
    case 1:
        if (sub_000FE3D0()->readyBC == 0)
            return;
        if (r4i_GetMgr()->readyBC == 0)
            return;
        if (sub_000FBAF0()->readyBC == 0)
            return;
        if (t->kindE4 == 1) {
            t->stepE8 = 2;
            t->timerE0 = 1.5f;
            return;
        }
        t->stepE8 = 2;
        t->timerE0 = t->kindE4 == 0 ? 1.8f : 0.0f;
        return;
    case 2:
        if (0.0f > t->timerE0) {
            sub_00019000(m1_snd3E1270, 2);
            sub_0001AB00(m1_snd3E1270, 2, 3, 0x3F, 0);
            t->stepE8 = 3;
            return;
        }
        break;
    case 3:
        h = afc_GetHelper();
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = -30.0f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        t->stepE8 = 4;
        t->timerE0 = 4.2f;
        m1_AimAt0CF330(g_stats, afc_vec318E18, 1.0f);
        if (t->fx140 == -1)
            t->fx140 = aab_Effect494D0(0x174, &b->pos60, 1);
        for (pp = h->slotsB4, n = 3; n; n--, pp++)
            if (*pp && ((*pp)->flags0C & 1))
                r2d_ObjDestroy(*pp);
        for (i = 0; i < 3; i++) {
            if (i == 0) {
                t = sub_000FE3D0();
                k = 2;
            } else if (i == 1) {
                t = r4i_GetMgr();
                k = i;
            } else if (i == 2) {
                t = sub_000FBAF0();
                k = 2;
            }
            b = t->body8C;
            b->pos60 = m1_trioPos278970[i];
            aab_SetAnim832D0(t->body8C->anim30, 0x14);
            aab_SetAnim832D0(t->part90->anim30, 0x14);
            b->yaw54 = m1_trioYaw2789A0[i];
            aab_Attach36750(b, k);
        }
        return;
    case 4:
        if (0.0f > t->timerE0) {
            acb_SetBoss50(sub_000FE3D0()->body8C, 5);
            acb_SetBoss50(r4i_GetMgr()->body8C, 5);
            acb_SetBoss50(sub_000FBAF0()->body8C, 5);
            if (t->fx140 != -1) {
                aab_Release48250(t->fx140);
                t->fx140 = -1;
            }
            acb_Clear3F0A78();
            sub_000CFF90(g_stats, 0, 0.0f);
            t->stepE8 = 5;
            return;
        }
        break;
    default:
        return;
    }
    t->timerE0 = t->timerE0 - a50_frameSeconds;
}
