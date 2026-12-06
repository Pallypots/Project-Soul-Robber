/* Area m1, file 527: boss stage controller step. Names inferred. */
#include <stdint.h>

typedef struct M1BossMgr527 {
    uint8_t  unk000[0x90];
    void    *motion90;                /* +0x090 */
    uint8_t  unk094[0xA0 - 0x94];
    int16_t  introA0;                 /* +0x0A0 intro step */
    uint8_t  unk0A2[2];
    float    timerA4;                 /* +0x0A4 */
    int16_t  wA8;                     /* +0x0A8 */
    uint8_t  unk0AA[0xB4 - 0xAA];
    float    fB4;                     /* +0x0B4 */
    uint8_t  unk0B8[0x12C - 0xB8];
    int32_t  fx12C;                   /* +0x12C */
} M1BossMgr527;

typedef struct M1BossObj527 {
    uint8_t  unk00[0x10];
    uint32_t flags10;                 /* +0x10 */
    uint8_t  unk14[0x60 - 0x14];
    float    pos60[4];                /* +0x60 */
} M1BossObj527;

typedef struct M1Opts527 { uint8_t unk000[0x324]; int32_t n324; } M1Opts527;

extern M1BossMgr527 *g_acb_bossMgr;
extern void *g_acb_bossAux;
extern float a50_frameSeconds, a50_framesPerSecond, m1_frameTime42C858;
extern const float m1_bossStart2787B8[4], m1_bossCam2787C8[4];
extern uint8_t g_stats[];
extern uint8_t m1_snd3E1270[];
int   acb_GetBoss50(M1BossObj527 *o);
void  r4c_SlotsSpawn(void);
void  sub_000F5D40(float *d, const float *s);
void  m1_StageRestartF4590(void);
void  m1_ListAdd0192B0(void *snd, void *v);
void  r2d_PlayerPlace(void *p, const float *pos);
void  m1_AimAt0CF330(void *p, const float *at, float dist);
void  acb_SetBoss50(M1BossObj527 *o, int m);
M1Opts527 *sub_000E0770(void);
void  r2_BossClampSpeed(void);
void  sub_000F51D0(void);
void  acb_RunState(M1BossObj527 *o, void *aux);
void  r2_BossPickDir(void);
void  sub_000F50E0(void);
int   sub_000F3CB0(M1BossObj527 *o);
void  sub_000253D0(int kind, int amount);
void  acb_ResetBoss5C(M1BossObj527 *o);
float *a3c_ObjGet(void);
void  acb_Clear3F0A78(void);
void  sub_000CFF90(void *p, int a, float t);
int   aab_Effect494D0(int id, float *pos, int v);
void  r2c_BossAnimIfActive(int id);
void  sub_000F46A0(void);
void *sub_00192450(int i);
void  r2d_ObjDestroy(void *o);
void  sub_00019000(void *snd, int v);
void  sub_0001AB00(void *snd, int a, int b, int c, int d);
void  a3c_ListIdleB(void *m);

/* 0x000F56B0: boss stage step by boss mode: 0 spawns, places the boss and the player and starts mode 4; 4 waits
   for the option flag then mode 2; 2 runs the fight (blink by option, state, hit kind 2 alert); 3 plays the intro
   (0: after 0.21 s stop the cue and destroy two slots, music; 1: after 0.6 s effect 0x1ED; 2: fade colour by time,
   mode 5 after 4.5 s) with the intro timer counting up. Then count the +0xB4 timer down, releasing the motion when
   it runs out. */
void m1_BossStageF56B0(M1BossObj527 *o)
{
    void *aux = g_acb_bossAux;
    M1BossMgr527 *m = g_acb_bossMgr;
    float v[4];
    float t;
    float *c;
    M1BossMgr527 *g;
    switch (acb_GetBoss50(o)) {
    case 0:
        r4c_SlotsSpawn();
        sub_000F5D40(o->pos60, m1_bossStart2787B8);
        if (m->wA8 == 0)
            m1_StageRestartF4590();
        m1_ListAdd0192B0(m1_snd3E1270, o);
        sub_000F5D40(v, m1_bossCam2787C8);
        r2d_PlayerPlace(g_stats, v);
        m1_AimAt0CF330(g_stats, o->pos60, 1.0f);
        acb_SetBoss50(o, 4);
        break;
    case 4:
        if (sub_000E0770()->n324)
            acb_SetBoss50(o, 2);
        break;
    case 2:
        if (sub_000E0770()->n324 == 1)
            o->flags10 &= ~1u;
        else
            o->flags10 |= 1;
        r2_BossClampSpeed();
        sub_000F51D0();
        acb_RunState(o, aux);
        r2_BossPickDir();
        sub_000F50E0();
        if (sub_000F3CB0(o) & 2)
            sub_000253D0(2, 0);
        acb_ResetBoss5C(o);
        break;
    case 3:
        switch (m->introA0) {
        case 0:
            if (m->timerA4 > 0.21f) {
                r2c_BossAnimIfActive(0x19);
                sub_000F46A0();
                r2d_ObjDestroy(sub_00192450(0));
                r2d_ObjDestroy(sub_00192450(1));
                sub_00019000(m1_snd3E1270, 2);
                sub_0001AB00(m1_snd3E1270, 2, 3, 0x3F, 0);
                m->introA0 = 1;
                m->timerA4 = 0.0f;
            }
            break;
        case 1:
            if (m->timerA4 > 0.6f) {
                m->fx12C = aab_Effect494D0(0x1ED, o->pos60, 1);
                m->introA0 = 2;
                m->timerA4 = 0.0f;
            }
            break;
        case 2:
            t = m->timerA4 * a50_framesPerSecond / (210.0f / m1_frameTime42C858);
            if (t > 1.0f)
                t = 1.0f;
            c = a3c_ObjGet();
            c[0] = t * 17.0f + 128.0f;
            c[1] = t * 17.0f + 128.0f;
            c[2] = t * 17.0f + 128.0f;
            c[3] = t * 88.0f + 24.0f;
            if (m->timerA4 > 4.5f) {
                acb_SetBoss50(o, 5);
                m1_ListAdd0192B0(m1_snd3E1270, 0);
                acb_Clear3F0A78();
                sub_000CFF90(g_stats, 0, 0.0f);
            }
            break;
        }
        m->timerA4 = m->timerA4 + a50_frameSeconds;
        break;
    }
    g = g_acb_bossMgr;
    if (0.0f >= g->fB4) {
        if (g->motion90) {
            a3c_ListIdleB(g->motion90);
            g->motion90 = 0;
        }
        return;
    }
    g->fB4 = g->fB4 - a50_frameSeconds;
}
