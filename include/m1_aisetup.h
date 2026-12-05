/* Area m1: enemy body and AI block filled in by the set-up at 0x001453B0. Names inferred. */
#ifndef M1_AISETUP_H
#define M1_AISETUP_H
#include <stdint.h>

typedef struct M1AiBody {
    uint8_t  unk000[4];
    int32_t  kind04;                  /* +0x004 */
    int32_t  sub08;                   /* +0x008 */
    uint32_t flags0C;                 /* +0x00C */
    uint32_t flags10;                 /* +0x010 */
    uint8_t  unk014[0x20 - 0x14];
    float   *mat20;                   /* +0x020 world matrix */
    uint8_t  unk024[0x50 - 0x24];
    float    rot50[4];                /* +0x050 ([1] is the yaw) */
    float    pos60[4];                /* +0x060 */
    float    scale70[3];              /* +0x070 */
    float    alpha7C;                 /* +0x07C */
    uint8_t  unk080[0xA0 - 0x80];
    float    aimA0[4];                /* +0x0A0 */
    float    reachB0;                 /* +0x0B0 */
    float    liftB4;                  /* +0x0B4 */
    uint8_t  unk0B8[0xD0 - 0xB8];
    int32_t  shadowD0;                /* +0x0D0 */
    uint8_t  unk0D4[4];
    float    lookD8[4];               /* +0x0D8 ([1] is the floor offset) */
    float    senseE8;                 /* +0x0E8 */
    int32_t  modeEC;                  /* +0x0EC */
    int32_t  modeF0;                  /* +0x0F0 */
    int32_t  modeF4;                  /* +0x0F4 */
    float    ptF8[4];                 /* +0x0F8 ([1] is the floor offset) */
    float    pt108[4];                /* +0x108 */
    int32_t  mode118;                 /* +0x118 */
    int32_t  mode11C;                 /* +0x11C */
    int32_t  mode120;                 /* +0x120 */
    int32_t  mode124;                 /* +0x124 */
} M1AiBody;

typedef struct M1AiRig {
    uint8_t  unk00[8];
    int32_t  joint08;                 /* +0x08 */
    int32_t  joint0C;                 /* +0x0C */
    float    lift10;                  /* +0x10 */
    float    range14;                 /* +0x14 */
    float    time18;                  /* +0x18 */
    int32_t  count1C;                 /* +0x1C */
} M1AiRig;

typedef void (*M1AiFn)(void);

typedef struct M1AiHost {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    const void *moves30;              /* +0x030 */
    uint8_t  unk034[0x40 - 0x34];
    M1AiFn   hook40;                  /* +0x040 */
    uint8_t  unk044[0x4C - 0x44];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x270 - 0x50];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRig *rig278;                  /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    uint8_t  unk280[0x288 - 0x280];
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHost;

/* Rig block of the flying enemy set up by 0x00119D30. */
typedef struct M1AiRigB {
    M1AiBody *owner00;                /* +0x00 */
    uint32_t flags04;                 /* +0x04 */
    void    *path08;                  /* +0x08 */
    uint8_t  unk0C[0x3C - 0x0C];
    int32_t  step3C;                  /* +0x3C */
    uint8_t  unk40[4];
    float    wait44;                  /* +0x44 */
    uint8_t  unk48[0x50 - 0x48];
    int32_t  mode50;                  /* +0x50 */
    int32_t  count54;                 /* +0x54 */
    int32_t  hits58;                  /* +0x58 */
} M1AiRigB;

