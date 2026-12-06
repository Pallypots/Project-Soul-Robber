/* Area r1h, /GS file 1: debug vibration (shock) test menu 0x0005F020.
   Names inferred. */
#include "r1h.h"

R1hShock *sub_0005EBA0b(int seq);           /* 0x0005EBA0 viewed as the whole record */
void sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);
void *sub_0003F780(void *ctx, R1hMenu *m, int msg);
int  sub_0003F770(R1hMenu *m);
int  sub_0003F570(R1hMenu *m);
uint32_t sub_0004ECE0(int pad);
void sub_0005ECF0(char *buf, int seq);
void __fastcall m1_TextRecSave05EF10(int seq);

/* 0x0005F020: message handler of the debug vibration test menu. Message 0
   sets up the pattern item (0..0x3F) and the length item (0..255); message 1
   on row 0 plays the pattern with button 0x20 and picks another pattern,
   row 1 edits the length, row 4 saves (0x0005EF10) and row 5 reloads the
   pattern file with button 0x20; other messages go to the default
   handler. */
void *r1h_ShockTestProc(void *ctx, R1hMenu *m, int msg)
{
    char name[0x50];
    R1hShock *s = sub_0005EBA0b(r1h_seq3E6094);

    switch (msg) {
    case 0:
        ctx = sub_0003F780(ctx, m, 0);
        sub_0003EC90(&m->items->items[0], r1h_seq3E6094, 0, 0x3F, 1, 10);
        sub_0003EC30(&m->items->items[1], s->h.m.len, 0, 0xFF, 1, 10);
        return ctx;
    case 1:
        if (sub_0003F770(m))
            return ctx;
        switch (m->sel) {
        case 0:
            if (sub_0004ECE0(0) & 0x20) {
                sub_0005EB40(1);
                sub_0005EB10(0, r1h_seq3E6094);
            }
            if (!sub_0003F570(m))
                return ctx;
            r1h_seq3E6094 = sub_0003EB10(&m->items->items[0]);
            sub_0003EC30(&m->items->items[1], sub_0005EBA0b(r1h_seq3E6094)->h.m.len, 0, 0xFF, 1, 10);
            return ctx;
        case 1:
            if (!sub_0003F570(m))
                return ctx;
            s->h.m.len = (uint16_t)sub_0003EB10(&m->items->items[m->sel]);
            return ctx;
        case 4:
            if (!(sub_0004ECE0(0) & 0x20))
                return ctx;
            m1_TextRecSave05EF10(r1h_seq3E6094);
            return ctx;
        case 5:
            if (!(sub_0004ECE0(0) & 0x20))
                return ctx;
            sub_0005ECF0(name, r1h_seq3E6094);
            r1h_ShockLoad(r1h_seq3E6094, name);
            sub_0003EC30(&m->items->items[1], sub_0005EBA0b(r1h_seq3E6094)->h.m.len, 0, 0xFF, 1, 10);
            return ctx;
        }
        return ctx;
    default:
        return sub_0003F780(ctx, m, msg);
    }
}
