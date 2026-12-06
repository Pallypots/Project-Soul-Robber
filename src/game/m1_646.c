/* Area m1, file 646: enemy turn and lunge decision (0x00176A10). Names inferred. */
#include <stdint.h>

typedef struct M1Foe646 { uint8_t unk00[0x60]; float pos60[4]; } M1Foe646;
typedef struct M1FoeW646 { uint32_t flags00; uint8_t unk04[8]; float turn0C; uint8_t unk10[0x1C]; int32_t active2C; } M1FoeW646;
typedef struct M1FoeAi646 { uint8_t unk000[0x64]; int32_t mode64; uint8_t unk068[0x278 - 0x68]; M1FoeW646 *w278; } M1FoeAi646;
extern M1Foe646 *g_playerObj;           /* 0x00420E98 */
extern float     m1_frameUnits42C858;   /* 0x0042C858 */
float r4_DistanceXZ(const float *a, const float *b);   /* 0x001B2770 */
/* regargs: o=ESI (angle to the player off o's facing) */
float sub_00176970(M1Foe646 *o);
void  m1_AiGoto113040(M1Foe646 *o, M1FoeAi646 *a, int v);
void  sub_00113090(M1Foe646 *o, M1FoeAi646 *a, int v);
int   r3c_FewFree18C6B0(void);

/* 0x00176A10: unless the AI is inactive (then go to state 2), turn o toward
   the player: in mode 3 by 1.5 degrees per unit outside +/-5 degrees (also
   0x00113090), otherwise outside +/-2 degrees; then, within 200 units and
   when 0x0018C6B0 allows it, lunge (state 1) when the player is within 5
   degrees (45 degrees while flag 0x800 is set). */
void m1_FoeTurn176A10(M1Foe646 *o, M1FoeAi646 *a)
{
    M1FoeW646 *w = a->w278;
    float dist, ang, hi;

    dist = r4_DistanceXZ(o->pos60, g_playerObj->pos60);
    ang = sub_00176970(o);
    if (w->active2C == 0) {
        m1_AiGoto113040(o, a, 2);
        return;
    }
    w->turn0C = 0.0f;
    if (!(w->flags00 & 0x800)) {
        if (a->mode64 == 3) {
            if (-0.0872664675f > ang) {
                w->turn0C = m1_frameUnits42C858 * -0.0261799395f;
                goto step;
            }
            if (ang > 0.0872664675f) {
                w->turn0C = m1_frameUnits42C858 * 0.0261799395f;
step:
                sub_00113090(o, a, 0);
            }
        } else if (ang > 0.0349065848f) {
            w->turn0C = m1_frameUnits42C858 * 0.0261799395f;
        } else if (-0.0349065848f > ang) {
            w->turn0C = m1_frameUnits42C858 * -0.0261799395f;
        }
        if (!(w->flags00 & 0x800)) {
            if (200.0f > dist && r3c_FewFree18C6B0() && ang > -0.0872664675f) {
                hi = 0.0872664675f;
                goto check;
            }
            return;
        }
    }
    if (200.0f > dist && r3c_FewFree18C6B0() && ang > -0.785398185f) {
        hi = 0.785398185f;
check:
        if (hi > ang)
            m1_AiGoto113040(o, a, 1);
    }
}