/* AI block of the same enemy (same layout as M1AiHost with a different rig). */
typedef struct M1AiHostB {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    uint8_t  unk030[0x4C - 0x30];
    uint32_t flags4C;                 /* +0x04C */
    int32_t  turn50;                  /* +0x050 */
    int32_t  turn54;                  /* +0x054 */
    uint8_t  unk058[0x270 - 0x58];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigB *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostB;

/* Rig block of the enemy set up by 0x00177500. */
typedef struct M1AiRigC {
    uint32_t flags00;                 /* +0x00 */
    float    yaw04;                   /* +0x04 */
    uint8_t  unk08[0x14 - 0x08];
    int32_t  link14;                  /* +0x14 */
    float    range18;                 /* +0x18 */
    uint8_t  unk1C[0x2C - 0x1C];
    void    *buddy2C;                 /* +0x2C */
    int32_t  mode30;                  /* +0x30 */
} M1AiRigC;

/* AI block of the same enemy (same layout as M1AiHost with a different rig). */
typedef struct M1AiHostC {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    uint8_t  unk030[0x4C - 0x30];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x6C - 0x50];
    int32_t  voice6C;                 /* +0x06C */
    uint8_t  unk070[0x270 - 0x70];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigC *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    uint8_t  unk294[0x29C - 0x294];
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostC;

/* Rig block of the enemy set up by 0x00175E00. */
typedef struct M1AiRigD {
    uint32_t flags00;                 /* +0x00 */
    uint8_t  unk04[4];
    float    yaw08;                   /* +0x08 */
    uint8_t  unk0C[4];
    float    range10;                 /* +0x10 */
} M1AiRigD;

/* AI block of the same enemy (same layout as M1AiHost with a different rig). */
typedef struct M1AiHostD {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    uint8_t  unk030[0x4C - 0x30];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x6C - 0x50];
    int32_t  voice6C;                 /* +0x06C */
    uint8_t  unk070[4];
    float    wait74;                  /* +0x074 */
    uint8_t  unk078[0x270 - 0x78];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigD *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    uint8_t  unk294[0x29C - 0x294];
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostD;

/* Rig block of the spinning enemy set up by 0x001781F0. */
typedef struct M1AiRigE {
    uint32_t flags00;                 /* +0x00 bit 2 start hidden, 4 alerted, 8 placed, 0x10 keep sound */
    uint8_t  unk04[4];
    float    yaw08;                   /* +0x08 */
    uint8_t  unk0C[4];
    int32_t  sound10;                 /* +0x10 */
    float    range14;                 /* +0x14 */
} M1AiRigE;

/* AI block of the same enemy (same layout as M1AiHost with a different rig). */
typedef struct M1AiHostE {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    uint8_t  unk030[0x4C - 0x30];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x6C - 0x50];
    int32_t  voice6C;                 /* +0x06C */
    uint8_t  unk070[4];
    float    wait74;                  /* +0x074 */
    uint8_t  unk078[0x270 - 0x78];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigE *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    uint8_t  unk294[0x29C - 0x294];
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostE;

/* Rig block of the enemy set up by 0x0011DD70 (regargs). */
typedef struct M1AiRigF {
    uint8_t  unk00[4];
    uint32_t flags04;                 /* +0x04 bit 3: buddy found */
    int32_t  joint08;                 /* +0x08 */
    int32_t  joint0C;                 /* +0x0C */
    float    lift10;                  /* +0x10 */
    float    range14;                 /* +0x14 */
    float    time18;                  /* +0x18 */
    uint8_t  unk1C[4];
    void    *rec20;                   /* +0x20 */
    int32_t  count24;                 /* +0x24 */
    int32_t  count28;                 /* +0x28 */
    float    buddy2C;                 /* +0x2C */
    float    time30;                  /* +0x30 */
} M1AiRigF;

/* AI block of the same enemy (same layout as M1AiHost with a different rig). */
typedef struct M1AiHostF {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    const void *moves30;              /* +0x030 */
    uint8_t  unk034[0x40 - 0x34];
    M1AiFn   hook40;                  /* +0x040 */
    uint8_t  unk044[0x4C - 0x44];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x270 - 0x50];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigF *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    uint8_t  unk280[0x288 - 0x280];
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostF;

/* AI block of the flyer set up by 0x0012D3D0 (rig: M1FlyerState in m1_flyer.h). */
struct M1FlyerState;
typedef struct M1AiHostG {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    const void *moves30;              /* +0x030 */
    uint8_t  unk034[0x4C - 0x34];
    uint32_t flags4C;                 /* +0x04C */
    int32_t  turn50;                  /* +0x050 */
    int32_t  turn54;                  /* +0x054 */
    uint8_t  unk058[0x270 - 0x58];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    struct M1FlyerState *rig278;      /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostG;

/* Rig block of the enemy set up by 0x00165CC0. */
typedef struct M1AiRigH {
    uint8_t  unk00[4];
    float    rise04;                  /* +0x04 */
    float    step08;                  /* +0x08 per-second step */
    float    step0C;                  /* +0x0C per-frame step */
    float    t10;                     /* +0x10 */
    uint8_t  unk14[0x24 - 0x14];
    float    v24[3];                  /* +0x24 */
    float    weight30;                /* +0x30 */
    M1AiBody *body34;                 /* +0x34 */
    int32_t  i38;                     /* +0x38 */
    void    *slot3C;                  /* +0x3C */
    uint8_t  unk40[0x54 - 0x40];
    float    range54;                 /* +0x54 */
} M1AiRigH;

/* AI block of the same enemy (same layout as M1AiHostG with a different rig). */
typedef struct M1AiHostH {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    const void *moves30;              /* +0x030 */
    uint8_t  unk034[0x4C - 0x34];
    uint32_t flags4C;                 /* +0x04C */
    int32_t  turn50;                  /* +0x050 */
    int32_t  turn54;                  /* +0x054 */
    uint8_t  unk058[0x270 - 0x58];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRigH *rig278;                 /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    M1AiFn   act280;                  /* +0x280 */
    M1AiFn   move284;                 /* +0x284 */
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHostH;

#endif
