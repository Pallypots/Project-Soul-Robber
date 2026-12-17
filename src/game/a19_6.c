/* Area a19, file 6: the main frame loop (0x0019CE60). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct A19Vec6 { int32_t v[4]; } A19Vec6;
typedef struct A19List6 { uint32_t n; int32_t pad; A19Vec6 e[8]; } A19List6;   /* 0x88 */
typedef struct A19Triple6 { int32_t a, b; int32_t c[28]; } A19Triple6;           /* 0x78 */
typedef struct A19Shake6 { uint32_t pad[1]; uint32_t v04; uint32_t pad8[2]; uint8_t mask10; } A19Shake6;
typedef struct A19Main6 {
    uint32_t pad[2];
    uint32_t flags08;           /* bit 0: hook pass only; bit 1: apply shake */
    A19Shake6 *shake0C;
} A19Main6;
typedef struct A19Slot6 { uint32_t *pkt; int32_t pad[2]; } A19Slot6;          /* 12 bytes */

extern int8_t     a19_g41314B;
extern int32_t    a19_slotIdx42CAC0;
extern A19Slot6   a19_slots42CAC8[];
extern void      *a19_g42C8E4;
extern int32_t    a19_g42C918;
extern uint32_t  *a19_g428EF8;
extern uint8_t    a19_g3DE5B0[];

void      r4d_List8Add(A19List6 *l, const A19Vec6 *v);
void      a1a_Call_1A1FB0(A19Triple6 *t);
void      a1a_Locked_1A1F90(void *t);
void      r4d_ClearToBackColour(void);
int       a3c_HookPass(int v);
uint32_t *m1_FadePacket036D70(uint32_t *p);
int       r6b_ReturnZero();
int       r6b_ReturnZeroB();   /* alias name for 0x000AD090: keeps the two 0x8080 calls apart */
uint32_t *r6c_ObjDrawAll(void *o, uint32_t *p);
uint32_t *r1c_TablePassThunk(uint32_t *p);
uint32_t *a3c_ProcessPass(uint32_t *p);
int       sub_0008CD60(void);
int       r6e_ProcEnter(int v);
uint32_t *a1b_Filter(uint32_t *p);
uint32_t *a1b_ObjPut(uint32_t *p);
int       a3b_GetObj3DA0A4(void);
void      r2c_Vec4Copy(uint32_t *dst, const uint32_t *src);
void      r1c_ShakeSet4(uint32_t x, uint32_t y, uint32_t z, uint32_t w);   /* floats passed as raw bits */
void      m1_TitleText0324B0(uint32_t *p);
uint32_t *a19_FixedPacket19C800(void);
void      m1_Stub102FA0(void *o);
void      r6c_ObjPrepare(void *o, void *a, int b);
void      m1_UvAnimStep0754F0(void);
void      r1c_PktFlushThunk(int v);
void      r4b_TexTickTimers(void);
void      m1_Thunk1A7B90(void);
void      r1c_JobYield(void);

/* 0x0019CE60: never returns. Sets up the screen clip list, then each frame
   clears, builds the frame's packet (hook-only pass when flag 0 is set,
   otherwise the full object/filter/fade chain with optional shake, the
   fixed overlay and the debug object pass), flushes, ticks the timers,
   stores the packet end in the current slot and yields. */
void a19_MainLoop19CE60(A19Main6 *m)
{
    A19Vec6 clip;
    A19List6 list;
    A19Triple6 tri;
    uint32_t sv[4];
    uint32_t *p;
    float v = (float)a19_g41314B;

    clip.v[1] = _mm_cvtt_ss2si(_mm_set_ss(v + 47.71429f));
    list.n = 0;
    list.pad = 0;
    clip.v[0] = 0;
    clip.v[2] = 0x280;
    clip.v[3] = _mm_cvtt_ss2si(_mm_set_ss(480.0f - (47.71429f - v)));
    r4d_List8Add(&list, &clip);
    a1a_Call_1A1FB0(&tri);
    for (;;) {
        r4d_ClearToBackColour();
        p = a19_slots42CAC8[a19_slotIdx42CAC0].pkt;
        if (m->flags08 & 1) {
            p = m1_FadePacket036D70((uint32_t *)a3c_HookPass((int)p));
            r6b_ReturnZero(0, 0);
            r6b_ReturnZero(0x80);
            r6b_ReturnZeroB(0x8080);
        } else {
            if (m->flags08 & 4) {
                a1a_Locked_1A1F90(&list);
                p = a3c_ProcessPass(r1c_TablePassThunk(r6c_ObjDrawAll(a19_g42C8E4, p)));
                a19_g428EF8 = p;
                if (r6e_ProcEnter(sub_0008CD60()) == 0)
                    p = a19_g428EF8;
                a1a_Locked_1A1F90(&tri);
                p = a1b_ObjPut(m1_FadePacket036D70(a1b_Filter(p)));
                if ((m->flags08 & 2) && (m->shake0C->mask10 & 4)) {
                    r2c_Vec4Copy(sv, (const uint32_t *)a3b_GetObj3DA0A4());
                    r1c_ShakeSet4(0, 0, 0, m->shake0C->v04);
                    p = m1_FadePacket036D70(p);
                    r1c_ShakeSet4(sv[0], sv[1], sv[2], sv[3]);
                }
            } else {
                p = m1_FadePacket036D70(p);
            }
            m1_TitleText0324B0(p);
            p = a19_FixedPacket19C800();
            r6b_ReturnZero(0, 0);
            r6b_ReturnZero(0x80);
            if (m->flags08 & 4) {
                m1_Stub102FA0(a19_g42C8E4);
                r6c_ObjPrepare(a19_g42C8E4, a19_g3DE5B0, a19_g42C918);
                m1_UvAnimStep0754F0();
            }
            r1c_PktFlushThunk(1);
            r6b_ReturnZero(0x8080);
        }
        r4b_TexTickTimers();
        a19_slots42CAC8[a19_slotIdx42CAC0].pkt = p;
        m1_Thunk1A7B90();
        r1c_JobYield();
    }
}
