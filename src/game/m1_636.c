/* Area m1, file 636: carried-object reaction pick (0x000F6FE0). Names inferred. */
#include <stdint.h>

typedef struct M1CarryBody { uint8_t unk00[8]; int32_t kind08; uint8_t unk0C[0x60 - 0x0C]; float pos60[4]; } M1CarryBody;
typedef struct M1CarryPl { uint8_t unk00[0x60]; float pos60[4]; } M1CarryPl;
typedef struct M1CarryObj {
    uint8_t      unk00[0x8C];
    M1CarryBody *body8C;          /* +0x8C */
    uint8_t      unk90[0xC0 - 0x90];
    float        near0C0;         /* +0xC0 */
    float        mid0C4;          /* +0xC4 */
    int8_t      *nearA0C8, *nearB0CC, *midA0D0, *midB0D4, *farA0D8, *farB0DC;   /* +0xC8..+0xDC 16-entry tables */
} M1CarryObj;
typedef struct M1CarryMode { uint8_t unk00[0xAA]; uint16_t alt0AA; } M1CarryMode;
extern M1CarryPl *g_playerPos420E98;     /* 0x00420E98 */
void  sub_001AD9F0(float *d, const float *a, const float *b);
float sub_001A3F50(float x);
int   sub_001C7EE1(void);
M1CarryMode *sub_000FE3D0(void);
void  sub_000FE2E0(int v);
void  sub_00100020(int v);
void  sub_000FBA00(int v);

/* 0x000F6FE0: pick a random reaction for carried object o by its ground
   distance to the player (near, middle or far table, A or B by the mode's
   +0xAA flag) and pass it on by the body kind (3, 4 or 5). regargs: o=EDI. */
void m1_PlCarry0F6FE0(M1CarryObj *o)
{
    float d[4];
    float dist;
    int r;
    M1CarryMode *m;
    int8_t *t;
    int8_t v;
    int k;

    sub_001AD9F0(d, o->body8C->pos60, g_playerPos420E98->pos60);
    dist = sub_001A3F50(d[2] * d[2] + d[0] * d[0]);
    r = sub_001C7EE1() & 0xF;
    m = sub_000FE3D0();
    if (dist <= o->near0C0) {
        if (m->alt0AA)
            v = o->nearA0C8[r];
        else {
            t = o->nearB0CC;
            goto load;
        }
    } else if (dist <= o->mid0C4) {
        if (m->alt0AA) {
            t = o->midA0D0;
            goto load;
        }
        v = o->midB0D4[r];
    } else {
        if (m->alt0AA)
            v = o->farA0D8[r];
        else {
            t = o->farB0DC;
load:
            v = t[r];
        }
    }
    k = o->body8C->kind08;
    if (k == 3)
        sub_000FE2E0(v);
    else if (k == 4)
        sub_00100020(v);
    else if (k == 5)
        sub_000FBA00(v);
}
