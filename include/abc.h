#ifndef ABC_H
#define ABC_H
#include "oogie.h"
#include "shared_decls.h"
/* Area abc (0x000B0000..0x000C0000), third pass. All names inferred. */

/* State of an event message handler. */
typedef struct AbcEvt {
    uint32_t flags;  /* +0x00 bit 0 running */
    int32_t  step;   /* +0x04 */
    int32_t  count;  /* +0x08 frames since start */
} AbcEvt;
typedef struct AbcEvt2 {
    uint32_t flags;  /* +0x00 */
    int32_t  step;   /* +0x04 */
} AbcEvt2;

/* Slot record returned by 0x000A4290. */
typedef struct AbcSlot {
    uint8_t  unk000[0x48];
    int32_t  mode48;  /* +0x048 */
    uint8_t  unk04C[0x14C - 0x4C];
    void    *h14C;   /* +0x14C handle freed by 0x00033A70 */
    uint32_t unk150;
    int32_t  i154;   /* +0x154 id freed by 0x00048250, -1 none */
} AbcSlot;

/* Record returned by 0x000A9DA0. */
typedef struct AbcRec9DA0 {
    uint32_t unk00[2];
    int32_t  i08;    /* +0x08 */
} AbcRec9DA0;

/* Pose pair copied between parts (+0xBC, +0xC0). */
typedef struct AbcPart {
    uint8_t  unk00[0xBC];
    int32_t  poseBC;     /* +0xBC */
    int32_t  poseC0;     /* +0xC0 */
} AbcPart;
typedef struct AbcPartRec {
    uint8_t  unk00[0x20];
    AbcPart *part20;     /* +0x20 */
    uint8_t  unk24[0x150 - 0x24];
} AbcPartRec;            /* 0x150 bytes */
typedef struct AbcPartSet {
    uint8_t     unk00[8];
    AbcPartRec *recs;    /* +0x08 */
} AbcPartSet;
extern AbcPartSet *abc_partSet;   /* 0x00420E9C */
AbcPartRec *sub_0001D2D0(void *model, const void *id);

/* Ring queue of ints (0x000BC5F0..0x000BC6B0). */
typedef struct AbcQueue {
    int32_t  cap;    /* +0x00 */
    int32_t  head;   /* +0x04 read index */
    int32_t  tail;   /* +0x08 write index */
    int32_t  c0C;    /* +0x0C */
    int32_t *buf;    /* +0x10 */
} AbcQueue;

/* The player object at 0x0041FEC0 (g_stats in oogie.h), with the fields the
 * code near 0x000BC000..0x000BE000 touches. Hypothesis: the same type as
 * PlayerStats and PlayerObj (offsets +0xD4, +0x128.., +0x150, +0xD64 agree). */
/* The player's current action (AbcPlayer.actEFC). */
typedef struct AbcAction {
    uint8_t  unk00[4];
    int32_t  kind04;        /* +0x04 */
    int32_t  i08;           /* +0x08 */
    uint32_t flags0C;       /* +0x0C */
    uint32_t flags10;       /* +0x10 bit 0x800 = can cancel */
} AbcAction;

