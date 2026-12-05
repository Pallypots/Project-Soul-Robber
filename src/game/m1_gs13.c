/* Area m1, GS file 13: scene-object model load at 0x8FCB0 (stack-guarded). Names inferred. */
#include <stdint.h>

typedef struct M1Load8FC { uint8_t unk00[4]; int32_t i04; void *model08; int32_t i0C; } M1Load8FC;
extern void *m1_coll42C8E4;
int   sub_0008BD00(int k);
int   sub_0008BCD0(int k);
void  sub_00053710(int k);
void  sub_00053740(void);
void  sub_00102FA0(M1Load8FC *t);
void *sub_0001F210(int a, int b);
void  sub_0001DA40(void *h);
void *sub_0001D220(void *h, int k);
void  sub_0007E2B0(void *d, int a, int b);
int   sub_0007F4B0(int k);
void  sub_0008FAF0(M1Load8FC *t, char *path);   /* t=EAX */
int   sub_00022630(void *d, const char *path);
void  sub_00020170(void *h);
void *sub_0007AA50(void *coll);
void  sub_0001CFF0(void *a, void *h, int k);

/* 0x8FCB0: create the object's model holder, fill it from (a, b), load its file (path built by 0x8FAF0)
   and drop the holder when that fails; register the model in the collision world. */
void m1_ObjModelLoad08FCB0(M1Load8FC *t, int a, int b)
{
    char path[64];
    void *d;
    sub_00053710(sub_0008BCD0(sub_0008BD00(2)));
    sub_00102FA0(t);
    t->i04 = 0;
    t->model08 = sub_0001F210(1, 4);
    sub_0001DA40(t->model08);
    t->i0C = 0;
    sub_00053740();
    if (t->model08 != 0)
        d = sub_0001D220(t->model08, 0);
    else
        d = 0;
    sub_0007E2B0(d, a, b);
    sub_00053710(sub_0007F4B0(6));
    sub_0008FAF0(t, path);
    if (!sub_00022630(d, path)) {
        sub_00020170(t->model08);
        t->model08 = 0;
    }
    sub_00053740();
    if (t->model08 != 0)
        sub_0001CFF0(sub_0007AA50(m1_coll42C8E4), t->model08, 10);
}
