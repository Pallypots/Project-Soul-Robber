/* Area aab, file 6: pick the stage callback table (0x000AA3F0). Names inferred. */
#include "aab.h"

/* 0x002E4398: (area, stage) -> callback table getter, ended by area -1;
   the end record's getter is the default. */
typedef struct AabStageCb {
    int32_t area;
    int32_t stage;
    AabCb16 *(*get)(void);
} AabStageCb;
extern AabStageCb aab_stageCb2E4398[];

/* 0x000AA3F0: find the record for (area, stage), fetch its callback table
   and send message 0 to every callback in it, counting them. Also known as
   sub_000AA3F0. */
void aab_StageCbSelect0AA3F0(int32_t area, int32_t stage)
{
    AabStageCb *p;
    AabCb16 *t;
    void (*fn)(int, void *);
    int32_t k;
    int i, n;

    i = 0;
    k = aab_stageCb2E4398[0].area;
    if (k != -1) {
        p = aab_stageCb2E4398;
        do {
            AabStageCb *volatile vp = p;
            if (k == area && vp->stage == stage)
                break;
            k = vp[1].area;
            p = vp + 1;
            i++;
        } while (k != -1);
    }
    aab_cbTable = 0;
    aab_cbCount = 0;
    if (aab_stageCb2E4398[i].get == 0)
        return;
    t = aab_stageCb2E4398[i].get();
    aab_cbTable = t;
    if (t == 0)
        return;
    fn = t->fn;
    n = 0;
    if (fn) {
        do {
            fn(0, &t->flag);
            t = &aab_cbTable[n + 1];
            fn = t->fn;
            n++;
        } while (fn);
    }
    aab_cbCount = n;
}

void sub_000DFD40(int32_t *area, int32_t *stage);    /* current area and stage */
void m1_RestoreDefaultsA9EF0(void);
void aab_ResetA9DC0(void);

/* 0x000AA300: as 0x000AA3F0 for the current area and stage, then restore
   the defaults, reset the module and clear the fade words and vector. */
void aab_StageCbInit0AA300(void)
{
    AabStageCb *p;
    AabCb16 *t;
    void (*fn)(int, void *);
    int32_t area, stage;
    int32_t k;
    int i, n;

    sub_000DFD40(&area, &stage);
    i = 0;
    k = aab_stageCb2E4398[0].area;
    if (k != -1) {
        p = aab_stageCb2E4398;
        do {
            AabStageCb *volatile vp = p;
            if (k == area && vp->stage == stage)
                break;
            k = vp[1].area;
            p = vp + 1;
            i++;
        } while (k != -1);
    }
    aab_cbTable = 0;
    aab_cbCount = 0;
    if (aab_stageCb2E4398[i].get != 0) {
        t = aab_stageCb2E4398[i].get();
        aab_cbTable = t;
        if (t != 0) {
            fn = t->fn;
            n = 0;
            if (fn) {
                do {
                    fn(0, &t->flag);
                    t = &aab_cbTable[n + 1];
                    fn = t->fn;
                    n++;
                } while (fn);
            }
            aab_cbCount = n;
        }
    }
    m1_RestoreDefaultsA9EF0();
    aab_ResetA9DC0();
    aab_word3ED970 = 0;
    aab_word3ED974 = 0;
    aab_vec3ED978[0] = 0.0f;
    aab_vec3ED978[1] = 0.0f;
    aab_vec3ED978[2] = 0.0f;
    aab_vec3ED978[3] = 0.0f;
    aab_vec3ED978[4] = 0.0f;
}