typedef struct AbcPlayer {
    uint8_t  unk000[0x10];
    float    pos10[3];      /* +0x010 */
    float    w1C;           /* +0x01C (1.0) */
    uint8_t  unk020[0x54 - 0x20];
    float    v54[4];        /* +0x054 */
    uint8_t  unk064[0x7C - 0x64];
    void    *p7C;           /* +0x07C */
    uint8_t  unk080[0x90 - 0x80];
    float    v90[4];        /* +0x090 */
    uint8_t  unkA0[0xB8 - 0xA0];
    void    *pB8;           /* +0x0B8 */
    uint8_t  unkBC[0xD4 - 0xBC];
    int32_t  modeD4;        /* +0x0D4 */
    int32_t  stateD8;       /* +0x0D8 current state */
    int32_t  prevStateDC;   /* +0x0DC previous state */
    int32_t  stepE0;        /* +0x0E0 step within the state */
    float    fE4;           /* +0x0E4 */
    float    timeE8;        /* +0x0E8 */
    int32_t  iEC;           /* +0x0EC */
    float    fF0;           /* +0x0F0 */
    float    headingF4;     /* +0x0F4 */
    uint8_t  unkF8[0x108 - 0xF8];
    float    f108;          /* +0x108 */
    float    f10C;          /* +0x10C */
    float    vel110[3];     /* +0x110 velocity (Hypothesis) */
    float    w11C;          /* +0x11C (1.0) */
    int32_t  nonzero120;    /* +0x120 */
    uint8_t  unk124[0x128 - 0x124];
    uint32_t anim128;       /* +0x128 current animation */
    int32_t  anim12C;       /* +0x12C requested animation */
    float    timer130;      /* +0x130 */
    float    f134;          /* +0x134 */
    int32_t  i138;          /* +0x138 current area */
    int32_t  i13C;          /* +0x13C area last entered */
    uint8_t  unk140[0x148 - 0x140];
    float    f148;          /* +0x148 */
    float    f14C;          /* +0x14C */
    uint32_t flags150;      /* +0x150 */
    uint8_t  unk154[4];
    int32_t  i158;          /* +0x158 */
    float    f15C;          /* +0x15C */
    float    f160;          /* +0x160 */
    int32_t  i164;          /* +0x164 */
    float    f168;          /* +0x168 countdown */
    uint8_t  unk16C[0x174 - 0x16C];
    int32_t  i174;          /* +0x174 hit count */
    uint8_t  unk178[0x18C - 0x178];
    int32_t  i18C;          /* +0x18C */
    uint8_t  unk190[0x1B8 - 0x190];
    int32_t  busy1B8;       /* +0x1B8 */
    int32_t  mode1BC;       /* +0x1BC */
    uint8_t  unk1C0[0x204 - 0x1C0];
    int32_t  i204;          /* +0x204 sign picks state 0x2A/0x2B */
    uint8_t  unk208[0x290 - 0x208];
    int32_t  i290;          /* +0x290 hits taken this frame */
    uint8_t  unk294[0x5F0 - 0x294];
    union {
        int32_t sfx5F0;     /* +0x5F0 looping sound handle, -1 none */
        int32_t sfx5F0s[4]; /* +0x5F0 all four sound handles */
    };
    union {
        void   *res600[8];  /* +0x600 effect handles released on reset */
        struct {
            uint8_t unk600[8];
            void   *fx608;  /* +0x608 held effect */
            void   *fx60C;  /* +0x60C attached effect */
        };
    };
    void    *res620;        /* +0x620 */
    uint8_t  unk624[0xD2C - 0x624];
    int32_t  iD2C;          /* +0xD2C timer active */
    float    fD30;          /* +0xD30 timer */
    uint8_t  unkD34[0xD44 - 0xD34];
    float    fD44;          /* +0xD44 hold timer */
    float    waitD48;       /* +0xD48 countdown */
    float    velD4C[3];     /* +0xD4C stored velocity */
    uint8_t  unkD58[4];
    int32_t  helperD5C;     /* +0xD5C helper object id while in state 0x1E */
    uint8_t  unkD60[4];
    int32_t  maxHealth;     /* +0xD64 */
    int32_t  health;        /* +0xD68 */
    uint8_t  unkD6C[0xD74 - 0xD6C];
    int32_t  iD74;          /* +0xD74 effect base id */
    uint8_t  unkD78[0xD98 - 0xD78];
    float    fD98;          /* +0xD98 */
    uint8_t  unkD9C[0xEFC - 0xD9C];
    struct AbcAction *actEFC; /* +0xEFC current action */
    float    vF00[4];       /* +0xF00 */
    uint8_t  unkF10[0xFA4 - 0xF10];
    int32_t  iFA4;          /* +0xFA4 */
    int32_t  iFA8;          /* +0xFA8 */
    uint8_t  unkFAC[0xFD8 - 0xFAC];
    struct AbcModel *modelFD8; /* +0xFD8 Jack's model */
} AbcPlayer;

/* Jack's model object (g_playerObj, 0x00420E98) as used here. */
typedef struct AbcAnimClip { uint8_t unk00[0x10]; float len10; } AbcAnimClip; /* +0x10 length */
typedef struct AbcAnim {
    uint8_t  unk00[8];
    int32_t  cur08;         /* +0x08 current clip id */
    uint8_t  unk0C[0x14 - 0x0C];
    void    *inst14;        /* +0x14 playback instance */
} AbcAnim;
typedef struct AbcRoot { uint8_t unk00[0x70]; float dx70; uint8_t unk74[4]; float dz78; } AbcRoot; /* +0x70/+0x78 frame delta */
typedef struct AbcVec4 { float v[4]; } AbcVec4;
typedef struct AbcModelObj { uint8_t unk00[0xD0]; AbcVec4 vD0; } AbcModelObj;
typedef struct AbcModel {
    uint8_t  unk00[0x0C];
    uint32_t flags0C;       /* +0x0C bit 0 = attached object follows */
    uint8_t  unk10[0x20 - 0x10];
    AbcModelObj *obj20;     /* +0x20 */
    uint8_t  unk24[0x30 - 0x24];
    AbcAnim *anim30;        /* +0x30 */
    struct AbcRoot *root34; /* +0x34 root-motion node */
    uint8_t  unk38[4];
    struct AbcModel *next3C; /* +0x3C next part */
    uint8_t  unk40[0x60 - 0x40];
    union { uint8_t sub60[0x30]; float pos60[3]; }; /* +0x60 (pos60 = world position) */
    union { float pos90[4]; AbcVec4 v90; };          /* +0x90 */
} AbcModel;

typedef struct AbcObjD4 {
    uint8_t unk00[0xD4];
    int32_t modeD4;  /* +0xD4 */
} AbcObjD4;

