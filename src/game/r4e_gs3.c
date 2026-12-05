/* Area r4e, /GS file 3: movie scene init (0x001A0320). Names inferred. */
#include "r4e.h"

/* 0x001A0320: save both fade configs and reset them to transparent black at full
   level, reset the second heap and the scene block, load the movie resource 0xE6 if
   needed, load the shocks, then (for a message movie) the message bank and the stage
   table, and the shock table of the current video mode; finally show message 0. */
void r4e_MovieSceneInit(void)
{
    char path[0x100];
    R4eMsgReq req;
    int stage;
    int lang;
    volatile uint8_t *pg0 = r4e_fadeSlots3DE690[0].cfg.rgba;
    volatile uint8_t *pg1 = r4e_fadeSlots3DE690[1].cfg.rgba;
    *(R4eFadeCfg *)r4e_scene403950.fadeSave[0] = r4e_fadeSlots3DE690[0].cfg;
    *(R4eFadeCfg *)r4e_scene403950.fadeSave[1] = r4e_fadeSlots3DE690[1].cfg;
    pg0[0] = 0;
    pg0[1] = 0;
    pg0[2] = 0;
    pg0[3] = 0;
    r4e_fadeSlots3DE690[0].cfg.level24 = 1.0f;
    pg1[0] = 0;
    pg1[1] = 0;
    pg1[2] = 0;
    pg1[3] = 0;
    r4e_fadeSlots3DE690[1].cfg.level24 = 1.0f;
    r4_Heap2Init();
    sub_00075F00(r4e_scene403950.blk40);
    sub_0003FAB0(r4e_scene403950.msgTbl9A8, r4e_scene403950.blk40);
    r1b_ApplyLayout(r4e_scene403950.msgTbl9A8, 2);
    if (!sub_0004F6D0(0xE6)) {
        sub_0004FA70(0xE6, sub_00053820(4, sub_0004F680(0xE6), 0, 0));
        sub_0004F4E0();
    }
    sub_00038070(4);
    m1_ShkLoadAll1A00C0();
    lang = r4e_scene403950.mode28;
    stage = r4e_scene403950.stage20;
    a6b_Printf3(req.name04, 0x100, r4e_fmtMsg27B3F4, stage, r4e_langSfx337724[lang]);
    if (r4e_scene403950.mode28) {
        if (!r4e_scene403950.msg9C8) {
            sub_0004F580(&req, 0);
            sub_0004F4E0();
            r4e_scene403950.msg9C8 = sub_0004F6F0();
        }
        a6b_Printf3(path, 0x100, r4e_fmtMvst27B3D4, stage, r4e_langSfx337724[lang]);
        r4e_scene403950.stage38 = sub_00037550(path, 0);
    }
    if (r4e_scene403950.e34 == 1) {
        a6b_Printf3(path, 0x100, r4e_fmtMvsh27B3B4, stage, r4e_langSfx337724[sub_000529F0() + 1]);
        r4e_scene403950.shock3C = sub_00037550(path, 0);
    }
    sub_00075EF0();
    sub_00102FA0();
    if (r4e_scene403950.msg9C8) {
        sub_0003FC10(r4e_scene403950.msgTbl9A8);
        sub_0003FCB0(r4e_scene403950.msgTbl9A8, sub_0003FA70(r4e_scene403950.msg9C8, 0), 0, 20.0f, -1.0f);
    }
}