/* collision hit list (the a80 pool at 0x003E9410, A80Pool layout) and its 0x60-byte hits */
typedef struct AbcHitSurf { uint8_t unk00[0x20]; float zone20; } AbcHitSurf;   /* zone id x 2.55 */
typedef struct AbcHit { uint8_t unk00[0x50]; AbcHitSurf *surf50; uint8_t unk54[0x60 - 0x54]; } AbcHit;
typedef struct AbcHitPool { int32_t capacity; uint32_t used; int32_t head; AbcHit *items; } AbcHitPool;
typedef struct AbcZoneSet { uint32_t count; uint8_t unk04[8]; } AbcZoneSet;   /* 12 bytes */
typedef struct AbcZoneObj {
    uint8_t    unk000[0x248];
    AbcZoneSet sets248[4];     /* +0x248 */
    int32_t    set278;         /* +0x278 */
    uint32_t   zone27C;        /* +0x27C */
} AbcZoneObj;
typedef struct AbcRes { uint8_t unk00[0x58]; void *coll58; } AbcRes;
extern AbcRes *m1_jackRes420E90;   /* 0x00420E90 */
AbcHitPool *a80_PoolReset(void);
void  a80_OrFlags08(AbcHitPool *o, uint32_t bits);
void  m2_CollGatherSeg824F0(void *coll, AbcHitPool *pool, const float *p0, const float *p1, int a, int b);
AbcHit *r6c_PickNearest(AbcHitPool *pool, const float *p0, const float *p1);
void  sub_0001AB00(AbcZoneObj *o, int a, int area, uint32_t zone, int b);

extern AbcPlayer abc_player;     /* 0x0041FEC0 */
extern AbcModel *abc_model;      /* 0x00420E98 */
extern uint32_t  abc_flags420010;/* 0x00420010 */
typedef struct AbcZoneEnt { uint8_t unk00[0x84]; int32_t *idx84; } AbcZoneEnt; /* 0x88 bytes, ends at idx84 == 0 */
typedef struct AbcScene { uint8_t unk00[0x54]; void *coll54; } AbcScene;
extern AbcZoneEnt abc_zones2E6668[];  /* 0x002E6668 */
extern AbcScene  *abc_scene42C8E4;    /* 0x0042C8E4 */
void sub_00082200(void *root, const float *from, const float *to, void *list);
void sub_000BC2A0(AbcZoneEnt *z, void *list);
extern uint32_t  abc_flags418B40;/* 0x00418B40 */
extern uint8_t   abc_d418A80[];  /* 0x00418A80 */
extern void     *abc_p42C8E0;    /* 0x0042C8E0 */
extern float     abc_frameUnits; /* 0x0042C858 */
extern uint8_t abc_d2E5DE0[];    /* 0x002E5DE0 */
extern uint8_t abc_d2E5EEC[];    /* 0x002E5EEC */
extern char abc_s276D28[], abc_s276CFC[], abc_s276CD0[], abc_s276CA4[], abc_s276C78[];

void  sub_0001D720(void *o);
void  sub_0001D7A0(void *o);
void  sub_00019370(int mode, float t);
void  sub_000193C0(void);
float sub_00082A90(float y, float x);
void  sub_000D24A0(AbcPlayer *s);
void  sub_000BCA60(int a);
void  abc_Vec3Copy(float *dst, const float *src);   /* 0x000F5D40 */
void  sub_00053710(int heap);
void  sub_00053740(void);
void  sub_0004F700(int id);
void  sub_0004F720(void);
void  sub_001BA8F0(void *o);
void  sub_000D0530(AbcPlayer *s, int a, int b);
void  sub_000D51E0(void *o);
void  sub_000D2F60(AbcPlayer *s);
void  sub_000D2D90(AbcPlayer *s);
void  sub_000D9A30(void *o, float a);
void  sub_000BC770(void);
void  abc_SetState(AbcPlayer *p, int state);   /* 0x000BD4D0 */
void  sub_00026280(int maxHealth, int health);
void  sub_000CA580(AbcPlayer *s);
void  sub_000CA600(AbcPlayer *s);
void  sub_000D5620(int a);
void  sub_000CEE40(int a, int b);
int   abc_TimerDone(AbcPlayer *p);          /* 0x000CF070 */
int   abc_IsActive(AbcPlayer *p);           /* 0x000CF1A0 */

int   sub_000D9A70(int ev);
void  sub_000A4410(int slot, int on);
void  sub_000A43C0(int slot, int fx);
void  sub_000A42F0(int slot, int a);
void  sub_000A5450(int a);
void  sub_000A2CA0(int slot, uint32_t f);
void  sub_000A2CC0(int slot, uint32_t f);
void  sub_000A2D10(int slot, uint32_t f);
void  sub_000A2D40(int slot, uint32_t f);
void  sub_000A3620(int slot, int a);
void  sub_000A2E10(int slot, int a);
AbcSlot *sub_000A4290(int slot);
void  sub_00048250(int id);
void  sub_000B1EF0(void);
void  sub_000A2D70(int slot, int a);
void  sub_000A3690(int slot, int a);
void  sub_000A3480(int slot, int a, int b);
void  sub_000D9B30(int ev);
AbcRec9DA0 *sub_000A9DA0(int i);
int   sub_000A4370(int slot);
void *abc_PlayerD0030(AbcPlayer *p, int a);   /* 0x000D0030 */

#endif
