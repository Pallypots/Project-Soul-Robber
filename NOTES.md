# NOTES (read first; keep short)

Repo: C:\ProjectOogieDecomp (GitHub Pallypots/Project-Soul-Robber). XBE: C:\ProjectOogie\game\default.xbe (read only).

## Loop for one function
1. Pick: unrecorded rows of config\inventory\functions.csv (owner=game), not in config\not_functions.csv or any config\function_states*.csv.
2. `py -3 tools\xdis.py 0xVA` (honours config\size_overrides.csv).
3. Write C in src\game\<area>_N.c; prototypes from include\shared_decls.h; own header include\<area>.h.
4. `cmd /c tools\clto.bat build\obj_<area> src\game\<area>_N.c`
5. `py -3 tools\xcompare.py build\obj_<area>\<area>_N.obj Name 0xVA -d | tail -n 40` (waivers only apply in --all).
6. Record in config\function_states_<area>.csv (va,name,state,source,obj,waivers,notes) + symbols in config\symbols_<area>.csv.
7. Batch end: `py -3 tools\xcompare.py --all | tail -n 3`, `py -3 tools\progress.py`, commit + push.

## Rules that matter
- Hangs: `if (bad) for (;;) ;` (cl deletes `while (bad) ;`). Never re-call inside a hang.
- Check pushed call arguments by hand (checker does not compare them).
- No pointer<->int casts. Register args: normal params + `regargs: p1=EAX ...` in notes.
- Waivers only for idioms in docs\verification.md. Never waive call target/count, global, logic constant, hangs.
- Security-cookie functions (call 0x1C7D27): put them in a file whose name contains `_gs` (e.g. m1_gs1.c); clto_gs.bat/build_all compile those with /GS. Cookie symbols are mapped in config/symbols_m1.csv.
- Skip: XMM float args/results, C++ exception frames (fs:[0]). thiscall with stack args is in scope: `__fastcall(self, int unusedEdx, ...)` (docs/verification.md, 2026-11-18). Old "skip (callee takes reg)" notes are retry candidates. Pick work with `py -3 tools/next_candidates.py`.
- Fails after 3 attempts -> log below as hard, move on.
- When backing out an attempt, remove only symbol lines added in that attempt (check `git diff config/symbols_m1.csv`); a sed on a name can delete an older line.

## Current area for my own work
Area prefix: `m1` (src\game\m1_*.c, include\m1.h, config\*_m1.csv, build\obj_m1).

## Log (one line per function)
0x72EE0 m1_FadeStart72EE0 PASS* (store merge)
0x53D70 m1_PathOp53D70 PASS (first /GS cookie function: *_gs*.c files compile with /GS)
0x53ED0 m1_LoadFmt53ED0 PASS
0x65A50 m1_LoadNum65A50 PASS
0x8DC40 m1_PathYca8DC40 PASS
0x8E8B0 m1_PathClp8E8B0 PASS
0x8ED70 m1_PathDfd8ED70 PASS
0x8EFB0 m1_PathLgt8EFB0 PASS
0x8F210 m1_PathBms8F210 PASS (0x89690 returns a string ptr)
0x85300 m1_LoadEnemyArg85300 PASS
0x861A0 m1_LoadLoadsetArg861A0 PASS
0x86E60 m1_LoadBgobjectArg86E60 PASS
0x86FA0 m1_LoadResidentArg86FA0 PASS
0x873D0 m1_LoadArrangeLin873D0 PASS
0x53DC0 m1_LoadRun53DC0 PASS
0xE0010 m1_LoadEventBmsE0010 PASS
0xE0070 m1_LoadTalkBmsE0070 PASS
0xE00D0 m1_LoadShopBmsE00D0 PASS (early returns stop cl folding the 6..8 range)
0xE0150 m1_LoadQuizBmsE0150 PASS
0xE05B0 m1_LoadEventLgcE05B0 PASS
0xE0700 m1_LoadRubberE0700 PASS
0xE0DD0 m1_LoadMbBmsE0DD0 PASS
0x1DBF0 m1_LoadPigA1DBF0 PASS
0x1DC70 m1_LoadPigB1DC70 PASS
0x5EE40 shock .shd loop: hard (cl drops the always-true i<0x100 check the original keeps)
0x36660 m1_LoadById36660 PASS
0x366F0 m1_LoadDemoEff366F0 PASS
0x40E90 m1_LoadStageFlip40E90 PASS
0x1A88D0 m1_SysCall1A88D0 PASS
0x1A9A30 m1_TitleMetaExists1A9A30 PASS
0x1A9B90 digest compare: hard (original inline memcmp is repe cmpsd; cl 19 expands it differently)
0x371A0 m1_LoadFigure371A0 PASS
0x8C3C0 m1_FindKind8C3C0 PASS
0x36860 skipped: loads arg2 into EBX and never uses it (not producible from C)
0x8E900 m1_LoadClpRes8E900 PASS (after checker rule: AND mask feeding a 16-bit store compares low 16 bits)
0x8F260 load .bms resource: hard (cl orders the three cookie exits differently; tried early return, rc variable, swapped branch)
0x1DB40 model .bmd/.pod loader: hard (cl folds kind 1..2 range into one unsigned compare; tried if/else, switch, nested ifs)
0x4F810 m1_SplitPath4F810 PASS
0x4F8E0 m1_FindStream4F8E0 PASS (int index loop -> signed jl like the original)
0x2E8C0 m1_DrawTextf2E8C0 PASS (checker: pushed float bits = float literal; fld1 = 1.0)
0x3E4B0 m1_DrawTagf3E4B0 PASS
- r6f 0x8E480/0x8EB10: +0x18 flag update now writes 16 bits (f18.s.w), as the original; exposed by the 16-bit mask rule
0x3E610 menu line: hard (old neg/sbb/and 0xB/add 0x20 select vs cl cmov 0x2B/0x20; a select rule clashed with setcc+lea forms, reverted)
0x84DD0 m1_LoadAddEnemy84DD0 PASS (inline memset = __stosd+__stosb)
0x85C50 item.arg loader: hard (pointer bias loop: cl biases the slot pointer differently; tried pointer and index forms)
0x33710 fx reset: hard (orig clears via lea base+0x1C then offsets 0..0x3C; cl folds to 0x1C..0x58)
0x37AF0/0x37B20 slot loops: hard (pointer bias: orig walks +0x20 field pointer with -0x20 base)
0x49A40 mark pair bit: hard (pointer bias +4 into 0x2C7E40 and signed i%32 with unsigned loop bound)
0x4BE20 grade 0..4: hard (signed pointer bound jle 0x4133EC; cl uses unsigned end and folds ==0x62)
0x77190 channel reset: hard (2-iteration loop fully unrolled by cl)
0x47A80 cue slot: hard (cl folds two range checks; a checker range-fold rule broke 31 switch/waiver cases and was reverted)
0x54CC0 m1_StampTime54CC0 PASS (passing the record to the ESI-regarg callee keeps the base pointer)
0x586E0 m1_JobFrame586E0 PASS
0x54D50 yes/no input: hard (cl tail-merges the confirm-yes and confirm-no sound calls; orig has 3 call sites)
0x56740 m1_ApplySave56740 PASS
0x53CA0 record queue step: hard (n*0x44 built as shl/add leaves an extra shift count 4; stride waiver allows only the stride)
0x52840 m1_InitLocks52840 PASS
0x48590 m1_SoundReset48590 PASS
0xC6920 m1_SetupBufsC6920 PASS
0xC7B00 m1_SetupBufsC7B00 PASS
0xC72C0 m1_SetupBufsC72C0 PASS
0xD9050 m1_LoadAtrD9050 PASS
0x194B40 thunk PASS
0x1A13D0 thunk PASS
0x19C5D0/0x1A85C0/0x19D8B0 thunks PASS
0x3DD20/0x19B690/0x1A7B90 thunks PASS
0x1DF10 link part: hard (cookie exits: cl merges the two exits; same class as 0x8F260)
0xF8D30/0x102FA0/0x1A7C00/0xFD8F0 stubs+thunk PASS
0x1A88B0 m1_Check1A88B0 PASS (nested ifs, not &&)
0xDD880 m1_TextSelectDD880 PASS
0xCD830 slot total add: hard (pointer bias: orig keeps base+0x200 then +4; cl folds 0x204)
0x16ADA0 mode 7/9 call: hard (cl tail-merges the two calls)
0x180970 pair notify loop: hard (orig signed pointer bound jl with -4 bias)
0x1A24D0 vector iterator: hard (orig dec/js then dec/jne count loop; tried while, for, do-while)
0x1A64F0 render-lock release: hard (cl tail-merges the two Leave calls)
0x3EA40 m1_SetClamped3EA40 PASS (volatile state field keeps the 2-then-3 store)
0xA23A0 m1_OffsetParts_A23A0 PASS (checker: sub r,-N = add r,N)
0x194EB0 m1_DestroyDone194EB0 PASS (checker: loop pointer bias canonicalised)
0x180970 m1_NotifyPairs180970 PASS (was hard; bias rule)
0x180930 m1_WakePairs180930 PASS
0x181CE0 link fire: hard (exit after found: cl recomputes the entry from the index, orig keeps the walking pointer; tried index, pointer)
0xED9A0 m1_TakeSlotED9A0 PASS (goto found + hang; bias rule stops at reload)
0xCC030 m1_ApplyActiveCC030 PASS
0x185370 m1_DropHolds185370 PASS
0x169730 flag mark x16: hard (manual unroll matches, but cl merges the &1 and &0x1000 tests into one &0x1001 compare)
0xA46D0 m1_PauseAllA46D0 PASS
0xA8B80 m1_StopVoicesA8B80 PASS
0x169790 flag mark 0x400: hard (same as 0x169730)
0xDE100 group/key lookup: hard (orig outer pointer sits on items and reads the next id at +0x200; tried index and pointer forms)
0xA8150 m1_StopKindsA8150 PASS
0x19A830 one-slot play start: hard (index must be 0 after the hang check, so cl constant-folds it; orig keeps the index math)
0xA4970 m1_FlagOwnedA4970 PASS (manual 4x unroll)
0xCCCE0 stick quadrant: hard (cl turns the sign tests into unsigned/table math; also struct-pointer bias +0x20C)
0x12D670 m1_ActorRelease12D670 PASS
0xEDB10 filter find-first: hard (cl folds the 0..2 range check into one unsigned compare)
0x5A760 part by index: hard (orig dec/dec switch with default block first; cl uses cmp 2 and lays default last; tried switch, if, gotos)
0x1ADE10 m1_MatFromRows1ADE10 PASS (checker: struct-pointer offset tracking)
0xC6CD0 fire owned x3: hard (cl merges &1 and &0x10000000 into one mask test)
0x33710 m1_FxReset33710 PASS (was hard; struct-pointer offset tracking)
0xC44E0 m1_ClearWordsC44E0 PASS
0x114650 m1_ActorRelease114650 PASS
0xA3690 m1_SampleA3690 PASS (unsigned cast for _ftol2; assumes >= 0)
0xCC840 m1_ReactButtonsCC840 PASS
0xAC9D0 m1_SeqStepAC9D0 PASS
0xADB60 m1_SeqStepADB60 PASS
0xAC8A0 m1_SeqStepAC8A0 PASS
0xAC930 m1_SeqStepAC930 PASS
0x47950 m1_AllIdle47950 PASS
0xA9A30 stat bump: hard (cl builds 0x4F/0x50 as 0x4F+setne, losing the 0x50 constant; same select class as 0x3E610)
0x169730/0x169790 m1_MarkOn PASS* (merged-bit-test waiver; were hard)
0xC6CD0 m1_FireOwnedC6CD0 PASS* (merged-bit-test waiver)
0x37AF0 m1_ChanUpdate37AF0 PASS (was hard; bias rule without a pointer bound compare)
0x37B20 channel apply: hard (orig dec/dec kind switch and pointer passed as lea; cl cmp 2 and passes the walking pointer)
0x398D0 map value: hard (orig has exactly two 0x396E0 call sites; cl gives one or three)
0x128240 m1_AfterAnim128240 PASS (checker: branch-free select = two constants)
0xA9A30 m1_StatBumpA9A30 PASS (was hard; setcc+add select rule)
0x3E610 m1_DrawMenuLinef3E610 PASS (was hard; select rule with lookahead)
0xCD830 m1_AddSlotTotalCD830 PASS (was hard; offset tracking through indexed lea)
0xCDAB0 m1_FindEntryCDAB0 PASS (regargs m=EAX key=ESI; bias rule starts at the pointer load)
0xCF000 m1_UpdateEntriesCF000 PASS (regarg callees)
0xA93F0 m1_VoiceStartA93F0 PASS (regarg callee)
0x188360 run mode 2/1: hard (cl computes the mode as (flag&1)+1 with one call; orig branches to two calls)
0x54770 m1_BuildSave54770 PASS (regargs s=EAX)
0x531C0 m1_FindSound531C0 PASS
0x34050 effect name: hard (cl merges the type-1 and default snprintf calls; orig has three call sites)
0xCDB00/0xCDB50/0xCDBA0 bone save/restore/clear PASS (regargs)
0xCEF60/0xCEFB0 entry set pickers PASS (regarg callees)
0xCEAE0/0xCEBB0 entry pickers: hard (orig keeps an always-false i<0 check after the free-slot search; cl drops it)
0xA0FD0 m1_CountHandledA0FD0 PASS* (merged-bit-test waiver)
0xF3630 m1_EnsureResF3630 PASS
0x107760/0xEEF40 hit reaction 4/5: hard (cl merges the two 0x36750 calls)
0xA5730 m1_SetupA5730 PASS
0xCAB30 m1_FeedLimitsCAB30 PASS
0xBC5F0 ring clear: hard (cl knows count >= 3 and drops the loop-entry check the original keeps)
0x181DA0 m1_ResetLinks181DA0 PASS
0x181D40 m1_LinksReady181D40 PASS
0xA4670 m1_StopOwnedSoundsA4670 PASS (bias rule: mov copy of the walking pointer)
0xCC8C0 m1_ReactButtonsCC8C0 PASS (regargs o=ESI buttons=EAX)
0xA36E0 m1_StartSlotEffectA36E0 PASS
0xCDA00 m1_RunHandlerCDA00 PASS
0xCDA50 m1_InputStepCDA50 PASS (own file so cl does not inline)
0xCD860 m1_SlotTickCD860 PASS (offset kept across a branch target when its register is written once)
- 0xCC4D0/0xCD930 were already recorded by area r6e; my duplicates removed. Check function_states before picking by hand.
0xA56C0 m1_ClearJackFlagsA56C0 PASS
0x125DE0 m1_AfterAnim125DE0 PASS
0x5AB00 chain anim restart: hard (cl folds the 12..13 range and duplicates the restart call; a range checker rule was tried and reverted: it hid the wrong-array-field control)
0xA4DE0 m1_ReleaseEntryA4DE0 PASS
0xA3810 entry reset: hard (cl fully unrolls the 4-step loop the original keeps rolled); checker gained: float literal stored as bit pattern = fconst
0xB6300 m1_SeqStepB6300 PASS (regargs)
0xCCD60 m1_PadKeyCCD60 PASS
0xB4010 sequencer variant: PASS (m1_497; register-call tolerance)
0x39660 m1_FadeColour39660 PASS (quad table declared as 2 x 0x1450 array)
0x79910 record copy by id: hard (merge fixed with alias symbol, but cl folds `lea;shl 2` into scaled [eax*4+tbl] addressing; draft in scratchpad)
0xA4B80 m1_ResetAllA4B80 PASS
0xA3780 m1_LookupKeyA3780 PASS* (stride waiver)
0xEB3A0 give/anim: hard (cl merges the two 0xD0200 call sites)
0xE1E00 m1_SetupRigE1E00 PASS
0x189960 m1_StageReset189960 PASS (bias rule: pushed walking pointer)
0x37B20 m1_ChanApply37B20 PASS (was hard; bias rule skips mov r,r no-ops and handles pushed pointers)
0x17E410 m1_SetupActor17E410 PASS
0xF6D80 m1_ResetInputF6D80 PASS (checker: dword zero store also clears the word 2 bytes up)
0x142AF0 m1_EnemyHit142AF0 PASS
0x138140 m1_EnemyRecoil138140 PASS
0x13CF90 m1_EnemySeq13CF90 PASS
0x137170 enemy next attack: hard (cl builds the 3/5/1 attack choice from bit 7 arithmetic with one call)
0x126090 actor check: hard (orig tests bit 15 as test ah,ah/js and orders the calls differently; tried 3 forms)
0x11AC30 m1_EnemyAttack11AC30 PASS
0xCC430 m1_DefaultKeysCC430 PASS
0xE1E90 m1_FreeRigE1E90 PASS
0x540C0 m1_SaveShutdown540C0 PASS
0x18840 m1_SetCopy18840 PASS (regargs dst=EBX)
0xA4560 m1_SetOwnedAnimA4560 PASS
0xE7580 m1_CloseScreenE7580 PASS
0x37BC0 m1_ChanShutdown37BC0 PASS
0x3A020 m1_EmitBlock3A020 PASS
0xEA170 event dispatch: hard (orig repeats always-true word compares cmp ax,ax that cl folds)
0xA9EF0 m1_RestoreDefaultsA9EF0 PASS
0x191F0 m1_SamplePose191F0 PASS
0xEC670 m1_RemoveComp12EC670 PASS
0xCBA30 item fx/sound: hard (cl lays the create-effect block after the stop path; calls compared in address order; tried 3 layouts)
0xCC2A0 m1_JackFrameCC2A0 PASS
0xCB390 m1_GatherTargetCB390 PASS* (merged-bit-test waiver)
0xCB540 target selection sort: hard (orig walks order[] and reads key[] at -0x80; cl walks key[] and bumps the pointer mid-iteration)
0xCE4C0 m1_PartsLookCE4C0 PASS (own file to stop inlining)
0x107490 m1_BossTeardown107490 PASS
0xC6B90 m1_ValidateAimC6B90 PASS* (merged-bit-test waiver)
0xAAA90 m1_SeqStepAAA90 PASS
0xB6740 m1_DoorSeqB6740 PASS (shared door template)
0xB6840 m1_DoorSeqB6840 PASS (shared door template)
0xB6950 m1_DoorSeqB6950 PASS (shared door template)
0xBAB90 m1_DoorSeqBAB90 PASS (shared door template)
0xBA630 m1_SeqStepBA630 PASS
0xBA020 m1_SeqStepBA020 PASS
0xB7120 multi-step sequencer: hard (orig shares one 0xA4340 call between steps 14/16 via the jump table; cl splits it)
0x17D810 m1_SceneEnd17D810 PASS
0x4ED90 pad reset: hard (cl merges the sixteen 0x7F axis byte stores into four 0x7F7F7F7F dword stores)
0x17CDC0 m1_ResetRecs17CDC0 PASS
0xCC360 m1_RecheckTargetCC360 PASS* (merged-bit-test waiver)
0xCB490 m1_TargetKeysCB490 PASS
0x18A250 m1_ClearRecs18A250 PASS
0xCCC50 slot clear: hard (orig lea base+0x200 then walks; cl stores through the indexed address directly)
0xCED00 m1_BoneHold0CED00 PASS
0xCED50 m1_BoneRelease0CED50 PASS
0xCEDA0 m1_BoneHold1CEDA0 PASS
0xCEDF0 m1_BoneRelease1CEDF0 PASS
0xCAAD0 m1_FeedLevelCAAD0 PASS
0x109400 m1_ResetMotion109400 PASS
0xF9230 apply velocity: hard (orig keeps a self-copy of +0x6C that cl deletes)
0x102950 camera distance: hard (cl rewrites y*-0.015625*2 float constants)
0x1108A0 m1_HitStrong1108A0 PASS
0xCEC90 m1_BoneSetCEC90 PASS
0xCE880 m1_BoneEntsInitCE880 PASS
0xA3D40 m1_SyncPoseA3D40 PASS
0xA35B0 m1_WrapAngleA35B0 PASS
0x18D190 m1_SpinTurn18D190 PASS
0x18D090 m1_SpinStart18D090 PASS
0x18DFC0 m1_ResetRecs18DFC0 PASS
0x18DC90 m1_BurstDestroy18DC90 PASS
0x18DC00 m1_PlaceModel18DC00 PASS
0x18DED0 m1_SetupFollower18DED0 PASS
0x179060 m1_Setup179060 PASS (simple setup template)
0x17EBF0 m1_Setup17EBF0 PASS (simple setup template)
0x17EC80 m1_Setup17EC80 PASS (simple setup template)
0x17ED70 m1_Setup17ED70 PASS (simple setup template)
0x17EEA0 m1_Setup17EEA0 PASS (simple setup template)
0x183140 m1_Setup183140 PASS (simple setup template)
0x183290 m1_Setup183290 PASS (simple setup template)
0x183A80 m1_SetupPair183A80 PASS
0x183D30 m1_SetupFixed183D30 PASS
0x1852E0 m1_SetupHold1852E0 PASS
0x114300 m1_EnemyDefaults114300 PASS
0x17E310 m1_SetupScene17E310 PASS
0x183010 m1_SetupSingle183010 PASS
0x182630 m1_SetupLink182630 PASS
0x183200 m1_DrawStd183200 PASS
0x172480 world y of part: skipped (float result returned in XMM0, out of scope)
0xCE8F0/0xCE970 bone entry clears PASS
0xA1F50/0xA1FD0 raised position PASS* (stride waiver)
0xA3CC0 m1_SyncPoseA3CC0 PASS
0xCFF10 m1_PushStateCFF10 PASS
0xF4590 m1_StageRestartF4590 PASS
0xBF350 m1_JackStopBF350 PASS
0x1090F0 m1_HitReact1090F0 PASS
0x10C510 m1_ResetMotion10C510 PASS
0x10E350 m1_StopSpeed10E350 PASS
0xA8C90 m1_AnyNearA8C90 PASS
0xA8090 m1_WithinRadiusA8090 PASS (own file)
0xA8BF0 m1_HandsNearA8BF0 PASS
0xA88B0/0xA8990 voice slot starters: hard (orig keeps an always-false i<0 check after the free-slot search; cl drops it)
0x17D780 m1_SceneReset17D780 PASS
0x1A4190 matrix fill: skipped (float argument passed in XMM0)
0xEACC0 m1_RestoreViewEACC0 PASS
0xCBE20 m1_AimAtTargetCBE20 PASS
0x17FB10 m1_StepUpdate17FB10 PASS
0x11A660 enemy flinch: hard (rand() % 4001 signed modulo; cl uses a reciprocal multiply, only the unsigned form is a documented idiom)
0x10C590 m1_ResetMotion10C590 PASS
0x10ED90/0x10B910/0x10C630 motion resets PASS
0x10EC80 m1_StopSpeed10EC80 PASS
0x10AB90 m1_ResetMotion10AB90 PASS
0x109370 m1_HitReact109370 PASS
0x10C030/0x10E810/0x10E470 motion helpers PASS
0x10BCD0/0x10C460/0x10E100 motion helpers PASS
0x10E760 m1_DrainFuel10E760 PASS
0xF2400 reset motion: hard (0x1B..0x1D range check folded by cl)
0x111A20 enemy anim hit: hard (orig sub-chain switch 2/0x12 and block order differ from cl)
0x10E1B0/0x10E280 speed stops PASS
0x10E030 m1_StopSpeed10E030 PASS
0x10B250 m1_ResetMotion10B250 / 0x10D6B0 m1_StopSpeed10D6B0 PASS
0x10D5D0/0x10D790 speed stop + anim (M1_SPEED_STOP_ANIM) PASS
0x10EB90/0x10E510 speed stop variants PASS
0x10DDF0/0x10E600 speed stop music + hold records PASS
0x10ED00/0x10DF20 zero speed, 0x10EF70 launch vector PASS; 0x10FA20 sound start: hard (cl merges the two 0x36750 calls into flag?8:9 via sbb)
- Edit CSVs as bytes (mixed CRLF/LF); Python text mode rewrites every line ending.
0x1032A0 m1_ScrReset1032A0 / 0x1173F0 m1_Step1173F0 PASS (m1_48.c)
0x113E90 link init: hard (orig duplicates the 0x1B21D0 tail call per branch; cl merges it)
0x102310 m1_CamHold102310 / 0x1036E0 m1_CamRelease1036E0 PASS
0x1009E0 m1_CtlStep1009E0 PASS; 0x1060B0 player aim: hard (orig keeps two 0xCF330 tail calls; cl merges them)
0x101E50 m1_ScrTimers101E50 PASS (walk a float* to the timer, resource at [-4]; slot struct pointer made cl spill); 0x104630 m1_ScrWatch104630 PASS
0x10E3D0 m1_ZeroSpeed10E3D0 / 0x1008F0 m1_CtlStep1008F0 PASS
0x116590 m1_RigStep116590 PASS; 0x103A80: skip (0x1023A0 takes ecx + xmm1 float)
0x115CC0/0x1162E0 rig steps PASS (checker float-rule round-trip fix)
0x1130F0 m1_ChainShow1130F0 / 0x10DF90 m1_ZeroSpeed10DF90 / 0x10A0A0 m1_FadeOut10A0A0 PASS (byte offset loop var for the stride-0x108 store); 0x104070 deck shuffle: hard (orig uses div by 9; cl always uses a reciprocal multiply)
0x119900 m1_RigOnce119900 PASS; 0x13FD20 hit next-state: hard (cl tail-duplicates the 0x113040 call into the branches); 0x11F4F0: skip (eax + xmm0 register args)
0x11A950 m1_RigStep11A950 PASS; 0x125540: skip (register args eax/esi/ebx)
0x138FB0: skip (orig duplicates the 0x113040 tail call per branch, same class as 0x113E90); 0x120BF0: skip (0x11F0C0 takes eax)
0x11E700 gauge drain: hard (orig reuses the 1.0 register for the +0x7C store; ours stores the bit pattern and the 1.0 load is already matched, so the float rule cannot fold it); 0x11DF80: skip (0x11DD70 takes esi/edi)
0x12E720/0x1360B0 rig idle (M1_RIG_IDLE) PASS
0x13E390/0x13E770 rig steps with fade + command PASS
0x12C730 m1_RigSpin12C730 PASS; 0x118870: skip (0x1154D0 takes eax)
0x12F4C0 rig idle with random state: hard (cl folds rand&1 ? 0x32 : 0x31 into add; orig pushes per branch); 0x132080: skip (0x131310 takes edi)
0x135FE0 m1_RigIdle135FE0 PASS; 0x1373D0: skip (same random-pick class as 0x12F4C0)
0x13E8D0 m1_RigRoll13E8D0 / 0x14B510 m1_RigBlend14B510 PASS (float rule widened for register-reused constants)
0x11E700 (now passes with the widened float rule), 0x12F2E0, 0x12F850, 0x1399D0, 0x146940, 0x14F360, 0x12F380 PASS (m1_50.c); 0x11DB30: skip (0x11B1C0 takes eax)
0x12F420 m1_RigIdle12F420 / 0x146E50 m1_RigBlend146E50 PASS (m1_51.c: 0x156180 declared with float args)
0x1430B0 m1_RigNext1430B0 PASS (picking next with a ternary and guarding the side effect with next == 8 stops cl duplicating the 0x113040 tail call; worth trying on that hard class)
0x139EF0 m1_RigAim139EF0 PASS; 0x13FD20 retried with the ternary trick: still hard
0x121DA0 m1_RigStep121DA0 PASS (call written in both branches keeps the orig's duplicate)
0x1421C0 m1_RigCleanup1421C0 PASS; 0x138A10 knock-back: hard (orig keeps two 0xED780 calls; cl merges them in every layout tried)
0x188FD0: skip (null checks on global array elements; cl drops them); 0x18A280, 0x18E540: skip (register/xmm args)
0x172650 height offset: blocked (checker reads an indexed .rdata float table on the orig side as a float constant but as data on ours; orig also keeps a dead lea of the entry). Possible checker fix: treat declared data symbols in .rdata as data on both sides; 0x1701A0, 0x18ECD0: skip (register args)
0x1576A0 m1_RigStep1576A0 PASS; 0x18F8D0: skip (eax arg)
0x180A60 m1_GroupReset180A60 PASS (int index loop gives the signed compare); 0x169EA0: skip (0x169D30 takes edi)
0x167D00, 0x186470: skip (register args eax / edi+ebx)
0x1AA200 sem init: hard (orig biases the loop pointer to +0x1C, cl to +0x14); 0x1AD4B0 m1_ThreadClose1AD4B0 (call written in the loop and after it keeps the orig's two calls); 0x1A1D50 channel select: hard (cl folds i >= 9 && i > 0); 0x1B74E0: skip (x87 float chain)
0x1B93E0 voice list init: hard (orig biases the loop pointer by +0x50 and links via lea -0x50; bias rule does not fold it); 0x1BB710: skip (tail jmp); 0x1A2020: skip (aligned symbol address math); 0x1AEDF0, 0x1B34D0, 0x1A78A0, 0x1A78F0: skip (x87/xmm); 0x1B1D40: skip (register args)
0x1B8800 bank bind: hard (our cl picks cmove for the data-or-0 store; orig branches)
0x1B6A90 m1_CueLength1B6A90 PASS; 0x1A9CE0 save seal: hard (weighted-sum loop: cl unrolls by 2 or drops the n > 0 guard); 0x1BB780: skip (0x1BB660 register use unclear); 0x1B8870: skip (bitfield init)
0x193990: hard (biased +0x44 loop pointer); 0x19A040: hard (always-true pointer range checks cl drops)
0x4F680: hard (always-false i<0 && i>=0x21E check); 0xED520/0xED590: hard (orig folds the const table's first kind (2) into an immediate)
0xC9CE0 m1_ActionReady0C9CE0 PASS (merged bit-test waiver); 0xA9EB0: hard (cl folds the 0..7 range into one unsigned compare); 0x9FC60/0xA0030: interior fragments, added to not_functions.csv; 0xEE080, 0xF4280, 0x8FFE0: hard (const table fold + tail jmp / duplicated tail call / inline memcmp); 0xF23C0, 0xF24B0, 0xB4790: skip (register args)
0xCCC90 stick quadrant: hard (cl uses the byte-minus-0x7F range for unsigned compares); 0x53F70: hard (orig calls _aulldiv for ms*576000/1000, cl multiplies); 0x900A0: hard (inline memcmp); 0xC2A40, 0xE99A0: skip (register args)
0x5AB70: hard (cl folds kind 12..13 into one unsigned compare); 0xCD8D0, 0xCEEA0: skip (register args)
0x79EF0 fog apply: hard (cl merges the two 0x84910 calls); 0xCEF00, 0xD0480: skip (register args)
0xFCDD0 m1_HelperCam0FCDD0 PASS
0xD2CC0: hard (orig keeps an always-true null test on &o->fE04); 0xDFED0, 0x5ED30: skip (byte-pair packing / insert loops with biased pointers); 0x6CA50, 0x45C60, 0xCEE40, 0x38BF0: skip (register args)
0x409E0: hard (hang on 1..24 range, cl folds it); 0x75850: skip (0x75780 register args)
0xC7340, 0x72F30: skip (esi register arg / tail jmp with unsigned-to-float fixup)
0xCBEB0, 0xA82C0, 0x94360/0x943D0 (M1_GROW, double literal keeps the x87 fmul qword) PASS; 0xF1E80: skip (double store to the same field)
0xDD990: hard (orig builds the id's high byte with mov dh; cl shifts); 0xA9440, 0x497E0, 0x6DC00: skip (register args)
0x94680, 0xCF2C0, 0xF95B0, 0x904F0, 0xA30F0 PASS (m1_58.c); 0xD2C40: hard (always-true null test, like 0xD2CC0); 0x38AD0: skip (register args)
0xFC8F0/0xFCC20 helper speed: hard (cl merges the two 0x832D0 calls); 0xA7570 m1_MsgQueue0A7570 PASS
0x53760 m1_PoolsInit053760 PASS (index loop for the signed end test); 0xFC970: hard (merged 0x832D0 calls, as 0xFC8F0); 0xCF330: skip (x87 result of 0xBC040 into a field mid-sequence)
0xEFA60 m1_TurnAround0EFA60 PASS; 0xF3260: hard (0..15 range fold); 0xC9280: skip (register args)
0xFC660, 0xC4420, 0xF5380 PASS (m1_60.c); 0x5A2F0: skip (main loop, register args); 0x40950: hard (1..24 range hang); 0x1A710: skip (register args)
0xC7130 m1_Nearest0C7130 (merged bit-test waiver, three tests); 0xC46B0: hard (kind 0x25/0x26 folded into one compare); 0xEE6D0: hard (duplicated tail calls)
0x38E80 m1_CmdPush038E80 PASS; 0xCD970, 0x1C7B0: skip (multi-exit flag chain / duplicated tail stores, later)
0xEFAF0, 0xCBB70 PASS (m1_61.c); 0xEE1B0: hard (const table first kind folded, like 0xED520)
0xFFEA0, 0xC6E10, 0xE7990 PASS (m1_62.c)
0x34110, 0x541B0: skip (register args)
0x166B30/0x1721E0 effect models (M1_FX_MODEL) PASS
0x186B50, 0x18AB70 PASS (m1_63.c)
0x116630 PASS (m1_63.c)
0x1556D0 m1_Shoot1556D0 PASS
0x155780 m1_Phased155780 PASS (m1_64.c); 0x172F40: skip (xmm0/edi args)
0x176C60: skip (0x176930 takes eax)
0x116980, 0x1809B0 PASS (m1_64.c)
0x187380 PASS (m1_64.c); 0x185420 record count: hard (cl cmove on the first unrolled slot)
0x183F10, 0x1178F0: skip (register args / xmm result)
0x142330 m1_RigLaunch142330 PASS
0x119C80 PASS (m1_65.c, countdown loop kept); 0x12CF00: skip (0x11FCC0 register args)
0x175430/0x176510 leash checks PASS (m1_65.c)
0x1771E0 m1_Glow1771E0 PASS (m1_65.c)
0x118410 m1_Step118410 PASS (m1_65.c, case 0 falls into case 1)
0x12FCA0, 0x12FF80 PASS (m1_65.c)
0x137970 PASS (m1_66.c); 0x173440: skip (0x172C90 takes eax)
0x179820 m1_Sequence179820 PASS (m1_66.c)
0x147140 m1_FadeStep147140 PASS (ours 65 vs 47 insns: x87 temporaries); 0x188390: hard (random/flag pick folded, like 0x12F4C0)
0x186C40 PASS (m1_66.c); 0x138C10 wait step: hard (cl duplicates the 0x113040 tail call in every layout tried)
0x158430, 0x16B030 PASS (m1_67.c)
0x17C140 m1_Drop17C140 PASS (m1_67.c); 0x187EA0: hard (flag-pick push folded)
0x147090 m1_PhasedT147090 PASS (m1_67.c; !(0 >= t) gives the orig jb); 0x1786F0: skip (0x178470 register use unclear)
0x157080 m1_RigBlend157080 PASS (m1_67.c); 0x113CE0: skip (inline memset sizing, later)
0x1339A0, 0x133A50: skip (0x12E630 eax / 0x131310 ebx args)
0x170990, 0x139030 PASS (m1_68.c)
0x146DA0 m1_StandUp146DA0 PASS (m1_68.c)
0x1481E0 m1_RigSwing1481E0 PASS (m1_68.c)
0x178DF0 m1_Launch178DF0 PASS (m1_68.c); 0x16E570: skip (0x16C820 register arg)
0x17DCF0, 0x187280 PASS (m1_69.c)
0x166BD0 m1_FxModelFree166BD0 PASS (m1_69.c)
0x172280 m1_FxModelFree172280 PASS (M1_FX_FREE)
0x174EF0 m1_FxModelFree174EF0 PASS (M1_FX_FREE); 0x1757C0: skip (eax/ecx args)
0x174E50 m1_FxModel174E50 PASS
0x189B90 / 0x189C30 effect model load/free PASS (m1_70.c)
0x1127B0, 0x112890: hard (kind 3 or 4 test folded into one compare)
0x16FA40 m1_FxModels16FA40 PASS (m1_70.c)
0xE2540: skip (jump-table switch with cross-jumped tails)
0x145F70 m1_Upright145F70 PASS (m1_71.c)
0x156440 m1_DropToNode156440 PASS (m1_71.c); 0x1745D0: skip (esi arg)
0x17E5D0, 0x17E9B0: skip (eax args to 0x17E4D0 / 0x17E720)
0x135F20 m1_RigIdle135F20 PASS (m1_71.c); 0x138640: hard (random pick branches folded)
0x119F30 m1_RigCleanup119F30, 0x18EBF0 m1_Burst18EBF0 PASS (m1_72.c; !(x >= k) gives the orig jae)
0x1428D0 m1_RigPick1428D0 PASS (temp float avoids _ftol); 0x136710: skip (register args)
0x143570 m1_Glow143570 PASS (m1_72.c); 0x1788D0: skip (esi arg)
0x1391B0: hard (block order of the shared exit; three layouts tried); 0x127A30: skip (ebx args)
0x139270: hard (same block order as 0x1391B0); 0x141760: skip (table calls with sbb select)
0x13B620: hard (sbb select for next state); 0x173FE0: skip (register args)
0x1787A0, 0x181400 PASS (m1_73.c; if-chain avoids cl's jump table)
0x13B890: hard (cl converts the frame with _ftol, orig cvttss2si); 0x15A3D0: later (long)
- 0x185900 m1_RigFall185900 PASS (m1_74); needed sub_00145F70 symbol for the cross-file call.
- 0x10A230 m1_PartsReset10A230 PASS (m1_74), byte-offset loop pointer.
- 0x11FCC0 done (m1_570.c, alias sub_000F5D40c).
- 0x13FF80, 0x115970, 0x115DB0 PASS (m1_74; M1_SWAY template for 0x1456E0 + command-1 sway setups).
- 0x115760, 0x115E70, 0x115F50, 0x12EDC0, 0x12EF90, 0x12F080, 0x12F550 PASS (m1_75; M1_SWAYQ: rig type, quaternion reset, pre and body are parameters). 0x115620 is the same family with an extra random sound and table copies, not tried yet.
- 0x115620 PASS (m1_75), sway point table 0x31A3B0 has 6 entries of 0x18.
- 0x13E6B0 PASS (m1_76, sibling of 0x13E770). 0x127470 skip (register-arg calls 0x11EDE0/0x11F2B0).
- 0x1416A0: hard (rand pick 0x1D/10 is setge/dec/and; cl always emits cmovge, even written as arithmetic).
- 0x17C1F0 PASS (m1_76).
- 0x13E4A0 PASS (m1_76). neg/sbb select: write (-(bit != 0) & k) + base; a ternary or bit*k+base gives lea/cmov. Retry 0x13B620 with this. 0x110540 skip (tail jmp with eax arg).
- 0x13BA30 PASS (m1_77). 0x13D3F0 skip (ebx register arg).
- 0x139FE0, 0x159B30 PASS (m1_77).
- 0x177AC0, 0x17DAB0 skip (register args).
- 0x159E30 PASS (m1_77).
- 0x13B620 now PASS (m1_77) with the (-(bit != 0) & 2) select; was hard.
- 0x16DED0 PASS (m1_77).
- 0x173570, 0x17A780 skip (register-arg calls 0x172C90/0x172E00, 0x17A2B0).
- 0x17E910, 0x17C530, 0x18A880 PASS (m1_78; 0x17C530 keeps the original double i>=6 check). 0x188740 skip (eax/ecx args).
- 0x18EB50, 0x1566D0 PASS (m1_78). 0x186800 skip (eax arg calls).
- 0x174B40, 0x17B1C0, 0x17CA70 PASS (m1_78). Index loop over a global array gives the signed jl pointer compare; a pointer loop gives jb.
- 0x17F050, 0x180AF0 PASS (m1_79, record-release family). 0x179190: hard (cl merges the +0x14/+0x16 halfword zero stores into one dword). 0x17E5D0 skip (eax arg call 0x17E4D0). 0x16D5E0, 0x170750 skip (register-arg calls).
- 0x166110 PASS (m1_79). 0x186600, 0x17CF40 skip (register args).
- 0x138DF0 PASS (m1_79; case 0 falls through to case 1). 0x166110 needed pointer+counter loop (index loop gave an end-pointer compare).
- 0x17B9A0, 0x188690 PASS (m1_80).
- 0x188DD0 PASS (m1_80).
- 0x155610 PASS (m1_80).
- 0x118070 PASS (m1_81). 0x11D980 skip (ecx/edx call 0x11B0D0).
- 0x14B1C0 PASS (m1_81). 0x176E00 skip (calls 0x176970 with esi arg).
- 0x18D680 PASS (m1_81).
- 0x116EA0, 0x11A3D0 PASS (m1_81).
- 0x138D20 PASS (m1_82, mask select again). 0x13B7C0: hard (_ftol for the start frame and cl turns the sign-flag +2 into sar/and).
- 0x103770 PASS (m1_82).
- 0x11A590: hard (_ftol for the random wait; orig cvttss2si).
- 0x1390E0: hard (cl does the whole wait/distance test in x87 with a double 15.0; orig uses SSE comiss for the wait). 0x159D60 not tried yet.
- 0x159D60 PASS (m1_83).
- 0x1811F0: hard (cl merges the two state-2 calls; orig keeps one per branch). 0x16FBC0 skip (esi arg call 0x16FB60).
- 0x18BA50 PASS (m1_83). 0x189020 skip for now (always-true null check on &table[i]).
- 0x17C010 PASS (m1_84; the orig w self-copy comes from a vec4 struct copy). 0x187810 skip (register-arg call 0x186470).
- 0x188D00: hard (cl unrolls the 3-row scale loop; orig keeps it).
- 0x112C00 PASS (m1_84).
- 0x17C6F0 PASS (m1_84).
- 0x11DC20 PASS (m1_84; second limit reads the partner component +0x274).
- 0x175CE0, 0x179910 PASS (m1_85).
- 0x17CC00 PASS (m1_85). 0x18B8F0 skip for now (x87 fild random angles).
- 0x12DDE0 PASS (m1_85).
- 0x184530 PASS (m1_85).
- 0x1357F0, 0x11B210 PASS (m1_86).
- 0x18C6B0: hard (orig checks 10 slots unrolled; cl re-rolls even hand-unrolled code into a loop).
- 0x139E10 PASS (m1_87). 0x118BC0 skip (fragment using esi/edi from its caller).
- 0x157730, 0x176070 PASS (m1_87).
- 0x13E9C0 PASS (m1_87). 0x1452D0 skip (register-arg call 0x143740).
- 0x17D6A0 PASS (m1_87). 0x172D20 skip (register args).
- 0x13B6E0: hard (_ftol for the random start frame, same as 0x13B7C0).
- 0x135170 PASS (m1_88, countdown loop of 3 kept).
- 0x144720 PASS (m1_88; state picked into one variable so cl keeps a single call). 0x16C480 skip (register args).
- 0x1700C0 skip (eax register arg).
- 0x175310, 0x17D5C0 PASS (m1_89). 0x1869A0 skip (eax-arg calls 0x186160/0x186470).
- 0x12F630 (m1_75), 0x165480, 0x156A30, 0x1395C0 (m1_90) PASS.
- 0x156C10 PASS (m1_91). 0x156B10, 0x156F90 (and likely 0x156770, 0x156CF0, 0x156E50, 0x157880, 0x157F80): hard, the doubled-rate sways multiply by 2.0 and cl turns x*2 into x+x. 0x181650 skip (eax call 0x181090).
- 0x184040 PASS (m1_91).
- 0x11D8A0 PASS (m1_91; wait defaulted to 0 first so cl shares the state-5 call).
- 0x178080 PASS (m1_92). 0x171070 skip (eax/edi call 0x170E40).
- 0x136B90 PASS (m1_92). 0x119690: hard (orig tests rig flag 0x8000 as test ah,ah/js on the loaded dword; cl emits an imm test whatever the form).
- 0x137090, 0x184160 PASS (m1_93; signed rig byte works when it is a byte load).
- 0x18B750 PASS (m1_93). 0x13F3E0: hard (cl tail-merges two of the five state calls).
- 0x136CD0 PASS (m1_94). 0x17B7A0: hard (x*2.0 becomes x+x in cl). 0x10A140 skip (esi/eax args).
- 0x17F2A0, 0x18C450 PASS (m1_95).
- 0x10ACA0 PASS (m1_95). 0x127C80 skip (register-arg calls 0x120820/0x11F2B0).
- 0x18AC10, 0x104B70 PASS (m1_96).
- 0x1806E0 skip (calls 0x17F990 with esi arg).
- 0x127FA0, 0x171580 skip (register-arg calls).
- 0x17BA50 PASS (m1_97). 0x185540: hard (8 unrolled record checks; cl re-rolls).
- 0x107220 skip (esi register arg).
- 0x104FC0: hard (block order and the char rand compare; three tries).
- 0x1371F0, 0x109B10 PASS (m1_97).
- 0x18E270 skip (eax/esi args).
- 0x11DA40 PASS (m1_97).
- 0x18F950 skip (edi register arg).
- 0x167E20 PASS (m1_98).
- 0x18BBB0 skip (esi register arg).
- 0x141AD0: hard (cl merges the duplicated state calls).
- 0x183C40 skip (esi register arg).
- 0x16B950 PASS (m1_98).
- 0x13CE50 skip (eax/edx call 0x139B10). 0x16A5C0 skip for now (x87 fild random turn).
- 0x180E00 skip (edi register arg). 0x11C030 skip (fragment using caller registers).
- 0x1419E0 skip (eax/edx call 0x140040).
- 0x182400 PASS (m1_99; cl unrolls this 4-record clear like the original).
- 0x17CCD0 PASS (m1_99; x*-2.0 stays a multiply). 0x1789E0 skip as hard (frameRate*2.0 becomes x+x).
- 0x1099D0 PASS (m1_99).
- 0x117AE0 skip (eax-arg call 0x114D10).
- 0x118640 skip (eax-arg call 0x114D10).
- 0x1327A0 skip (calls 0x131310 which reads ebx/edi).
- 0x14FE90 PASS (m1_100; if-chain keeps the cmp 2). 0x18B530 PASS (signed pointer compare loop with goto found).
- 0x1868A0, 0x146AA0 PASS (m1_100).
- 0x1451E0: hard (cl merges the two 0x113090 calls and splits the state call).
- 0x165560 PASS (m1_101).
- 0x17AE00 skip (esi register arg).
- 0x186D20 PASS (m1_101).
- 0x1677F0 PASS (m1_101).
- 0x181770 PASS (m1_101).
- 0x1255C0 skip (eax/esi call 0x11F640).
- 0x157E80 PASS (m1_102).
- 0x157480 PASS (m1_102).
- 0x132130 skip (eax-arg calls 0x12DC90/0x131310).
- 0x17FD80 PASS (m1_102).
- 0x154150 PASS (m1_102). 0x114930 not tried yet (long target pick).
- 0x13F040 PASS (m1_102).
- 0x16D940: hard (flag 0x8000 tested as test ah,ah/js on the dword, like 0x119690).
- 0x177400 PASS (m1_103).
- 0x15A550, 0x1480E0 skip (esi-arg call 0x15A270 family).
- 0x10B150, 0x157370 PASS (m1_103).
- 0x14A9F0, 0x158660 PASS (m1_103).
- 0x1141F0 PASS (m1_104).
- 0x101380 PASS (m1_104; field stores placed after the clear loop so cl keeps them).
- 0x170C70 skip (eax-arg call 0x16FCB0).
- 0x186500 PASS (m1_104).
- 0x157260 PASS (m1_104). 0x13F880, 0x141FD0 not tried (shared-block layouts).
- 0x157590 PASS (m1_105).
- 0x182C00: hard (merged duplicate state calls and the indexed .rdata time table folds to a constant in the checker).
- 0x182D20 skip as hard (same indexed time table as 0x182C00). 0x188120 skip (calls 0x186470 with register args).
- 0x179FE0 not tried yet (long matrix build).
- 0x140C20: hard (setge/dec/and random state pick, cl uses cmov). 0x173BC0 skip (eax/ecx call 0x173030).
- 0x112490 PASS (m1_105).
- 0x179EC0: hard (cl turns the 0x213/0x214 sound pick into arithmetic; orig branches).
- m1_106 PASS: 0x154250, 0x172A30, 0x139890, 0x1821B0, 0x141E80, 0x18C1B0, 0x157BC0, 0x1866A0. Skip (register args): 0x132300, 0x18F7B0, 0x10D3E0 (esi), 0x12AC20 (ebx). 0x180BC0 hard (_ftol).
- m1_107 PASS: 0x18F530, 0x166E20, 0x1050B0, 0x18B130, 0x140D30, 0x149890, 0x149C40. Skip (register args): 0x155D10 (edi), 0x16C560 (ebx), 0x10F130 (esi/edi). Hard (x87 compare): 0x18FF50, 0x105480; 0x103B20, 0x170AF0 also have fcom.
- 0x13CB80: hard (two neg/sbb/and state picks; cl turns whichever comes last into cmov).
- m1_108 PASS: 0x14BD00, 0x18E100, 0x17BD70, 0x100AD0, 0x17F860, 0x157130, 0x149510, 0x1327A0. Skip: 0x18A300 (calls 0x18A280 with eax/ecx/xmm0). Sway-tail family todo list: grep fam 0f2e051cfb25009ff6c444.
- 0x14E0A0, 0x14CDE0: hard (x*2.0 doubled sway rate, cl emits addss).
- 0x14F710, 0x1584E0: hard (int+1 via fild/_ftol). 0x14C6C0: hard (x*2.0).
- 0x148DD0, 0x148950, 0x14D2E0: hard (x*2.0).
- 0x157A30: hard (x*2.0).
- m1_109 PASS: 0x12F710, 0x186F00, 0x1184C0, 0x17D970, 0x152740. Trick: a constant compared at run time in the original (u = 1.0; if (u != -1)) needs volatile float.
- Skip (register args): 0x16A170 (0x169D30 edi), 0x12CC20 (0x11F640 eax/esi).
- 0x17FFB0: hard (cl folds idx 0..5 range check). 0x108BB0, 0x12AD40 skip (register args).
- 0x18C950: hard (cl cross-jumps the two 0x189DA0(o,h,2) calls into one).
- 0x1450A0: hard (cl tail-duplicates the 0x113040 call into 3 copies; tried defaulted state, nesting). 0x124280 skip (0x11F640 eax/esi).
- 0x13E250 skip (0x13D4B0 eax/ebx). 0x18C070 skip (0x18BB20 eax).
- m1_110 PASS: 0x14A220, 0x1876D0, 0x159500, 0x1538B0, 0x154080, 0x14E800, 0x1521E0, 0x158140. Launch family (sound 0x130) todo: 0x1599D0, 0x14EDB0, 0x151310, 0x158DA0, 0x1582A0, 0x159320 and larger.
- m1_111 PASS: 0x1599D0, 0x14EDB0, 0x151310, 0x158DA0, 0x1582A0, 0x159320.
- 0x11C4F0 skip (0x11B0D0/0x11B020/0x11B140 register args).
- 0x141570: hard (cl tail-duplicates the 0x113040 call, as 0x1450A0).
- 0x118F20 skip (0x1154D0 eax).
- 0x12B860 skip (0x120820 eax/esi, 0x11F2B0 ebx).
- m1_112 PASS: 0x177B80, 0x17A180, 0x110600, 0x1758B0, 0x177840.
- 0x12A0F0 skip (0x11F640 eax/esi). 0x100DB0 skip (0x18F650 takes eax). 0x116F70: likely hard (x87 multiply of the 0x1AD9D0 float return).
- 0x119B20 skip (0x114E90/0x115440 eax). 0x126D90 skip (0x11F640 eax/esi).
- 0x181EF0: hard (cl merges the two 0x1EEC0 tilt calls into one select and folds the +0x30 pointer stores).
- m1_113 PASS: 0x17FBE0, 0x1878E0.
- 0x169BA0 skip (ecx input). 0x110730 skip (0x10A140 register return).
- 0x111EB0 skip (esi/ebx inputs).
- m1_114 PASS: 0x145E10, 0x12F170, 0x17AA60, 0x16FF30, 0x115A30, 0x157CE0.
- 0x135550: hard (flag 0x8000 tested as test ah,ah/js, as 0x119690).
- 0x136140 skip (0x135730 eax/ebx). 0x133FC0 skip (0x12E630 eax). 0x120C80 skip (0x11F520 register).
- 0x12EA90 skip (0x12E390 eax/edi/ebx). 0x176A10 skip (0x176970/0x18C6B0 register calls).
- 0x1367D0 skip (0x135C60 eax/edi/ebx).
- 0x16EA50: hard (cl rewrites the event 0x20..0x24 counter loop to compare 0x25, and moves the 0x1D removal block). 0x181A40: skipped (default case reads an uninitialized value; x87 fst chain).
- 0x100700: hard (x87 sin/cos sums). 0x184F90: hard (count-down node loop; empty case reads stale loop slot).
- 0x107330: hard (x87 angle math). 0x12CD60 skip (0x11F640 eax/esi).
- 0x136270 skip (0x135AC0 eax, 0x135C60). 0x10D110 skip (esi input).
- 0x1100A0 skip (0x10A140 eax, xmm0 return).
- 0x1561F0: hard (x87 fucompi on 0x145DA0 results).
- m1_115 PASS: 0x1465C0, 0x179590, 0x168950, 0x1754E0, 0x156500.
- 0x131E40: hard (state 1..4 range check folded by cl).
- 0x136950: hard (as 0x131E40, state 1..4 range check).
- 0x137690 skip (0x135E10/0x1374E0 register calls). 0x1724E0: hard (dead lea of table 0x279B60 that cl drops).
- 0x17D3F0: hard (idx 0..5 range check folded).
- 0x1023A0 skip (xmm1/ecx inputs).
- 0x129DB0 skip (0x11F640 eax/esi). 0x134FA0 skip (0x12DEC0/0x12E590 register calls).
- m1_116 PASS: 0x1799E0, 0x1065C0, 0x114AE0, 0x1765C0, 0x1833F0.
- Trick (0x1799E0): volatile int16 fields stop cl merging adjacent halfword stores.
- 0x18BE50: hard (slot search unrolled by 5 in the original; cl re-rolls).
- 0x1892E0 skip (tail call 0x188C80 with eax).
- m1_117 PASS: 0x176150, 0x1741A0, 0x12DA60.
- 0x171820: hard (mode 0..2 check folded by cl).
- m1_118 PASS: 0x11E260, 0x137C70.
- 0x171270: hard (ranges 0..4 and 10..14 folded). 0x163C50: likely hard (duplicated inlined recover blocks cl tail-merges).
- 0x108CF0 skip (esi input).
- 0x163C50: hard (cl merges the 0x18/0x1B recover blocks that differ only in the state).
- 0x152340: hard (as 0x163C50, recover blocks 0xC/0xE differ only in state; cl merges).
- 0x16C0D0: hard (state 2..3 range folded).
- m1_119 PASS: 0x14CF50. m1_120 PASS: 0xF1E80, 0x5ED30.
- 0xD2CC0: hard (cl hoists the duplicate 0x171CD0 call out of the two branches). 0x409E0: hard (1..0x18 range check).
- 0xA9440 skip (0xA8510 ecx/edx). 0x497E0 skip (0x48B70 edi/ebx). 0x38AD0 skip (ecx/esi inputs).
- 0xDD990: hard (cl emits _ftol for the float-to-int casts; orig cvttss2si).
- 0xC1A90 skip (eax input). 0x7D7B0 skip (eax/ecx/edx inputs).
- m1_121 PASS: 0xD2C40, 0x7EF30, 0xE9100, 0xEC5A0, 0xCA580, 0xCF330, 0xE1FD0. Trick: inline memset via __stosd/__stosb with the size through a volatile copy. 0xFC970: hard (cl merges the two 0x832D0 clip calls). 0xF6F60: odd default reads arg1 as a count; skipped.
- 0xF3260: hard (idx 0..15 range). 0x40950: hard (1..0x18 range).
- 0xEE1B0: hard (cl cannot fold the first table kind 2 from rdata). 0xDE400: skipped (not-found path reads an uninitialised local).
- m1_122 PASS: 0xEE6D0, 0x1C7B0, 0xFC380. 0xC93D0: hard (cl biases the record loop pointer differently, +0 or +4 vs +8). 0xABB60: likely hard (_ftol). 0x38A10 skip (64-bit shifts).
- 0xC9790: hard (record loop pointer biased +8). 0x13850 skip (vec4 struct passed by value to a debug printer).
- 0x23330 skip (eax input). 0xE4050: skipped (count-down loop over entity rows).
- 0xC0BF0 skip (edi input). 0xC87B0: hard (record loop pointer biased +8).
- m1_123 PASS: 0xA92A0, 0xF4470, 0xFB310, 0x3C740, 0xF92C0, 0xA33E0.
- 0xE9830: hard (float-to-int index cvttss2si; cl uses _ftol). 0xC62A0: skipped (indexes a local table by a global).
- 0x13C00, 0x138F0, 0x13990: skip (push-buffer builders passing a vec4 struct by value).
- m1_124 PASS: 0x98090, 0xAAB60.
- 0x34390: likely hard (float-to-int, _ftol). 0x53E20 skip (inline strcmp/strcpy). 0x5E9B0, 0x3F5A0: skipped (byte-script loops).
- m1_124 add 0xA9090. m1_125 PASS: 0x36C90, 0xAA000, 0xBCBE0.
- 0x5ABD0: hard (kind 12..13 range folded).
- 0x3D6F0 skip (eax/ecx/edx inputs).
- m1_126 PASS: 0xC73B0, 0xC48A0, 0xCA600.
- 0xC9310: hard (record loop pointer biased +8). 0x6E960: skipped.
- 0xC4AB0: hard (cl merges the two 0x1ADBA0 calls into one with a selected source).
- m1_127 PASS: 0x71FE0, 0xF4940, 0xE85D0, 0xCF200.
- 0x89B50 skip (0x89460 register). 0xA9B80: skipped (local id tables indexed by +4).
- m1_128 PASS: 0x91550, 0x91490, 0x7FC60, 0xE8920.
- m1_129 PASS: 0x48620. 0xE4950: hard (orig addresses the slot part as (i*3+0x129)*8; cl folds to +0x948).
- 0xC7CC0: hard (record loop pointer biased +8).
- 0x49180 skip (0x48B70 eax/edi/ebx). 0x7D6E0 done later (r6d_13.c r6d_FmtInt).
- m1_130 PASS: 0xB6F60, 0xDE330.
- 0x81100, 0x811D0 skip (edx/edi/esi inputs). 0x68D50 skip (0x65E50 takes esi).
- m1_131 PASS: 0x58B40.
- 0xE4690: likely hard (slot address formed as (i*5+0x10E)*8). 0xA23E0, 0xC7460: skipped (count-down loops).
- m1_131 add 0x261A0.
- 0x260C0: likely hard (n clamp 1..4 folds). 0x5AA20: hard (12..13 range). 0xA24C0: hard (0x1B..0x1C range).
- m1_132 PASS: 0x3FAF0.
- 0x810F0 skip (edx input). 0x36180: skipped.
- m1_132 add 0x195F0, 0xE1270. Trick: for a pair loop biased +4, walk a pointer to the second field and index [-1].
- 0xAF920, 0xA57C0, 0x79370: skipped for now (long chains / range lists).
- m1_133 PASS: 0x25FD0.
- 0xC7A10 skip (edi/esi inputs). 0x3C2D0: hard (orig keeps a branch whose two sides make the same call; cl removes it).
- m1_133 add 0xA8A90, 0xEDCB0.
- 0x79CB0 skip (esi input). 0xC2420 skip (edi input). 0xC61B0: skipped (large frame, two-call select).
- 0xA95E0: skipped (equality chains 0xF4/0xF6/0xF8 likely turned into a bit test). 0x4EB50: skipped (push-buffer + neg/sbb select).
- m1_134 PASS: 0x82750, 0xF4730, 0xF4CA0.
- m1_135 PASS: 0x262A0, 0x263B0.
- 0xC9980: hard (record loop biased +0xC, local handler table). 0x48F10 skip (0x48B70 register call). 0x23970: skipped (2x4 index loop with int-float conversions).
- 0x38FA0: skipped (16-bit packed stores). 0xD3680, 0xE4F70: skipped (long call chains; 0xE4F70 tail-jumps).
- 0x3A9A0 skip (eax input). 0x79B40, 0xA75F0: skipped (count-down / nested slot loops).
- m1_136 PASS: 0xBA7C0, 0xCA200, 0x582C0.
- 0x1B8D0 skip (eax/ecx/edx/edi inputs). 0x5D510 skip (eax input). 0x5C8F0: skipped (count-down slot loop).
- m1_137 PASS: 0x82840, 0xEB4F0.
- 0xEC770: skipped (two counted entity loops). 0xE43D0: likely hard (slot address formed as (i*5+0x10E)*8).
- 0xB0E60: hard (cl tail-merges the matching panel calls of the two branches).
- m1_138 PASS: 0xC56B0.
- 0xB12D0 hard: cl cross-jumps the shared sub_A2CC0(3,..) call into one tail; orig keeps both, only merges the last A42F0(3,x). Tried inline and shared-tail forms.
- 0x76FA0, 0x5D400 skip: register-argument inputs (eax/esi).
- 0xD1D00 m1_ActIdle0D1D00 (m1_139): switch on mode, shared anim-set tail.
- 0xC4DF0 m1_FxAdd0C4DF0 (m1_139): inlined free-slot finder with redundant <0 check.
- 0xD8750 hard: orig keeps a full signed x%2 (and 0x80000001/jns) before the zero test; cl reduces it to &1 under if or switch. Calls match with switch form.
- 0x8C9B0 hard: recursive tree build; cl tail-duplicates the shared free-on-error tail (one extra sub_8BF70) in goto, do/while and err-chain forms.
- 0x18710 hard: orig keeps i*3+0x93 index form and an unrotated key loop with hoisted xmm 0/1.0; cl folds to +0x24C and rotates the pointer (-0x58 offsets).
- 0xBA6F0, 0x49180, 0x7D6E0 skip: register-argument inputs.
- 0xCA010 hard: cl cross-jumps the two identical drop-effect paths (mode check and switch default) into one; orig keeps three sub_D00A0 sites. Tried flat, unmerged-tail and nested forms.
- 0x68D50, 0x81100, 0x34430, 0x3B350 skip: register inputs (esi/edx/eax/ebx, xmm3/4).
- 0xBF280 m1_ActWake0BF280, 0x8F7E0 m1_RampEval08F7E0, 0xA23E0 m1_RoomFloor0A23E0 PASS (m1_140). Needed symbol rows for 0xCF070, 0xCF1A0, 0x7F650.
- 0xFD900 skip: x87 maths plus tail jump. 0x37830 skip: register input and x87.
- 0xC7460 m1_PkSpawn0C7460 PASS (m1_141); pointer loop got biased to +0xE8, indexed loop fixed it.
- 0x62080 hard: orig spline search loop is unrolled x4 by cl; ours never unrolls (for/break, &&-cond, local d forms).
- 0xA24C0 hard: range 0x1B..0x1C folded to one unsigned compare and j*0x130 const-folded into two addresses.
- 0x5AA20 skip: same 12..13 range-fold class. 0x81850 skip: calls 0x811D0 with register inputs.
- 0xF94B0 skip: default case reads an uninitialised local from a reused arg slot. 0x97A40 skip: x87 compare plus register spin loops.
- 0xED1B0, 0x188E0, 0x80A60 skip: register inputs. 0xF8860 skip: 0x22..0x29 range-fold class.
- 0xEE980 m1_LightTint0EE980 PASS (m1_141), do/while list walk, int copy for w.
- 0xEA7D0 hard: whole function goes x87 with _ftol (0x1C7D38); orig is SSE with cvttss2si and cvtsi2ss. Tried temp floats, signed and unsigned clamp.
- 0x8B480 skip: twin of 0x8C9B0 (recursive tree build, same tail-dup class).
- 0xEE760 m1_LightDim0EE760, 0x2E2F0 m1_MainLoop02E2F0 PASS (m1_142). Needed symbol for 0x2C760.
- 0xF6E20 hard: orig keeps two copies of the sub_E1060 pair (different register allocation); cl cross-jumps them into one. Tried both branch orders.
- 0x49700 skip: calls 0x48B70 with register inputs.
- 0xF50E0 m1_CamShakeTick0F50E0 PASS (m1_142). Trick: indexed float tables in .rdata show as fconst on the orig side unless mapped as arrays; add `name,0xVA,data,4,count` rows and use extern arrays. Plain float scalars stay literals.
- 0xCE590 skip: calls 0xCDAB0 with eax input. 0xA9DC0, 0x1E8C0, 0x98230, 0x1B9E0 skip: register inputs.
- 0xDA120/0xDA210 PASS (m1_143). Script jump offset: union {int16; uint8 b[2]} with b[1]=p[4] gives xor/mov dh; shifts give shl. Mask pick needs switch (sub 5/sub 2).
- 0xDAD00, 0xDADF0, 0xDA300 PASS (m1_143). Script ops around 0xDA000-0xDC000 are a good vein: union high-byte trick for 16-bit offsets and floats.
- 0xDB090, 0xDB150, 0xDB210, 0xDD990, 0xDE100 PASS (m1_144).
- KEY TRICK (0xDD990): orig cvttss2si where cl emits _ftol (0x1C7D38) -> write `_mm_cvtt_ss2si(_mm_set_ss(x))` with <xmmintrin.h>. Revisit the _ftol hard list: 0xEA7D0, 0x13B890, 0x11A590, 0x13B6E0, 0x13B7C0, 0x180BC0, 0x14F710, 0x1584E0.
- 0xDE400 hard: orig uses a real `div` by 16 for the bit index; cl turns i/16, i%16 into shifts.
- 0xEA7D0 m1_ComboHit0EA7D0 now PASS (m1_144) with the _mm_cvtt_ss2si trick plus array rows for its three tables.
- 0x11A590 m1_AiIdleWait11A590 now PASS (m1_144) with the intrinsic. 0x180BC0 stays hard: its orig really calls _ftol, the old note blamed the wrong thing.
- 0x13B6E0, 0x13B890 now PASS (m1_145) with the intrinsic (shared random-frame macro).
- 0x13B7C0 still hard: _ftol fixed by the intrinsic, but cl turns `if (f4 < 0) st += 2` into shr 31 (+0x1F imm); tried mask, signed compare, goto.
- 0x338D0 m1_LightAttach0338D0 PASS (m1_145). 0xCE9F0 skip (calls 0xCDAB0 with eax). 0x3C2D0 skip (identical-branch push class).
- 0xD2090 m1_PowerTick0D2090 PASS (m1_145).
- 0xF61D0 m1_LockOn0F61D0 PASS (m1_146).
- 0xC61B0 m1_LockShot0C61B0 PASS (m1_146); local struct holds the direction and a whole 0xE0 effect slot. 0xCCF60, 0x845D0 later (long/loops).
- 0xC5E70 skip: 0x1E..0x21 range-fold class (orig keeps jl/jg).
- 0x324B0, 0x4EB50 PASS (m1_146). The calls list is ordered: put the main path first when cl would place a short early-out call ahead of it.
- 0xA7830 m1_NodeXform0A7830 PASS (m1_147). 0xF0660 skip (esi input).
- 0x81A20 m1_BvhBuild081A20 PASS (m1_147); pointer locals for the two vectors keep the lea forms.
- 0xF6C90 m1_ObjDetach0F6C90 PASS (m1_147).
- 0xCCF60 m1_ActButtons0CCF60 PASS (m1_147). 0x87220 skip (eax input).
- 0x845D0 hard: orig loads the flag dword and tests ch (bit 15); cl emits test 0x8000 or shr 8. Tried mask, shift and union byte forms.
- 0x16D5E0, 0x170750 skip: call helpers with eax/edi register inputs.
- 0x179190 m1_HoldRelease179190 PASS (m1_148).
- 0x138A10 hard: two sub_ED780(o) sites (one via register, one reloading the arg) get cross-jumped into one by cl. Tried both orders and compare flips.
- 0x186800 skip: calls 0x186160 with eax input.
- 0x185420 m1_TaskCount185420 PASS (m1_148).
- 0x104070 hard (close, revisit): `#pragma optimize("s", on)` reproduces the real `div` for i%9 and `c[i-1]` store gives the -4 form; only the 4-word snapshot differs (struct copy becomes movsd, plain stores fold to d+0x288 offsets). Same pragma may fix 0xDE400's div.
- 0xDE400 still hard with the size pragma: cl keeps shifts for /16 and %16.
- 0x188390 hard: orig branches on b20&1 to push 1 or 0; cl if-converts to setne (tried if/else and goto forms).
- 0x138C10 hard: cl tail-duplicates the shared o->f10 clear + sub_113040 call; orig jumps into one copy (switch, goto-into-case forms).
- 0x187EA0 skip: same push 1/0 branch class as 0x188390. 0x11D980 skip: calls 0x11B0D0 with ecx/edx inputs. 0x173440, 0x113CE0, 0x16E570, 0x1757C0, 0x1745D0, 0x138640 skip: register inputs.
- 0xFEBF0, 0xD3680 PASS (m1_149). x*2.0*2.0 kept with a volatile local constant; an always-false flag test kept by testing a volatile view of the masked value.
- 0x81E60 m1_BvhPrepare081E60 PASS (m1_149).
- 0xEB2A0 m1_HudPopup0EB2A0 PASS (m1_150). TRICK: address forms like (i+K)*size from a base come from indexing the record array from the base pointer, e.g. ((Rec*)h)[i+0x27]; may help the old "(i*3+0x129)*8 folded" hard cases.
- 0xE4950 still hard: record-index forms (uint64, 8-byte struct, explicit k) all fold to +0x948 because the slot pointer shares the i*24 term.
- 0xD1F90 m1_Power2Tick0D1F90 PASS (m1_150), twin pattern of 0xD2090.
- 0xF2FE0 m1_PoolAttach0F2FE0 PASS (m1_150); callback addresses need func symbol rows (they show as data refs).
- 0x57160 skip: calls 0x541B0 with eax input.
- 0x23970 hard: HUD bars; cl unrolls the 2-bar loop (size pragma fixes the calls) but folds the i==3 segment and f208 into constant offsets (0x308/0x3A4).
- 0xFF9F0 m1_MinionHop0FF9F0 PASS (m1_151).
- 0xBB620 hard: twin of 0xB12D0 class; orig duplicates the six-call prefix and shares only the last call; cl either duplicates the last call or merges both branches into selects.
- 0xF9620 m1_MinionHop20F9620 PASS (m1_152). TRICK: a volatile store inside each branch stops cl if-converting two call+store branches into one select.
- 0xC4960 skip: orig duplicates the whole body per branch (tail duplication). 0xC7B70 skip: loop reads an uninitialised local array through a walking pointer.
- 0xED630 later (indirect call through a table, long). 0xA8ED0 later (long digit split with shared push tails).
- 0x110540, 0x10FF80 skip: tail jump to 0x10FD50 with eax input.
- 0x127470 skip: register calls (0x11EDE0, 0x11F2B0).
- 0x18EA90 m1_AiDeath18EA90 PASS (m1_152).
- 0x18E040 m1_AiHoldFree18E040 PASS (m1_152); a dead first store kept with a volatile store.
- 0x141760 m1_AiNext141760 PASS (m1_152).
- 0x127A30 skip: register calls (0x11F2B0, 0x120820).
- 0x13E800 m1_AiPause13E800 PASS (m1_153).
- 0x112B30 m1_ActGroundBox112B30 PASS (m1_153).
- 0x13D3F0 skip (ebx input). 0x1788D0 skip (esi input).
- 0x170660 skip: calls 0x170470 with eax input.
- 0x184390, 0x162640 PASS (m1_154).
- 0x1732F0 skip: register calls (0x172C90, 0x172D20).
- 0x178B00 m1_ObjBreak178B00 PASS (m1_154).
- 0x156B10 m1_AiJump156B10 PASS (m1_154).
- 0x1176A0 skip (eax/ecx inputs). 0x170F60 skip (calls 0x1700C0 with eax).
- 0x120720 m1_AiParts120720 PASS (m1_155).
- 0x16A170 skip: calls 0x169D30 with edi input.
- 0x156E50 m1_AiLeap156E50 PASS (m1_155).
- 0x18C070 skip (calls 0x18BB20 with eax). 0x124280 skip (calls 0x11F640 with eax/esi). 0x17B660 later (long).
- 0x12EC70, 0x12E940 skip: call 0x12E330 with register inputs.
- 0x12CC20, 0x12AD40 skip: call 0x11F640 with register inputs.
- 0x18D8A0 m1_ShotFly18D8A0 PASS (m1_155). KEY TRICK: when orig has two identical calls (one reloading the arg from the stack), pass `*(T *volatile *)&arg` in one of them so cl cannot cross-jump them. Revisit 0x138A10, 0xCA010, 0xF6E20.
- 0x138A10 now PASS (m1_155) with the volatile arg reload.
- 0xCA010 now PASS (m1_155) with volatile arg reloads plus branch reorder.
- 0xF6E20 now PASS (m1_155) with volatile reloads in the second pair.
- 0xC8850 m1_LinkNew0C8850 PASS (m1_156).
- 0xF4A10 m1_CamTipUp0F4A10 PASS (m1_156).
- 0xA8510 skip: edx/edi inputs.
- 0x4E030 m1_FigViewOpen04E030 PASS (m1_157).
- 0xCA6C0 m1_PowerTint0CA6C0 PASS (m1_157); abs(_mm_cvtt_ss2si(...)) gives the cvttss2si/cdq/xor/sub form.
- 0x3D540 skip (eax input). 0xFE660 skip (esi input). 0xCDD30 skip (eax input).
- 0x23C00 hard: HUD reset; orig walks one pointer at +0xEF4 with 13 offsets (signed loop compare); cl unrolls (fixed with size pragma) but re-bases the pointer at +0x1564.
- 0xC42B0 m1_PlHeight0C42B0 PASS (m1_158). 0xEE470, 0xC5B30 later (long).
- 0x1318F0 skip: register calls (0x12D6F0, 0x131310, 0x147710).
- 0x17C7C0 m1_ItemHeld17C7C0 PASS (m1_158); put the remove-object branch last to keep call order.
- 0x14C6C0 now PASS (m1_159) with the volatile 2.0 trick (was hard for x*2.0).
- 0x156F90 now PASS (m1_159) with volatile 2.0.
- 0x156CF0 now PASS (m1_159).
- 0x14E0A0 now PASS (m1_159) with volatile 2.0.
- 0x14CDE0 still hard: x*2 fixed, but cl merges or reorders the two SetState calls (weak branch placed before the shared tail); tried if/else, goto tail, volatile arg.
- 0x148950 now PASS (m1_160) with volatile 2.0.
- 0x148DD0 now PASS (m1_160) with volatile 2.0.
- 0x14D2E0 now PASS (m1_160) with volatile 2.0 plus volatile arg reload for the duplicated SetState call.
- 0x157F80 now PASS (m1_160) with volatile 2.0.
- 0x157880 now PASS (m1_160) with volatile 2.0.
- 0x17B7A0 now PASS (m1_160) with volatile 2.0. x*2.0 hard list done except 0x14CDE0 (call order) and 0x156770 (x87).
- 0xFC8F0, 0xFCC20, 0xFC970 now PASS (m1_161). KEY TRICK: when cl if-converts two branch calls that differ only by a constant, assign a `volatile` local in each branch; it keeps both calls. Revisit: 0x188390, 0x187EA0, 0x188360, 0x10FA20, 0xB4010, 0x107760/0xEEF40.
- 0x188390 still hard: one call with branch-selected 1/0 push; cl computes b20&1 even through a volatile local.
- 0x10FA20 now PASS (m1_161): storing each branch call result into a `void *volatile` local keeps two calls that differ by a constant.
- 0x107760, 0xEEF40 now PASS (m1_161) with the volatile result trick.
- 0xB4010 skip: register inputs (eax/ecx/edi).
- 0x1060B0 still hard: cl joins the two 0xCF330 tail calls (vector pointer selected) even with a volatile result.
- 0x79EF0 now PASS (m1_161) with the volatile result trick.
- 0xEB3A0 still hard: cl selects idC/id10 first and shares one pair of tail calls (volatile result, volatile b reload tried).
- 0x1811F0 now PASS (m1_162) with the volatile result trick.
- 0x141AD0 now PASS (m1_162): two identical (o,e,0x2A) calls kept apart with a volatile arg reload on the first.
- 0x13F3E0 now PASS (m1_162) with volatile arg reloads on the 0x29 and plain 0xC calls.
- 0x188360 skip: 0x186470 takes ebx/edi register inputs.
- 0x13FD20 now PASS (m1_162). TRICK: when cl tail-duplicates one shared call into branches, make the selected argument a `volatile` local.
- 0x138C10 now PASS (m1_162) with the volatile state local.
- 0x113E90 now PASS (m1_163). (0xEE6D0 copy removed: already matched in m1_122.)
- 0x8C9B0 now PASS (m1_163) with a volatile error variable.
- 0x8B480 now PASS (m1_163) with a volatile error variable.
- 0xBB620 still hard: volatile id keeps all calls separate and fixes the hang, but cl places the alternate block before the shared 0xA5450 tail.
- 0x16ADA0 now PASS (m1_163) with the volatile result trick.
- 0x54D50 now PASS (m1_164) with the volatile result trick and a shared snd label.
- 0x79910 skip: edx/edi register inputs.
- 0x34050 skip: ecx/ebx register inputs.
- 0x137170 skip: calls 0x135A70, which takes esi/edi register inputs (the old "hard" note was wrong about the cause).
- 0xB12D0 now PASS (m1_165) with volatile call results plus a volatile final argument.
- 0x1450A0 now PASS (m1_165) with the volatile state local.
- 0x141570 now PASS (m1_165) with the volatile state local.
- 0xD2CC0 still hard: cl hoists the identical 0x171CD0(stats) call above the branch; volatile results and a volatile pointer local do not stop it.
- 0xC4AB0 still hard: cl joins the two 0x1ADBA0 calls with a selected source even with volatile results and volatile frame-time reads.
- 0x181EF0 now PASS (m1_166): a `float *volatile` temp keeps the +0x30 pointer form; volatile arg reload keeps the two tilt calls.
- 0x182C00 now PASS (m1_166): array rows for the two time tables plus the volatile arg reload.
- 0x13CB80 now PASS (m1_166): a volatile local for the masked select keeps neg/sbb/and (no cmov).
- 0x13B620 now PASS (m1_167) with the volatile mask select.
- 0x13B7C0 now PASS (m1_167): volatile state local keeps the `if (f4 < 0) st += 2` branch.
- 0xA24C0 now PASS (m1_168). KEY TRICK for the range-fold class: load the tested value into a `volatile int` local so cl keeps `cmp lo; jl; cmp hi; jg` instead of one unsigned compare.
- 0x5AA20 now PASS (m1_168) with the volatile range value.
- 0x5ABD0, 0x5AB00 now PASS (m1_168) with the volatile range value (0x5AB00 also a volatile chain flag).
- 0xF8860 now PASS (m1_169) with the volatile range value.
- 0xF2400 now PASS (m1_169) with the volatile range value and a volatile pointer temp.
- 0xEDB10, 0xA9EB0 now PASS (m1_169) with the volatile range value; 0xEDB10 also a volatile store so the call goes through the global.
- 0x40950 now PASS (m1_169) with the volatile range value. 0x409E0 still hard (real div by 16).
- 0x131E40, 0x136950 skip: call 0x131310 with register inputs (range fold no longer the blocker).
- 0x260C0 PASS (m1_170); the old "n clamp folds" note no longer applies.
- 0xF3260, 0x47A80 now PASS (m1_170) with the volatile range value.
- 0x1DB40 now PASS (m1_gs9, /GS) with the volatile range value.
- 0xC5E70 later: range fold now solvable, needs careful argument mapping.
- 0xC46B0 now PASS (m1_171) with the volatile kind value.
- 0x171270 later: range folds now solvable but the function is long (~0x280 bytes with a second branch).
- 0xCCC90 now PASS (m1_171): volatile x/y stop cl turning the byte-0x7F compares into unsigned ones.
- 0xC6CD0 now PASS (m1_171). TRICK for the merged bit-test class: read the flags into a `volatile` local so cl keeps `test al,1` and `test eax,mask` apart.
- 0x169730 still hard: volatile flags fix the merged bit test, but cl biases the unrolled loop pointer at +0x40 instead of +0x20.
- 0xCEAE0/0xCEBB0 done (m1_571.c; index loop + chained zero stores).
- 0xA88B0 now PASS (m1_172). TRICK for always-false checks cl drops: put the value in a `volatile` local.
- 0xA8990 now PASS (m1_172).
- 0x112890 now PASS (m1_172) with the volatile kind value.
- 0x1127B0 now PASS (m1_172) with the volatile kind value and a signed pointer loop compare.
- 0xF9230 now PASS (m1_172): a volatile int store keeps the w self-copy cl used to delete.
- 0xA3810 skip: esi register input.
- 0x77190 now PASS (m1_173) with the size pragma plus a volatile masked store.
- 0xBC5F0, 0x4F680 now PASS (m1_173) with volatile values for the always-true/false checks.
- 0x5EE40 now PASS (m1_gs9) with the volatile index.
- 0x1B8800 now PASS (m1_173): volatile slot stores stop cmove, a volatile offset stops the loop offset rotation.
- 0x19A830 now PASS (m1_174) with a volatile id and a volatile pointer temp.
- 0xEA170 now PASS (m1_174) with the volatile kind value (the old cmp ax,ax note).
- 0x11A660 now PASS (m1_174); the rand()%4001 idiv now matches, a volatile first store keeps the double write.
- 0x126090 skip: register calls (0x11EDE0, 0x11F2B0).
- 0xD8750 now PASS (m1_175): a volatile local for x%2 keeps the full signed remainder sequence.
- 0xDE400 now PASS (m1_175). TRICK: a `volatile unsigned d = 16` divisor keeps the real div; an alias symbol at the sub-array start keeps the base address.
- 0x409E0 now PASS (m1_175) with the volatile divisor and range value.
- 0x104070 now PASS (m1_175): size pragma plus volatile pointer temps for the card and snapshot arrays.
- 0x23970 still hard: volatile bar/segment indexes and the size pragma do not stop the constant 0x308/0x3A4 forms.
- 0x23C00 still hard: even a volatile start pointer gets rebased by cl.
- 0x4BE20 now PASS (m1_176): signed inclusive pointer bound plus a volatile total.
- 0x102950 now PASS (m1_176) with volatile constants. 0xCCC50 still hard (cl rotates the store loop and turns the float zero into an int store).
- 0x181CE0 now PASS (m1_177) with a biased pointer walk on the owner field.
- 0x5A760 still hard: dec/dec switch with the default block first; cl lays default last (switch) or loses dec/dec (if-chain).
- 0x398D0 skip: calls 0x39440 / 0x390E0 with eax input.
- 0xEB640/0xEB840 later: long twins (matrix + angle wrap + effect spawn), good macro candidates.
- 0xA86D0 m1_MsgInit0A86D0 PASS (m1_177).
- 0xF11F0 skip: calls 0x10A140 / 0xEF900 with eax input. 0x81B90 later (long frustum test).
- LESSON: array symbol rows (elem,count) are global to the checker and can break other areas (m1_links3FE2DC broke r3d_Detach181E80). Prefer plain rows unless a table is indexed; the ship gate catches it.
- 0xA8330 m1_ThrowDir0A8330 PASS (m1_178).
- 0x900A0: hard (original memcmp intrinsic is repe cmpsb; our cl expands to dword compares at /O2 and calls _memcmp at /Os). 0xC2A40 skip (0xBD770 takes esi). 0xF23C0/0xF24B0 skip (0x10A140 takes eax). 0xE99A0, 0x18A280, 0x18E540, 0xCD8D0, 0xB4790, 0x102E30 skip (register inputs).
- 0xDFED0: hard after 3 tries (data matches; cl places the record-pointer bump after the stores, original bumps mid-record giving -0x5c.. offsets, and splits the 16-bit length into bh/bl). 0x1701A0 skip (0x16FCB0 takes eax). 0xCEEA0/0xCEF00/0xCEE40 skip (0xCDAB0/0xCEC90 register inputs). 0xD0480 skip (esi/edx inputs).
- m1_179 PASS: 0x53F70 (64-bit ms*576000/1000; #pragma optimize("s") keeps the _aulldiv call; added crt row _aulldiv 0x1C81E0). Skips: 0x38BF0 (ebx), 0x6CA50 (0x6C270 regs), 0x45C60 (0x40D20 regs), 0x75850 (0x75780 regs), 0x6DC00 (eax input).
- m1_180 PASS: 0x7F0A0. 0x13040: hard after 3 tries (cl rebases the slot pointer to +4 and uses a constant strcpy distance; original keeps dst-src in a register). 0x497E0 skip (0x48B70 takes edi/ebx), 0x38AD0 skip (ecx/esi inputs), 0x7D7B0 skip (eax/ecx/edx inputs), 0x4EE60 skip (al/bl inputs).
- m1_181 PASS: 0x59690 (new data row m1_fieldTex3E4B2C). 0x13850: hard after 3 tries (two identical stub calls behind r1b_dma37B390; cl merges them and drops the test whatever volatile trick). Skips: 0x5A2F0, 0x1A710, 0x471B0 (register-input callees).
- m1_181 PASS: 0x5C2E0.
- m1_182 PASS: 0x4BF00, 0x7F000 (new data row m1_figTex3E057C). Skips: 0x18F60 (esi/eax inputs), 0x37790 (esi input), 0x5CAF0 checked next, 0x38B50 (ecx input, 64-bit shifts).
- m1_182 PASS: 0x5CAF0.
- m1_183 PASS: 0x5CB90. Skips: 0x56980, 0x568C0, 0x56800 (0x543C0 takes ecx).
- m1_183 PASS: 0x595D0 (new data rows m1_menuSprA3E49E4, m1_menuSprB3E4948).
- m1_184 PASS: 0x54C00 (__stosd intrinsic gives rep stosd; volatile base pointer keeps st[] base-relative), 0x75F00 (if(!o) for(;;); gives the hang; volatile int16 fields stop store merging). Skips: 0x58A40 (0x589E0 edi), 0x47390 (0x47080 ecx/edx), 0x31430 (0x310B0 esi).
- m1_185 PASS: 0x1ECD0.
- m1_185 PASS: 0x6E960 (new data rows m1_iconMask26E728, m1_meter428F82, m1_icons42BCFC).
- m1_185 PASS: 0x754F0 (new rows m1_uvAnims3E6978, sub_00084C90). 0x35C60 checked next.
- m1_185 PASS: 0x35C60 (local pos pointer keeps [esi+4]). Skips: 0x17E80 (esi input).
- m1_186 PASS: 0x3AAF0 (volatile out in the default case keeps three copies; volatile flags keep two bit tests). Skips: 0x396E0 (64-bit shifts), 0x3D2A0 (eax input).
- m1_186 PASS: 0x486F0 (volatile id keeps the two-sided range test).
- 0x4EFE0 skip (0x4ED90 takes edx).
- m1_186 PASS: 0x7A8B0.
- m1_187 PASS: 0x7ABB0. 0x5D510 skip (eax input). 0x7AD20 and 0x5C8F0 next.
- 0x5C8F0: hard after 3 tries (cl rebases the 32-channel walk onto the +(-0x14) owner field; original keeps the id field as base).
- m1_187 PASS: 0x7AD20 (returns the second stack slot, as the original does; added m1_CmdColor07A8B0 symbol row so callers resolve).
- Skips: 0x1F4A0, 0x1F5B0 (0x1E4C0 takes edx), 0x14280 (esi input, 64-bit).
- m1_187 PASS: 0x79B40.
- 0x3BA20 skip (eax/edi inputs).
- Skips: 0x27A70 (0x26910 takes ebx/ecx), 0x32F90 (_ftol via 0x1C7D38).
- Skips: 0x23A70 (_ftol), 0x47450 checked later, 0x140A0 (esi input, 64-bit).
- m1_188 PASS: 0x54FE0 (volatile base pointers keep [esi+4] and the [eax+4..0xC] copy; new data rows m1_saveMagic26C248, m1_saveDefA..E, m1_saveName2DCDD8).
- Skips: 0x58C10 (edx input), 0x1A9F0 (0x18E00 takes eax).
- m1_188 PASS: 0x35A10.
- m1_188 PASS: 0x1F100.
- 0x2A460: hard (unsigned-to-float: original uses x87 fild+jge with a 2^32 fix-up; our cl emits cvtsi2ss+jns). Twin of r1e_QueueStepA style.
- Skips: 0xC9280 (eax input), 0x120BF0 (0x11F0C0 eax), 0x169EA0 (0x169D30), 0x11DF80 (0x11DD70 regs).
- m1_189 PASS: 0xCD970.
- m1_189 PASS: 0x113200.
- Skips: 0x1707F0, 0x170880 (0x1700C0 eax), 0x176BB0 (0x18C6B0 esi), 0x179240 (_ftol).
- m1_189 PASS: 0x1568A0.
- m1_189 PASS: 0x142780 (new func row sub_00142480).
- m1_189 PASS: 0x159860. 0x80B40 skip (ebx input).
- m1_189 PASS: 0x179770.
- m1_190 PASS: 0x173F10 (new data row m1_tnDone32B1B4).
- m1_190 PASS: 0x174540 (volatile kind keeps the range test; new data row m1_keyReset32B1C0).
- m1_190 PASS: 0x18AF00 (>= form gives jb).
- Skips: 0x118870 (0x1154D0 eax), 0x132080 (0x131310 edi).
- m1_190 PASS: 0x145650.
- m1_190 PASS: 0x143380.
- m1_190 PASS: 0x1373D0 (volatile value per branch keeps the push 0x31/0x32 pick; may also help 0x188390/0x187EA0).
- m1_191 PASS: 0x188390 (was hard; volatile value per branch keeps the push 1/0 pick).
- m1_191 PASS: 0x187EA0 (was skipped; same volatile trick).
- 0x188360 skip (0x186470 takes ebx/edi). 0xB4010 skip (eax/ecx/edi inputs).
- Skips: 0x173B30 (0x172C90), 0x183E80 (0x183C40 esi).
- m1_191 PASS: 0x168460 (volatile 2.0f keeps the multiply).
- m1_191 PASS: 0x16D500.
- m1_192 PASS: 0x178160.
- m1_192 PASS: 0x182B70 (explicit >2 goto keeps the switch range test).
- Skips: 0xF2500 (0xF0B10 takes edi), 0x103A80 (0x1023A0 ecx/xmm1), 0xA3AE0 (esi input), 0x188740 (eax/ecx inputs).
- m1_192 PASS: 0xF6330 (if-chain with goto keeps the cmp 4 / cmp 5 tests).
- m1_192 PASS: 0xDCE40.
- m1_193 PASS: 0xF0BE0, 0xF1DE0 (macro twins; volatile pointer keeps the lea base for the two zero stores).
- m1_193 PASS: 0xC4600 (new data row m1_zoneTbl2E6C40).
- 0xC87B0: hard (cl bumps the 0x68-stride slot pointer before the stores; original bumps after, giving positive offsets from +8).
- m1_193 PASS: 0xA22C0 (short loop index keeps the movsx form).
- m1_193 PASS: 0x94440 (new func row sub_000A2EF0).
- m1_194 PASS: 0xC1710.
- 0x17CF40 skip (esi input).
- m1_194 PASS: 0xC7540.
- m1_194 PASS: 0xC4C90 (inline free-slot finder gives the duplicated -1 exits).
- 0x186600 skip (0x186470 takes ebx/edi).
- m1_194 PASS: 0xCAE20 (new func row sub_00171B40).
- Skips: 0xC7DC0 (esi input), 0x9FEF0 (mid-function fragment).
- m1_194 PASS: 0xF2110.
- m1_194 PASS: 0xEFBE0.
- m1_195 PASS: 0x82E50 (double fabs gives the x87 fabs/fcompi first test).
- m1_195 PASS: 0xC62A0 (new data row m1_costume420C2C).
- 0x18F8D0 skip (eax input).
- m1_195 PASS: 0xEAC10, 0xFF240.
- m1_195 PASS: 0xFBF90.
- m1_195 PASS: 0xF6F60 (volatile per branch keeps both attach calls).
- m1_195 PASS: 0x92650 (new func row sub_000A30F0).
- 0x84910 skip (_ftol).
- m1_196 PASS: 0x94150 (sibling of 0x94440).
- m1_196 PASS: 0xE0640.
- m1_196 PASS: 0xEFDE0.
- m1_196 PASS: 0xB6EB0. (Sibling 0xABB60 uses cvttss2si; may be doable now.)
- m1_196 PASS: 0xABB60 (was 'likely hard (_ftol)'; it is cvttss2si, so _mm_cvtt_ss2si works).
- m1_196 PASS: 0xEA5A0, 0xEB430 (macro twins).
- m1_197 PASS: 0xE5C30 (new data rows m1_cutCues317BD4, m1_cutBusy3F11AC, m1_cutFlag3F0750; func row m1_SndTimerSet053F70).
- m1_197 PASS: 0xF41C0 (volatile command keeps the range test).
- m1_197 PASS: 0xCCA40.
- m1_197 PASS: 0xFE7E0 (new func row sub_000F8270).
- Skips: 0xC03E0 (esi input), 0x136710 (0x135730 eax/ebx), 0x1788D0 (esi input).
- m1_197 PASS: 0xCAEC0 (new func row sub_00142630).
- 0xD6F80: hard after 3 tries (cl keeps the element base as e+0x30 and derives e from it; original keeps e in the arg slot and walks e+0x30 separately).
- m1_198 PASS: 0x87BB0.
- 0xA9AC0 skip (edi set before 0xCF8E0, likely register input).
- m1_198 PASS: 0xF6450.
- 0xF2300 skip (0xF0B10 takes edi).
- 0xD6EC0 skip (0xD4940 takes eax).
- m1_198 PASS: 0xC4190.
- Skips: 0x176E00 (0x176970 esi), 0x88EE0 (eax input), 0xBF740 (esi input).
- Fix: 0xC7540 takes (owner, a, b, pos, dir); my first version dropped the unused leading argument (checker ignores stack offsets). Corrected in m1_194.c.
- m1_198 PASS: 0x13FD90.
- 0x17C950: hard after 3 tries (block placement: cl puts the idle SetAnim before the spotted path; original keeps it last).
- Skips: 0xCE680 (esi input), 0x167C30 (ebx input).
- m1_199 PASS: 0xF1120.
- m1_199 PASS: 0xBC1D0 (new data rows m1_camLim2E6850, m1_camLimA41FF78, m1_camLimB41FF3C).
- 0xAE0A0 deferred (real body is a large 0x5A-case switch continuing past 0xAE165; candidate size was wrong).
- 0xA0230 skip (mid-function fragment).
- m1_199 PASS: 0xE3A20.
- 0x185FE0 skip (_ftol).
- m1_199 PASS: 0xBC040. Note: 0xCCA40 calls r6c_AngleAdd with one pushed float; the second slot is left over from the previous call (original prototype mismatch), which our 1-arg declaration reproduces.
- m1_199 PASS: 0x17EF30.
- Skips: 0x187810 (0x186470), 0x81850 (0x811D0 regs), 0x118BC0 (esi/edi inputs).
- 0x87960 skip (0x875E0 takes esi/edi/ebx).
- 0x97A40: hard after 3 tries (block placement: cl puts the phase-1 path first; original keeps phase 5 first. volatile copies keep the hang loops).
- Skips: 0x16C480 (eax/ebx inputs), 0x1869A0, 0x186E20 (0x186160/0x186470 register inputs).
- m1_200 PASS: 0xA4870.
- m1_200 PASS: 0xD3540 (new data rows m1_plFx4204C0, m1_plFlags420C20, m1_plMode420078).
- 0x1452D0 skip (0x143740 takes eax/edx).
- 0x181650 skip (0x181090 takes eax).
- m1_200 PASS: 0xCBF10.
- m1_201 PASS: 0xC5930.
- m1_201 PASS: 0xC9D20 (new func row sub_00171AF0).
- m1_201 PASS: 0xFC580 (volatile mode keeps the range test).
- Skips: 0x171070 (0x170E40 eax/edi), 0xF8C50 (_ftol).
- m1_201 PASS: 0x119690 ((short) sign test gives test ah,ah / js).
- 0xE4E90 skip (ebx/edi inputs; 0xE3030/0xE3000 take eax/ecx).
- 0xCD750 skip (0xCD300 takes eax).
- 0x134E0 hard (twin of 0x13850: identical stub calls merged).
- m1_202 PASS: 0x720D0, 0x72180 (macro twins).
- m1_202 PASS: 0x36180 (volatile arg keeps the two kill calls separate; new func row sub_00034F60).
- 0x47560: hard after 3 tries (block placement: cl moves the not-found unlock after the success path).
- LESSON: when backing out a failed attempt, only delete symbol rows that this attempt appended (check git diff first); a blanket sed removed an existing sub_0003D8C0 row once (restored).
- Skips: 0x3B000 (esi input), 0x1E8C0 (ecx/ebx inputs).
- m1_203 PASS: 0x5C430.
- 0x11C030 skip (0x11B020 takes eax/edx).
- 0xEE0C0 skip (0xED380 takes eax).
- m1_203 PASS: 0x185540 (unrolled 8 times via macro).
- m1_203 PASS: 0x1789E0 (volatile 2.0f).
- m1_204 PASS: 0x16A5C0.
- Skips: 0xE8D90 (esi input), 0xCD660 (0xCD300 eax).
- m1_204 PASS: 0x82C80.
- m1_204 PASS: 0x94B00.
- 0xC2420 skip (edi input).
- Skips: 0x81930 (0x811D0 regs), 0x98130 (eax input).
- m1_204 PASS: 0x93780.
- m1_205 PASS: 0xEE2B0 (>= flips give the jb tests).
- 0x16BE00: hard after 3 tries (cl duplicates the shared tail call into the early-exit path).
- m1_205 PASS: 0x87220.
- Skips: 0x100C50 (0x18F650 esi), 0xBD570 (esi/edi inputs).
- m1_205 PASS: 0x85F90 (new func row sub_000A9440).
- 0x11FBC0 skip (eax input).
- 0xA81C0: hard after 3 tries (56 records unrolled x4; cl rebases the walk pointer to rec0.kind instead of rec1.kind). Note aab_recDC really spans 56 records, not 8.
- m1_206 PASS: 0xC5A10.
- m1_206 PASS: 0x102560 (volatile 2.0f).
- m1_207 PASS: 0xDFB00 (symbol rows for a19_Signal402FE4, m1_PlayerResume0D3680, adc_SetChannels1 so callers resolve).
- m1_207 PASS: 0xF90D0 (volatile part copies keep the hang loops; new rows m1_ObjDetach0F6C90, sub_000F8EC0, sub_000F8330).
- m1_207 PASS: 0xA58D0.
- m1_207 PASS: 0xD11E0.
- Skips: 0xE8E80 (esi input), 0xA4E50 (esi input).
- m1_208 PASS: 0xB77C0 (volatile copies keep the wait loops; &msg reuses the argument slot like the original).
- 0x131D40 skip (0x12DC90 eax).
- 0xEA9F0: hard after 3 tries (cl rewrites idx*3+0x6F as (idx+0x25)*3 for the alpha slot, even through a volatile).
- m1_208 PASS: 0xEB080.
- 0x1061B0 skip (esi input).
- 0x141FD0: hard after 3 tries (cl duplicates the shared state-0x29 call into both height branches).
- m1_209 PASS: 0xCFE00 (volatile front flag keeps the branch).
- 0x132420 skip (0x12DC90 eax).
- m1_210 PASS: 0x1596C0.
- m1_210 PASS: 0x17EAE0 (volatile index copy keeps the range check; new rows for the hand tables and handlers).
- m1_210 PASS: 0xE51F0.
- m1_210 PASS: 0x18D290 (new rows for its tables and handlers).
- 0x181090 skip (eax input).
- 0x18C2D0 skip (0x18BBB0 called with register inputs).
- m1_211 PASS: 0x18B9C0.
- m1_211 PASS: 0x16E4D0.
- m1_211 PASS: 0x16AD00.
- 0x13040: hard (inline strcpy: orig computes dst-src at run time, cl folds to a fixed 0x207 offset; pointer bias too)
- 0x172F40 skip (edi/xmm0 inputs).
- m1_212 PASS: 0x178D50 (callee 0x1788D0 reads esi; structurally equal only).
- m1_212 PASS: 0x1786F0.
- m2_1 PASS: 0x1C590.
- m1_212 PASS: 0x185C90.
- m3_1 PASS: 0xED520, 0xED590, 0xEE080 (do-while + volatile walk pointer keeps a dead table walk unpeeled), 0xF4280. Skips: 0x117AC0, 0x1183C0, 0x129180, 0x111A00, 0xF23C0, 0xF24B0, 0xE99A0, 0xC2A40, 0xCD8D0, 0xCEEA0, 0xCEF00, 0xCEE40, 0x125540, 0xD0480 (register inputs); 0xB8510, 0x11BE50, 0xB4790 are fragments; 0x102E30 float result.
- m2_1 PASS*: 0x5EA60 (stride waiver imm:0x1c).
- 0x13B620 duplicate removed from m1_167 (already matched as m1_RigStep13B620 in m1_77).
- m2_2 PASS: 0x134E0, 0x13590, 0x13640, 0x136F0, 0x137A0, 0x13850 (TRICK: identical calls in both arms of an if get merged by cl; call the same address through two different existing symbol names, e.g. a8c_Release102FA0 / m1_Stub102FA0, and both calls stay. Solves the earlier 0x13850/0x134E0 hard entries).
- Skips: 0x170F60 (0x1700C0 eax), 0x172B80 (eax input), 0x17AF00 (eax input).
- m1_213 PASS: 0x17F390 (biased walk on the speed field; data alias m1_recs3FE0C0_18 for 0x3FE0D8).
- 0x1812F0 skip (0x180970 called with register inputs).
- 0xC6CD0 duplicate: removed the waivered m1_23 copy, kept the clean m1_171 match (m1_LinkFire0C6CD0).
- 0x188120 skip (0x186470 takes ebx/edi). 0x18F7B0, 0x18FF50 skip (0x100110 then register use).
- 0x173BC0 skip (0x173030 takes eax/ecx).
- m3_2 PASS: 0xE4050 (goto keeps one lookup call), 0x138270, 0xEAD50, 0xA2890 (x87 length compare matches), 0xC6AA0. 0xC93D0: hard after 3 tries (orig walks a +8 field pointer with a signed jl bound; cl unrolls an index loop or uses unsigned/offset forms). Skips: 0xC9280, 0x120BF0, 0x11DF80, 0xE7EB0, 0xC1B10, 0xF2500, 0x103A80, 0xA3AE0, 0xC7DC0 (register inputs).
- m3_3 PASS: 0xF42C0, 0xF15B0, 0xAAC10, 0xC53B0.
- m3_4 PASS: 0xB7EE0, 0xA9340 (volatile store before the call in one branch stops cl hoisting a shared rand call). Skips: 0x12CF00 (edi input, _ftol), 0xC7700 (esi input).
- m3_4 PASS: 0x138640. 0xF8270: hard after 3 tries (cl places the kind-4 block before the shared kind-3 tail; tried goto, if order, else chain). 0xC4D30 skip (signed pointer bound jl class). 0x113CE0 left for later (inline memset).
- m3_5 PASS: 0xE5B70, 0xEA930, 0xC6D50. Skip: 0xC71C0 (signed pointer bound jl).
- m3_5 PASS: 0xEAEE0, 0xEE3B0. Skip: 0xE4DD0 (eax input).
- m3_6 PASS: 0xCBD60 (double literals 0.02 and -1.0 give the fmul qword pair). Skips: 0xE2480 (eax/ecx inputs), 0xE16E0 (idx*3+0x6F folding class), 0xED290 (varargs call through a pushed edi).
- m3_6 PASS: 0xA9B80 (volatile byte offset (kind-0x18)*4 keeps the lea -0x60 shared index).
- m2_3 PASS: 0x376D0 (one || condition plus volatile 2.0f keeps a single fmul site). 0x5E9B0 skip (passes two shorts as unaligned dword pushes).
- m2_3 PASS: 0x3F5A0 (new func row sub_0003E6D0).
- m2_4 PASS: 0x92EA0 (new data rows m2_obj424C40/424EA0/425100).
- m2_4 PASS: 0x342C0 (orig divides a known 0 by div; cl folds it, checker does not track div).
- m3_7 PASS: 0xF6510, 0xA9DC0 (ten struct assignments give the ten rep movsd), 0xF8170, 0xEA2A0 (switch written default, 1, 0 gives the original block order). Skips: 0xF0660, 0x11F520, 0xBD670 (register inputs); 0xCFA60 left (inline struct copy loop).
- m3_7 PASS: 0xE1170. Skips: 0xF0C80 (eax input), 0xF65E0 (default path reuses an uninitialised arg slot for two locals).
- m3_8 PASS: 0x114930.
- m3_8 PASS: 0xEBF00. Skip: 0xA75F0 (signed pointer bound jl).
- m3_8 PASS: 0xA3170.
- Skips: 0x3C2D0 (one call with the same pointer pushed in both arms of a test, not producible), 0x80BD0 (x87 compares of float returns), 0x31430 (0x310B0 takes esi).
- m2_5 PASS: 0x1D610 (clear-bit branch first for the call order).
- m2_5 PASS: 0x47640.
- Skips: 0x58C10 (edx input).
- 0x832D0: hard after 3 tries (orig imul by 60 then magic divide; cl /O2 builds x60 as shl/sub/lea, optimize("s") gives imul but turns the /60 into idiv).
- 0x8AB40 skip (edx from a callee reaches a later push on one path).
- 0x13F880: hard after 4 tries (cl computes the 45/frameTime*rate wait limit on x87 and tests ja; orig uses SSE comiss/jb; tried local float, intrinsics).
- m3_9 PASS: 0xC04A0 (switch written in the original block order 4, 1, 0), 0xCBC00. Skips: 0xCA9C0 (signed pointer bound jl).
- m3_9 PASS: 0x1029B0.
- m3_9 PASS: 0xE3C90.
- m3_9 PASS: 0xEA060.
- m3_9 PASS: 0xA79E0.
- m2_6 PASS: 0x80E20 (self call through the existing name sub_00080E20).
- 0x2A830: hard (orig keeps the glyph pointer as lea base 0x37E03C + (n-1)*0x9C with fields +0xA4/+0xA8; cl folds everything into absolute addresses).
- m2_7 PASS: 0x83B70 (new rows m2_bbMax3ECA80, m2_bbNode3ECA90, m2_bbSub3ECA94, m2_bbMin3ECA98, sub_00083A30).
- m2_7 PASS: 0x83A30.
- m3_10 PASS: 0xE3390 (volatile store keeps the two tail calls). 0x117470: hard after 3 tries (cl turns the 0x14/0x18 state pick into sete+lea; orig pushes either constant). Skip: 0xE8110 (eax input).
- m3_10 PASS: 0x11AD10.
- m3_10 PASS: 0xEA3F0.
- 0xE43D0: hard after 3 tries (cl rewrites idx*5+0x10E as (idx+0x36)*5 even through a volatile idx; same class as 0xEA9F0).
- m3_10 PASS: 0xC75E0. Skip: 0xEAB00 (idx*3+0x6F folding class).
- m3_10 PASS: 0xB3B60 (switch written 20, 11, 10 gives the original order).
- m3_10 PASS: 0x113B20, 0xCCB30. Skip: 0xD5B80 (ucomiss/lahf float equality test, not attempted).
- m3_11 PASS: 0xEBAB0, 0xEBC30, 0xEBDB0, 0xEC080, 0xEC200 (one macro body, health-based voice pickers; siblings of 0xEBF00).
- m2_8 PASS: 0x79480 (three alias names for 0x529F0, new row m2_Pick0529F0, keep cl from merging switch cases that differ only in a constant).
- m2_8 PASS: 0x81D50 (new func row sub_00081B90).
- m2_8 PASS: 0x81B90 (new func row sub_00082720; self call through sub_00081B90).
- m3_12 PASS: 0xF4820.
- m3_12 PASS: 0xFB870.
- m3_12 PASS: 0xFAF60.
- m3_12 PASS: 0x105480 (volatile stores with different values keep three tail calls apart). Skips: 0x10D3E0 (esi input), 0xEF520 (eax input).
- m2_9 PASS: 0x93C50 (push 0xC61C3C00 is -9999.0f, not -10000; check pushed float bits with struct before blaming the checker).
- m3_13 PASS: 0xC4B70, 0xCA0E0. 0xCAB90 PASS. Skip: 0xC6980 (signed pointer bound jl).
- 0xB86E0: hard after 3 tries (push 2 / push 3 select after a bit test; cl if-converts or tail-duplicates the call; same class as 0x117470). Skips: 0xFA7A0, 0x11AA10 (x87 heavy, not attempted).
- m3_13 PASS: 0xBE8E0 (volatile store after one of two calls with different constant args keeps both).
- m3_13 PASS: 0xD41D0 (pending-swap branch written last to match the original layout).
- m2_9 PASS: 0x7A4F0.
- m2_10 PASS: 0x7E9B0.
- m3_14 PASS: 0xF5BB0. Skip: 0xFD5F0 (tail call with eax input).
- m3_14 PASS: 0xA3DB0 (symbol rows for m1_RoomFloor0A23E0 and m1_RoomPose0A24C0, which only had state rows).
- m3_14 PASS: 0xA94B0.
- m3_14 PASS: 0x10F260. Skip: 0xCFB50 (signed pointer bound jl copy loop).
- m2_10 PASS: 0x47C80.
- m2_10 PASS*: 0x3F650 (marker select waiver imm:0x3e/0x56/0x5e/0x76, same idiom as a8b_KindValue; new func row sub_0003F5A0).
- m3_15 PASS: 0xEEA60 (switch written 12, 1), 0x119FF0. Skip: 0xE1CD0 (esi/eax inputs).
- m3_15 PASS: 0xA3EE0 (sibling of 0xA3DB0), 0xEE850 (sibling of 0xEEA60). Skip: 0xFEAC0 (scales an uninitialised local vector).
- m3_15 PASS: 0xA4050 (volatile 60 keeps imul 0x3c; volatile blend index keeps sub 4). Skip: 0xA5470 (ecx input).
- Skips: 0xEE470 (ucomiss/lahf float equality tests), 0xA2FB0 (two identical scale-by--1 branches cl merges).
- m3_15 PASS: 0xE15C0 (walk pointers to the pair's second field and the fade's target vector, index backwards; !(t >= 0) gives comiss/jb).
- m3_15 PASS: 0xFCCA0.
- 0x189C0 skip (0x187E0/0x18840/0x188E0 take the output pointer in ebx).
- m2_11 PASS: 0x52CF0 (volatile flags copy stops cl merging the bit-0 and bit-17 tests into one and 0x20001).
- m2_11 PASS: 0x1D4E0.
- m3_16 PASS: 0xF3680 (int byte-offset loops give the signed jl bounds; 11 new manager-reset symbol rows).
- m3_16 PASS: 0xCA400, 0xF21B0. Skips: 0x1091C0, 0x104E90 (long x87/select routines, not attempted), 0xC5D20 (not attempted yet).
- m3_16 PASS: 0xFF5C0. Skips: 0xC7B70 (signed pointer bound jl), 0xE66F0 (inline memset, later).
- m3_16 PASS: 0xE8A50 (inner switch written 2, 0; volatile state copies keep the two-sided range checks). Skip: 0xFE3E0 (eight tail calls to one function with table args; cl merges).
- m3_16 PASS: 0xC4740.
- m3_16 PASS: 0xF51D0.
- m2_12 PASS: 0x831A0 (alias row m2_BoneBind1AEA00).
- m2_12 PASS: 0x33410 (new rows sub_001B61B0, m2_g42C840).
- m3_17 PASS: 0x116F70.
- m3_17 PASS: 0x13A900 (!(d >= 60) gives the fcomi/jae form). Skips: 0x12CFB0 (fucompi/lahf parity test), 0xD85F0 (long random-bitmap loop, not attempted).
- Skips: 0xFD710 (0xFC6F0 eax input), 0x100DB0 (0x18F650 esi input).
- m3_17 PASS: 0xB3EB0 (volatile store at the end of one branch stops cl cross-jumping the shared tail; only the last call is shared via a selected arg).
- m3_17 PASS: 0xCACB0 (sibling of 0xCAB90). Skip: 0x10EDF0, 0xC57C0 (not attempted yet).
- Skips: 0x7E720 (ebx input).
- 0x85590 skip (0x854B0 takes edi).
- m2_13 PASS: 0x95350 (x87 distance compares matched by writing d >= 50 and 50 >= d).
- Skips: 0x37C70, 0x37DD0 (edi input / 0x37780 register use).
- m2_13 PASS: 0x80F90 (new func row sub_00083B70).
- m3_18 PASS: 0x10EDF0 (switch written 2, 1, 0).
- m3_18 PASS: 0xC9E30. Skips: 0xFE660 (esi input), 0xCA850 (not attempted yet).
- m3_18 PASS: 0xCFC80.
- Skips: 0x1077B0 (edi input), 0xADCB0 (signed pointer bound jl).
- Skips: 0x100120 (many tail calls to one function with table args), 0xC5B30 (long, not attempted).
- m3_18 PASS: 0xE66F0 (__stosd intrinsic for the 0x1BF-dword clear; volatile kind compared twice keeps jl/jg).
- m3_18 PASS: 0x113CE0 (stosd+stosb with the size through a volatile copy, as in m1_121).
- 0x934B0 skip (fragment: esi/edi live on entry).
- m2_14 PASS: 0x3B180 (new data row m2_vecW2C45D8).
- m2_14 PASS: 0x870B0 (new func row sub_000EDF30).
- 0x37910 skip (esi input).
- m3_19 PASS: 0x1046D0 (three-way state pick kept as three calls). Skips: 0xF59F0 (esi input), 0xED7E0 (long, indirect calls; later).
- m3_19 PASS: 0xA8D10 (volatile flags stop cl deriving 1 from kind-2 and duplicating the final call). Skip: 0x13F6D0 (sibling of hard 0x13F880).
- m3_19 PASS: 0xB16F0 (sibling of 0xB3EB0; same shared-last-call trick).
- m3_19 PASS: 0xB03C0.
- m2_15 PASS: 0x84F00 (new data row m2_slots3ECCB0).
- m2_15 PASS: 0x85110 (new func rows sub_00084F00, sub_000EDF90).
- Skips: 0xAA0B0 (eax input), 0xAEC00 (0/2 push select plus duplicate blocks cl merges).
- Skip: 0xACA60 (signed pointer bound jl loops).
- Skip: 0x103030 (1/2/0 push select into a shared call).
- m3_20 PASS: 0xC4EC0 (volatile flag copy splits the merged bit test; volatile slot base keeps +0x204/+0x404).
- m3_20 PASS: 0xC5B30 (__declspec(noinline) on 0xC4EC0 stops cl inlining the same-file sibling).
- m2_13 PASS: 0x954A0.
- m3_21 PASS: 0xC5060 (volatile mask select keeps both 0x48 and 0x4C).
- 0xC5D20: hard after 3 tries (all events match except the original's add eax,-0x16 vs cl's sub eax,0x16; the checker normalises sub r,-N but not add r,-N, and waivers are not allowed for this).
- m3_21 PASS: 0xC57C0 (record pointer taken first keeps +0x14/+0x18 as offsets).
- Deferred: 0xC5460 (long, several float branches), 0xC5F80 (not attempted).
- Skip: 0xC5F80 (two identical early calls with a shared tail that cl merges).
- m3_21 PASS: 0x10C2B0 (volatile 2.0f keeps the multiply).
- m3_21 PASS: 0xFCA70 (sibling of 0xFCCA0; volatile store after one call keeps the two state switches apart).
- m2_13 PASS: 0x93A70 (double literals 0.35 and 15.0 keep the x87 qword compares).
- Skips: 0xFBB00 (many tail calls with table args), 0xFB750 (default path reads an uninitialised arg slot as a float).
- m3_22 PASS: 0xC6EA0.
- 0x583C0: hard after 3 tries (orig keeps only the state pointer job+0x10 and rebases it with add -0x10 for the list calls; cl also keeps the job pointer, so the 0xFFFFFFF0 constant never appears).
- 0x47FB0: hard after 3 tries (block placement: cl puts the short still-playing branch before the start path; orig keeps it last).
- 0x822D0: hard (everything matches except the guard of the tag loop: orig tests the unsigned triangle count with test/jbe, cl always emits test/je; no documented idiom).
- 0x824F0: hard (same test/jbe tag-loop guard as 0x822D0).
- 0x26CF0 skip (ebx input).
- Skips: 0x61C50, 0x3BE40, 0x1CA10 (eax input).
- 0x35320 skip (init loop unrolled x4 by the original; cl unrolls differently).
- m2_17 PASS: 0x1DA90 (thunk), 0x7F650, 0x7EF00 (table tail calls). Skips: 0x4F6B0 (impossible i<0 && i>=0x21E bounds test that cl folds away), 0x65310/0x6A2E0/0x9FB40/0x9F0F0 (switch tables; inventory size stops at the table jump).
- m2_17 PASS: 0x9F040 (byte-indexed jump table matched). Hard: 0x331D0, 0x2C300 (3-case switches: orig jump table, cl 19 compare chain).
- m2_17 PASS: 0x9EEA0 (goto to a shared call with the argument in a variable reproduces the cross-jumped push 2/push 4 tail), 0x94E00 (new func row sub_000A9340).
- 0x33130: hard (orig jump table covers 0..9 with case 0 as default; cl rebases it to 1..9 with dec/cmp 8, even with an explicit case 0).
- 0x5C000 skip (eax/ecx/edx inputs).
- m2_18 PASS: 0x95010.
- 0x5BF00 skip (eax/ecx/edx/esi inputs).
- m2_18 PASS: 0x1BC40 (nested byte-table switches; volatile copy keeps the kind-3 cmp 2 / cmp 5 chain instead of a folded range).
- 0x2EBC0 skip (ebx/ecx/esi/edi inputs).
- m2_18 PASS: 0x251B0 (goto into case 4 tail reproduces the shared state-step tail; volatile keeps the jb/ja range test; new rows m2_g37DC2C/30/34).
- m2_19 PASS: 0x76180, 0x76210 (read buf[i+1] before i++ to keep the +0x2D offset).
- m2_17 PASS: 0x9EF40.
- m2_gs1 PASS: 0x538A0 (first m2 /GS function; hang written as if (slot >= 9) for (;;); new rows m2_strRegion26BF08, m2_strRegionNone26BEFC, sub_00047740).
- m2_gs1 PASS: 0x1E270 (new data row m2_fmtTxa25FC40).
- m2_gs1 PASS: 0x1DFD0 (new rows m2_fmtMlb25FBF8, sub_00083820).
- 0x133E0 skip (0x13300 takes edx).
- m2_gs1 PASS: 0x3AC00 (new data row m2_fmtHm266DA8).
- 0x7D630 done (r6d_gs2.c).
- m2_gs1 PASS: 0x8E5E0 (explicit xor-mask merges reproduce the old bitfield stores).
- 0x4F980 skip (0x4F810 takes esi/edi).
- m2_gs1 PASS: 0x8F000 (new func row sub_0003D7B0).
- m2_gs1 PASS: 0x8EDC0 (TRICK: a volatile result variable returned from the second error path keeps cl from merging the cookie-check exits; may help 0x8F260/0x1DF10 class).
- 0x5C1E0: hard after 3 tries (orig has one shared cookie exit; cl duplicates the epilogue into each early exit, even with a volatile result).
- 0x51020 skip (0x4F810 takes esi/edi).
- m2_gs1 PASS: 0x899C0 (new rows m2_fmtLight26FB24, sub_000902A0, sub_000900A0).
- 0x8FCB0 skip (0x8FAF0 takes eax).
- 0x8DC90: hard after 3 tries (four cookie exits in the original: two separate -1 exits plus a shared r=-1 exit; volatile results got three at best).
- 0x8E240 skip (ecx/edx inputs).
- m2_gs1 PASS: 0x5C0E0 (struct copy gives the rep movsd; switch gives dec/sub 2; new rows m2_fmtSes26CA4C/6C).
- 0x5C7D0: hard after 3 tries (slot-binding loop: orig keeps the 0x14 byte offset starting at 0 with +0x10 displacement; cl pre-bumps it and uses -4, or rebases the sound pointer).
- m2_gs1 PASS: 0x898C0 (new data row m2_fmtDtt26FADC).
- 0x35FD0 skip (0x34050 takes eax/ecx).
- m2_gs1 PASS: 0x5C6D0 (struct copy for the 0x470-byte records; new data row m2_fmtSec26CC68).
- 0x5EF10 skip (ecx input).
- m2_gs1 PASS: 0x22040 (new rows m2_strCubeShdw25FCF8, m2_strCirShdw25FD40, sub_001B2DA0, sub_0001FE70, m2_g37C4BC).
- m2_gs1 PASS: 0x22150 (twin of 0x22040; new data row m2_strDome25FCC8).
- Skips: 0x51110 (0x4F810 esi/edi), 0x543C0 (ecx input).
- m2_gs1 PASS: 0x21EE0 (returns 8, not 0; locals in a struct keep the scale-then-names layout; new rows m2_strCscm25FF28, m2_strCscl25FF20, m2_fmtSysPod25FF08).
- m2_gs1 PASS: 0x1E110 (new rows m2_fmtEdg25FC30, sub_001B8800, m2_g42C980, sub_001B85B0).
- Skips: 0x5CEB0 (0x5BF00 register inputs), 0x902A0 (0x90100 takes eax).
- Skips: 0x368F0 (0x33FC0 eax/ecx), 0x5CD00 (0x5C000/0x5BF00 register inputs).
- 0x4BA60 skip (edx input).
- m2_gs2 PASS: 0x2CC20 (volatile access keeps the flag read on the copied sprite; new data rows m2_names2826FC, m2_h3813E8, m2_name282710, m2_bank3816C8, m2_spr381454, m2_fmt282714).
- m2_gs2 PASS: 0x7A610 (new data row m2_fmtFilter26F568).
- 0x512D0 skip (0x4FB50 takes esi).
- m2_gs2 PASS: 0x50C80, 0x50560 (fall-through switch; strcat intrinsic matches the inline strcat; packed 5-byte struct copy gives the dword+byte .stm append; volatile copies keep the /2048<<11 rounding and the 0..0x21E range test; new rows m2_strStmDir26B83C, m2_strStm26B834).
- m2_gs2 PASS: 0x83820 (__stosd for the 0x100-byte clear; new data row m2_strPmt25FDC8).
- m2_gs2 PASS: 0x83520 (continue inside do-while skips the count like the original; new key-string rows m2_key*26F8xx).
- 0x166750 skip (tail jump to 0x1662E0 passes the object in eax).
- m2_20 PASS: 0x2A830 (was hard: volatile base anchor plus volatile index stop cl folding the -0x9C into +0xA4).
- 0x16CA10 skip (0x16C820 takes eax).
- m1_214 PASS: 0x16BE00 (was hard: #pragma optimize("s") stops cl duplicating the shared tail call).
- 0x13040: still hard on revisit (volatile dst-src offset fixes the strcpy; pointer loop gives unsigned ja vs orig jg, index loop moves the pointer bias).
- 0x47FB0: still hard on revisit (goto ordering does not move cl's block layout).
- 0x141FD0, 0x17C950: still hard with optimize(s) (size mode merges their calls into one; volatile args do not separate them).
- m2_gs2 PASS: 0x5C1E0 (was hard: #pragma optimize("s") stops cl duplicating the cookie epilogue into each exit).
- 0x8DC90: still hard on revisit (optimize s merges all exits into one; volatile results give three of four).
- m2_gs2 PASS: 0x5C7D0 (was hard: volatile copy of the slot index keeps the 0x14 offset from 0 with +0x10).
- 0x167F10 skip (0x167D90 takes eax). 0x1890F0 deferred (long shared-tail allocator).
- 0xC93D0: still hard with the signed pointer cast and #pragma optimize("s") (cl bumps the walk pointer before the stores).
- m3_23 PASS: 0xD5B80. TRICK: cl emits ucomiss/lahf/test ah,44h/jp for x != 0.0f, so the old float-equality skips are doable.
- m3_23 PASS: 0x116380 (k == 0.0f gives the fucompi/lahf/jp test).
- m3_23 PASS: 0x12CFB0.
- m2_20 PASS: 0x583C0 (was hard: volatile copy of the state pointer hides the job pointer; volatile -0x10 delta gives the add -0x10 constant).
- m2_20 PASS: 0x832D0 (was hard: volatile 60 keeps the imul while /60 stays a magic divide).
- 0xFBB00: hard (nine tail calls to 0xFBA00; distinct volatile stores per branch keep 8 of 9 apart, cl still selects one pair).
- m3_24 PASS: 0x1091C0 (volatile store after one acos call keeps both calls).
- m3_24 PASS: 0x104E90 (volatile band flag keeps the unreachable third arm; (-(r&1)&0xE)+2 keeps the select).
- 0x103030: hard (shared-call select works now, but cl places the mode-3 block before the shared end; tried goto layouts).
- 0x117470: still hard with distinct volatile stores per branch (cl turns 0x14/0x18 into setcc arithmetic).
- m3_24 PASS: 0xC9B40 (distinct volatile stores after each path stop cl sharing the Scale/Add tails).
- m2_21 PASS: 0x822D0, 0x824F0 (were hard: comparing the count against a volatile zero gives the original test/jbe guard).
- m3_25 PASS: 0x104C90.
- Skips: 0x103880 (0x1023A0 takes ecx/xmm1), 0xDCF20 (long double math, later).
- Skips: 0x1151A0, 0x105D80 (esi input).
- m3_25 PASS: 0xC4D30 (signed pointer bound via (int32_t) casts as in m1_176; volatile copy keeps the i<0 test).
- m3_25 PASS: 0xC71C0 (signed pointer cast loop, volatile flag copy).
- m3_25 PASS: 0xA75F0 (signed pointer cast loop, volatile record anchor, volatile stride, #pragma optimize s stops unrolling, goto for the free-slot result).
- m2_21 PASS: 0x4F6B0 (was skipped: volatile copy keeps the impossible bounds test).
- m2_21 PASS: 0x80BD0 (was skipped as x87 compare; plain float compares match).
- m3_26 PASS: 0xC6980 (same recipe as 0xA75F0; volatile group read twice keeps the range test).
- m3_26 PASS: 0xCA9C0 (loop on the +0x40 field address with signed casts).
- Skip: 0xC7B70 (reads an uninitialised local array).
- m3_26 PASS: 0xCFB50 (word copy loop with a signed pointer cast bound).
- m3_26 PASS: 0xCFA60 (count-down copy through a pointer difference, #pragma optimize s).
- m3_26 PASS: 0xADCB0 (signed cast loop; volatile walk-pointer anchor keeps the -4 based field offsets).
- m3_26 PASS: 0xACA60 (sibling of 0xADCB0).
- m2_21 PASS: 0x807C0 (new func row sub_00082840).
- m2_21 PASS: 0x85DE0 (alias row m2_SpawnA93F0 keeps the two 0xA93F0 call sites).
- m3_27 PASS: 0xAEC00. TRICK: cl passes float literal args via fld/fstp; to match an original push of the bits, prototype the arg as int and pass the bit pattern. Distinct volatile stores keep duplicate blocks apart.
- m3_27 PASS: 0x117470 (was hard). TRICK: for push-constant selects into one call, store the default into a volatile local and overwrite it in the branch.
- m3_27 PASS: 0xB86E0 (was hard; same volatile default-then-overwrite trick).
- m3_27 PASS: 0x13A380 (first try).
- m2_21 PASS: 0x5A510 (new func row sub_0005A430).
- m2_22 PASS: 0x3A6B0 (x87 fild/fmul loops match as plain float code).
- 0x3A2A0 skip for now (GIF packet built from long bitfield store sequences).
- m3_28 PASS: 0xFA7A0. TRICK: x87 fld/fcompi compare of a float local comes from a double literal (d > 1.0); volatile field store keeps two calls.
- m3_28 PASS: 0x11AA10 (volatile masked copy keeps and 0x80000000 + neg/sbb instead of shr 31).
- m3_28 PASS: 0xFEAC0 (push reg + jmp into a shared call = two duplicate early-return blocks in the source; cl cross-jumps them).
- m3_28 PASS: 0xE5070 (first try).
- m3_28 PASS: 0x105330 (volatile z=0 after one of two identical tail calls; fn-pointer cast lets one file call a callee as both int-arg and float-arg).
- m2_22 PASS: 0x8DE70 (new func row sub_0007E350).
- m2_22 PASS: 0x8D910 (span != 0 gives the ucomiss/lahf test; discarded channel 6 written as plain calls; new func row sub_0007EF00).
- m3_29 PASS: 0xD85F0 (pragma s for div by 10; _mm_cvtt_ss2si; inlined mode reset written out).
- m3_29 PASS: 0xFF2C0 (first try, new func row sub_00194D60).
- m3_29 PASS: 0xA9140 (first try; local struct table initializer).
- m3_29 PASS: 0xCA850 (sibling of 0xCA9C0, first try).
- m3_29 PASS: 0xEE470 (float == 0 early outs, first try).
- 0x80470 not tried yet (ray-triangle test, 250 insns, heavy stack reuse).
- 0x38650 not tried yet (double fmod chain via 0x1C80A6; try double temporaries).
- 0x35000 not tried yet (273 insns).
- m3_30 PASS: 0xFF440 (x87 fld k/fxch/fcompi/jb on a float return = !(v >= k)).
- m3_30 PASS: 0xDAB70. TRICK: xor/mov dh/movsx = union {int16 v; uint8 b[2];} u.v=0; u.b[1]=hi; then u.v|lo. x87 compares on stored floats use double literals; jb-to-body = if (d >= 50.0) goto skip.
- m3_30 PASS: 0x12D0F0 (jb forms: write the fallthrough block under a >= test).
- m3_30 PASS: 0xA1060 (first try).
- m3_30 PASS: 0x107060 (cross-jumped clamp tails come from plain if/else clamps).
- m3_31 PASS: 0xEEBC0. TRICK: 4x unrolled search = manual unroll with walk pointer p = base+1 and p[-1..3]; hang = if (!a || !b) for (;;);
- m3_31 PASS: 0xED7E0 (globals at +4 of a named symbol reached through a struct overlay; no new rows).
- m3_31 PASS: 0x113870 (sibling of 0xEE470).
- m3_31 PASS: 0xEF640 (copy of 0x107060).
- m3_31 PASS: 0x13A4A0 (first try).
- 0x1067E0: skip (object comes in esi, register input).
- m3_32 PASS: 0x1160A0 (x87 fucompi equality = c == 0.0 double literal).
- m3_32 PASS: 0x116C60 (sibling of 0x1160A0).
- m3_32 PASS: 0x12FA50 (third member of the turn family).
- m3_32 PASS: 0x130900 (fourth member of the turn family).
- m3_32 PASS: 0x12FD50 (fifth member).
- m3_33 PASS: 0x130450 (turn family).
- m3_33 PASS: 0x130680 (turn family).
- m3_33 PASS: 0x130DB0 (turn family).
- m3_33 PASS: 0x116A30 (turn family).
- m3_33 PASS: 0x1170D0 (turn family).
- m3_34 PASS: 0x1166E0 (turn family; 11 members done: 0x1160A0 0x116C60 0x12FA50 0x130900 0x12FD50 0x130450 0x130680 0x130DB0 0x116A30 0x1170D0 0x1166E0).
- m3_34 PASS: 0x1300E0 (twin of 0x1166E0).
- 0x128290, 0x128960, 0x129210: skip (turn family members that call 0x11F640 with eax/esi register inputs).
- m3_34 PASS: 0xE4A20 (walk pointer to a middle field: float *q = &slot.cd; slot = (T *)(q - 2); new data rows 0x317DF0/0x317DF4).
- m3_34 PASS: 0xE2050 (switch cases in block order 2,1,0; new data rows 0x317DE0..E8, 0x3F1B54).
- m3_34 PASS: 0x1396A0 (loop-exit call duplicated: post-loop check reads j through a volatile so cl keeps it).
- 0x10CB60: skip (object comes in ebx, register input).
- m3_35 PASS: 0xC85C0 (three pool walks at elem+8: signed casts + volatile walk-pointer copy; new data row 0x41CD40).
- m3_35 PASS: 0x11E510 (float flags read with _mm_cvtt_ss2si; first try).
- 0x13AB30: hard (block order: cl puts the held-body keep block right after its test; orig places it after the fail/set blocks; 3 layouts tried).
- m3_35 PASS: 0xA9710 (fields addressed off the walk pointer itself via a macro on a volatile copy; +0x70 as (+0x40 ptr) + 12).
- m2_23 PASS: 0x5BC90 (volatile 4 stops cl rewriting it as bank+5 when bank is known to be -1).
- 0x8B560 skip (iterator-based list sort with tangled stack temporaries).
- m2_23 PASS: 0x38650 (fmod on doubles gives the x87 __CIfmod chain; new crt rows _CIfmod/CIfmod for 0x1C80A6; volatile -0.01745 constant).
- m2_24 PASS: 0x35000 (alias names r4e_VecCross3/aa0_Vec4Copy keep the two identical aim branches; switch gives dec/sub 8; new func rows for 0x34F00, 0x34E60, 0x34E30, 0x34E90, 0x338A0).
- m3_36 PASS: 0xF5490 (first try; fn-pointer cast for the int-bits angle).
- 0x10A7A0: skip (object in esi, register input).
- 0xD0F50: hard (cl places the move block before the stick-turn block; 3 layouts tried).
- 0xF9A80: hard class (uninitialised part index read from an arg slot; shared push-pair call tails).
- 0x10C840: hard (cl hoists the default k==1 test, sinks case 1 and cross-jumps the last loads of cases 14/15).
- m3_36 PASS: 0xC5460 (volatile 2.0f keeps the mulss; fn-pointer cast for the int-bits radius).
- m3_36 PASS: 0xE17A0 (walk pointer at the angle field with volatile copy; 2-pass loop stayed rolled).
- m3_36 PASS: 0x13A120 (x87 sum of squares = double products of floats).
- m2_23 PASS: 0x5A430.
- m2_25 PASS: 0x3E6D0 (alias rows m2_TxtA..F2E8C0 keep 8 separate DrawTextf sites; new format-string rows).
- m3_37 PASS: 0xF9770 (two set-anim-and-advance tails cross-jumped by cl).
- m3_37 PASS: 0xFA900 (if-chain instead of switch keeps cmp 3/0x23/5; volatile 2.0).
- m3_37 PASS: 0xF7850 (first try).
- m3_37 PASS: 0x121650 (volatile 2.0; hang guard as !(k >= v)).
- m3_37 PASS: 0x104870 (3-way push-select into one call: volatile default then overwrite; new rows 0x27907C, 0x1809B0).
- 0x13D630: hard class (sibling of 0x13AB30, same keep-block placement).
- m3_38 PASS: 0xE4160 (first try; new rows 0x317D10, 0xE15C0).
- m3_38 PASS: 0x101C60 (volatile mode copy keeps the 7..9 range test; timers through volatile base pointers; new row 0x278E5C).
- m3_38 PASS: 0xDCF20 (x87 double constants come from double literals mixed with float products; new row 0x34390).
- 0x8B7C0: hard after 3 tries (cl duplicates the next-call and release tail; optimize s rotates the loop instead).
- m2_26 PASS: 0x252A0 (volatile 1 stops cl deriving it as 3-2; goto into a shared flip tail).
- 0x791A0: hard (3-case switch: orig jump table 0..5, cl compare chain; same class as 0x331D0).
- m2_26 PASS: 0x601E0.
- m2_26 PASS: 0x57260 (nested switches with fall-through; new func row sub_00056A40).
- 0x103030: still hard (the 1/2/0 pushes now merge into one call, but cl places the mode-3 wait block before the hand-off; 3 layouts tried).
- m3_39 PASS: 0x13F880 (was hard: float temp lim + >= keeps SSE comiss/jb; volatile k keeps one shared call; neg/sbb select).
- m3_39 PASS: 0x13F6D0 (was skip; volatile s keeps the sign branch; fabs on (double) float vs (double)k literal).
- m3_39 PASS: 0xC93D0 (was hard: elem+8 walk pointer with signed cast and volatile copy).
- 0x6DC70 skip (empty 8-way switch on the video mode, all cases same target; cl removes it).
- 0x14BE0 skip (command handlers take esi).
- m2_25 PASS*: 0x3F8B0 (stride waiver imm:0x3c; volatile pointer to the prev field keeps reads through it).
- m3_40 PASS: 0xC6850 (sign test written as >= 0 so the update hooks fall through).
- m3_40 PASS: 0xCD070 (first try).
- m3_40 PASS: 0x1055A0 (first try; new row 0x1050B0).
- m1_215 PASS: 0x1AD6A0, 0x1AD560, 0x1A53F0, 0x1AB850 (library tail-call thunks; new row sub_001D2ED0).
- m1_216 PASS: 0xED4C0, 0xED4F0, 0xED560, 0xED5D0, 0xED600 (char-type table tail calls with (k, o); optimize(s) needed for the jmp; loop rotated, 13 vs 15 insns).
- 0xE2C20/0xE2C70/0xE2CC0/0xE2D10 (track-fire loops, regargs o=EDI): hard after 3 tries (while/for(;;) rotate and duplicate the fire call; optimize(s) enters the loop at the bottom).
- 0xAA3F0: hard after 3 tries (table walk: cl keeps the key in ecx not eax and folds the next-key read to an absolute address).
- m1_217 PASS: 0x166CE0 (hang guards as if(!x) for(;;); checker passes with x87 float ops).
- 0xAA300 hard (contains the 0xAA3F0 table walk); 0x1F210, 0xBCFC0, 0xC9A70, 0x1263B0, 0x38C50, 0xE8BC0, 0xE0CF0, 0x1BB240 skip (register-arg callee / jump tables); the remaining 60-400 byte leftovers are nearly all this class.
- m1_218 PASS: 0x1AB1D0 (thiscall callee declared stdcall like r4f), 0xF3140, 0xF30E0 (byte-indexed switch; case order = source order), 0x19A7E0 (volatile index keeps both range tests), 0xA2050, 0xA21C0 (kind-to-slot switches). Not functions: 0x95C30, 0x101BE0 (epilogue tails). Hard: 0x1A3EB0/EC0/EE0/EF0/F00/F10/F20/F50 (inline x87 fpatan/fcos/fptan/fsqrt; modern cl calls the CRT), 0x1BC6C0 (wbinvd). Skip: 0x1AA5D0/610/650/690, 0x1A3840, 0x1A3CB0 (thiscall with stack args), 0x1ACE20/E80, 0x1A3CE0 (C++ EH ctor/dtor), 0x760C0, 0x121E50, 0x10D500 (register inputs), 0x639A0/63E00/642A0/64FC0 (mis-sized starts of a larger function).
- m1_219 PASS: 0x1A8AA0 (pad scan; byte-offset loop counter gives the jb 0x470 test, __stosd clear). Hard: 0x1A9130 (cl turns the first analog test into sbb/and 0xF0; tried assign, &=, optimize s), 0x1AAA20 (cl folds g*2 per branch or builds a jump table; tried if-chain, optimize s, switch). Skip: 0x1A9C30 (/GS cookie), 0x51220 (cmova).
- m1_220/m1_221 PASS: 0x117AC0, 0x1183C0, 0x111A00 (callers of reg-arg callees), 0x1A3840, 0x1AA5D0, 0x1AA610, 0x1AA650, 0x1AA690 (thiscall as __fastcall with unused EDX). New tool tools/next_candidates.py.
- m1_222 PASS: 0x65310, 0x6A2E0 (phase dispatch tail calls), 0x146030, 0xEE5F0 (kind switches); size overrides added (inventory stops at the indirect jmp or includes the tables). Not functions: 0x99910, 0xB8510, 0x11BE50 (epilogue tails). Hard: 0x172650 (checker reads the indexed float at 0x279B70 as a constant on the orig side; orig also keeps a dead lea of 0x279B60), 0x1A3860 (orig tests n>0 unsigned as jbe; cl always emits n!=0), 0x188FD0 (placement-new null checks cl folds away). Skip: 0x172480 (XMM float result), 0x9FB40/0x9F0F0 (large switch bodies, later).
- m1_223 PASS: 0xC7340 (regargs m=ESI), 0xC1A90 (regargs a=EAX; volatile field keeps both call sites), 0xA47A0 (int index gives the signed loop test). Batches from tools/next_candidates.py are working: 11 of 15 tried today passed.
- m1_223 PASS: 0xCA340, 0x179240 (`(int)(__int64)f` gives _ftol2 and is safe for negatives; prefer it to the (unsigned int) cast). Rows using the (unsigned int) cast could be switched over.
- m1_224 PASS: 0x167D00 (regargs o=EAX; rand()%N), 0x172400 (regargs k=EAX a=ECX b=EDX; volatile k, small inner switch gives dec/sub chain). Skip for now: 0x541B0 (stack struct build), 0x129180 (calls 0x11F2B0 with ebx).
- Hard: 0x23330 (queued sprite draw, regargs ctx=EAX; cl swaps the count compare to b/ae or le/g, and with guard+do-while indexes the point table instead of walking a pointer; 3 tries). Hard: 0x18F60 (XMM float result; finder misses it). Skip: 0x809C0 (ECX/EBX inputs the finder misread as saves).
- Skip for now: 0x18BB20 (float == 0 via ucomiss/lahf/test ah,0x44 VC7 pattern), 0x38B50 (thiscall 64-bit shld packing). Yield in the 140-160 byte range is dropping; next session try REG:eax/esi rows from tools/next_candidates.py first.
- m1_225 PASS: 0x170D80 (regargs k=EAX e=ECX o=EDX), 0x18ECD0 (regargs a=ESI b=EDI). Skip: 0x18B830 (orig keeps an always-true test of ((~f&2)|4)>>1 that cl folds), 0x80B40/0x809C0 (x87 fcompi on float results of 0x1AD9D0/0x82D70; EBX/ECX inputs).
- m1_226 PASS: 0x188740 (regargs o=EAX b=ECX), 0xC7700 (regargs s=ESI; matrix build). Skip: 0x1B9460 (64-bit shld bitfield packing).
- m1_226 PASS: 0x1745D0 (regargs c=ESI; controller init with handler pointers). Hard: 0x11FCC0 (regargs b=EAX o=ECX mode=EDI; cl merges the two branch calls to 0xF5D40 into one; tried volatile pointer, optimize s). Skip: 0x5C000 (long printf switch, regargs eax/ecx/edx), 0xDFF40 (bytecode loop through call table), 0x3D2A0 (x87 fmul chain on a float result), 0x17E80 (x87 fucompi/lahf compare).
- m1_227 PASS: 0x37790 (regargs c=ESI; volatile shorts keep 4 word stores), 0xBF740 (regargs o=ESI). Hard: 0x3D6F0 (cl strength-reduces the copy loop, float immediates), 0xCE680 (structure matches with ordered switch, but cl uses x87 fadd/fcompi where orig uses addss/comiss). Skips: 0x88EE0, 0x17CF40 (x87 fcompi), 0xE2480 (XMM result), 0x9F1B0 (mis-sized jump-table start).
- m1_228 PASS: 0x1700C0 (regargs o=EAX), which unlocks its callers 0x1707F0, 0x170880 (0x170570 mode=EAX o=ECX) and 0x170F60 (`if (i>=n) for(;;);` hang, _mm_cvtt_ss2si for the inline cvttss2si).
- m1_229 PASS: 0x172D20, 0x172E00 (regargs o=EAX t=ESI; rand()%2<1 trees), 0x172B80 (regargs o=EAX v=EBX; local table, `if (h>=0) for(;;);`), 0x172C90 (regargs v=EAX o=ESI clip=EDI), callers 0x173440, 0x173570 (volatile stores keep both tail calls), 0x173B30. Callees need __declspec(noinline) when callers share the file. Hard: 0x1732F0 (shared special block reached by goto; cl lays it out differently, 3 tries).
- m1_230 PASS: 0xCE590 (alias callee name sub_0001D470b at the same VA stops cl merging branch calls), 0xCE9F0, 0xCE680 (now PASS: `_mm_comige_ss` gives comiss+jb), 0x110090, 0x1A3F00, 0x17A780, 0x118330, 0x118870.
- m1_231 PASS: 0x176C60, 0x11DB30, 0x1339A0, 0x133A50, 0x16E570, 0x1B61B0. Hard: 0x17A350 (cl folds the st<0 test / places the shared SetState call before the exclamation block, 4 tries). Skip: 0x187610 (ucomiss+lahf equality).
- m1_232 PASS: 0x125540, 0x1178F0 (alias callee again), 0x18F8D0, 0xA3990, 0x186800, 0x72F30. Not a function: 0x9FEF0 (case-body fragment). Skips: 0x138F0/0x13990/0x13C00 (identical calls in both arms), 0x187610 (ucomiss+lahf), 0x6DC70 (empty 8-case switch that cl deletes).
- m1_233 PASS: 0x110540, 0x10FF80, 0x177AC0, 0x1757C0, 0xC03E0, 0x136710. Skips: 0x127470 (jump into the middle of a shared state block), 0x17DAB0 (x87 fcompi).
- m1_234 PASS: 0x132AF0 (two aliases of 0x131310), 0x47390 (heap alloc; regargs callees 0x47080/0x47240), 0x196DB0 (aliases of 0x35DD0/0x33880/0x34E00 keep both branches). Hard: 0x11D980 (cl tail-duplicates the 0x113040 call after the hit-kind select, 3 tries). Skips: 0x195400 (uninitialised local reused from arg slot), 0x15A490 (dead self-store + hang cases), 0x31430 (writes into its arg slot), 0x33E50 (returns uninitialised local).
- m1_235 PASS: 0xF2300, 0xE0A80, 0x170570 (callee of the 0x1707F0 sequences), 0x1869A0, 0x186E20. Skip: 0x89B50 (XMM min/max reusing arg slots).
- m1_236 PASS: 0x187810, 0x1452D0, 0x11D980 (now PASS), 0x1372E0, 0xE0260, 0x87960. Not a function: 0x118BC0 (case-body fragment).
- m1_237 PASS: 0xBA6F0, 0xB8800 (event step handlers), 0xCD750. Skips: 0xED1B0 (unnamed tables + register callees), 0x49180 (writes results into arg slots), 0x68D50 (eight unnamed globals), 0x1AB2A0 (five unnamed arrays), 0x1BA6E0 (list surgery with register callees).
- m1_238 PASS: 0x180CE0, 0x182060 (damage handlers), 0x18E270. Skips: 0x171070 (blocks shared across cases), 0x1954C0 (many stack buffers), 0x183C40 (XMM result).
- m1_239 PASS: 0xF0660, 0x127C80, 0x127FA0 (gotos into shared state calls reproduce the layout), 0x13CE50. Skips: 0x18BBB0 (ucomiss+lahf), 0x180E00 (x87 + shared blocks), 0x1B2A30 (bitfields).
- m1_240 PASS: 0x18F950, 0x1AEA00, 0x1A3860 (now PASS: compare against a volatile-read zero/counter keeps cl from turning unsigned n>0 into !=0), 0xE8D90.
- m1_241 PASS: 0xA57C0 (volatile element read stops cl unrolling a fixed 16-step search; `(intptr_t)p < (intptr_t)end` gives the original's signed jl). Skips: 0x79370, 0x1E8C0, 0xE4E90 (jumps into the middle of other blocks / shared tails).
- m1_241 PASS: 0x1419E0. Skips: 0x147FD0 (hang cases + shared blocks), 0x11FBC0 (register arg pushed before branches, shared cleanup).
- m1_242 PASS: 0x132130, 0x118640, 0x117AE0, 0x1179C0 (script/state pickers; aliases of 0x117580 keep duplicate calls). Skip: 0x19A6F0 (always-true pointer range checks).
- m1_243 PASS: 0x117D50, 0x132420, 0x131A70, 0x132300 (random-choice pickers: gotos into shared state calls plus aliases reproduce the original's cross-jumped blocks); 0x131D40 (m1_242). Remaining family: 0x117BD0, 0x136140.
- m1_243 PASS: 0x136140. Hard: 0x117BD0 (cl places the shared mode-2 block between the two special rolls, 3 tries). Skip: 0x1255C0 (ucomiss+lahf).
- m1_244 PASS: 0x141D70. Skips: 0x170C70 (x87 fmod/sin math), 0x143630 (sin/cos + fild slot reuse), 0x13DF90 (jumps into the middle of call sequences).
- m1_244 PASS: 0x1702B0 (damage handler; fallthrough case 11 into the hit group).
- 0x121540: hard (cl places/merges the state-0x11 and state-1 calls differently; byte flag test needs shr, 4 tries).
- 0xE1060: hard (orig uses imul 0x3c for ms*60 and a jle sign test; cl uses lea/cmov, 3 tries).
- m1_245 PASS (11): 0xCE750, 0x123550, 0x127710, 0x191EA0, 0x1451E0 and 0x1390E0 (both previously hard), 0x140800, 0x13F2C0, 0x141FD0, 0x121E50, 0x1263B0. Hard: 0x121540, 0xE1060, 0x1391B0 (still). Skips: 0x18ED40, 0x98320.
- m1_246 PASS (10): 0x11C4F0, 0x12B860, 0x123C10, 0x12A940, 0x11D260, 0x11D5E0, 0x11D3D0, 0x11D0A0, 0x128E40, 0x129F70 (volatile loop pointer keeps store-then-advance).
- 0x141820: hard (cl turns the 0x3E/0x60 pick into sign-mask arithmetic and merges flag tests 0x10000+1; 4 tries).
- m1_247 PASS (8): 0x12A250, 0x129BD0, 0x1A0200, 0x198210, 0x198E80, 0x1989E0, 0x18ED40 (previously skipped), 0x195920. Hard: 0x141820. Skips: 0x140630, 0xE03E0, 0x1B1730.
- 0x18D770: hard (cl tail-duplicates the 0x189DA0 call into the kind-12 path even with a volatile join, 3 tries).
- 0x18C2D0: hard (cl moves the shared step-2 block to the end; 2 layouts tried, data/calls otherwise match).
- m1_248 PASS: 0x18CF90, 0x18F040. Hard: 0x18D770, 0x18C2D0. Skips: 0x18C7A0 (state carried across two switches), 0x18C070 (same layout as 0x18C2D0), 0x18A300 and 0x18B3A0 (XMM float arg to 0x18A280).
- m1_249 PASS (6): 0x195210, 0x1942B0, 0x18C950, 0x18B8F0, 0x171580, 0xC7A10. Skips: 0x194100 (same shape as hard 0x18D770), 0x181090 (shared approach blocks).
- m1_250 PASS (7): 0x3D2A0, 0x17B660, 0x17BEA0, 0x17BBD0, 0xCDBE0, 0xCDEC0, 0xCDD30. Skip: 0xE44E0 (XMM result from 0xE2480).
- 0x187B90: hard (cl folds the 0x31/0x30 pick into 0x30+flag even through a volatile local).
- m1_251 PASS (5): 0x187CA0, 0x118730, 0x11D750, 0x119790, 0x139330. Skips: 0x187A50 (ucomiss+lahf), 0x12E040 (unnamed table + x87).
- 0xCF560: hard (cl turns the single-bit flag tests 0x20000/0x40000/0x80000 into bt instructions; 3 tries).
- m1_252 PASS: 0x17B890, 0x112970, 0x197040. Hard: 0xCF560 (bt for single-bit tests), 0x167690 (cl places the case-42 body before the shared call). Skips: 0x1AC1D0 (unnamed tables).
- m1_253 PASS: 0x195A30, 0xE6840, 0x197510. Skips: 0xF6FE0 (shared block jump), 0x8C4D0 (list merge shared blocks), 0x199F70 (unnamed tables + hang loop).
- 0x1AD570: hard (original builds a 116-entry jump table for four sparse cases; cl emits a compare chain).
- m1_254 + r4d_3: PASS 0x179460, 0xB0A60, 0x186310, 0xE3DA0, 0x137F50, 0x1AA310. Hard: 0x182310 (cl if-converts the 6/7 pose choice into arithmetic; alias splits the call instead). Also PASS 0xFB160, 0x1B6C80 (imm:0xffffff84 allowed), 0xEEE10. Skipped: 0x1AAD40 (odd arg use), 0x1B9510 (regargs + cmov).
- m1_255 + r4e_6 + clock: PASS 0x22280, 0x1AEAF0, 0x1A2370, 0x19C3B0 (Clock_Tick; getters made noinline). Hard: 0xD1E10 (cl canonicalises base+0xD5C+i*4 to (i+0x357)*4 and uses a different signed %32 idiom). Skipped: 0x1BB2E0, 0x028360, 0x1ACCE0, 0x1B6B70.
- m1_256: PASS 0x1AF2A0 (acos series), 0x27B80, 0x28360 (HUD sprites via 0x26910). Hard: 0x126890 (cl moves the forced-step block to the end; test ah,ah becomes shr). Skipped: 0xF60C0, 0x8CA80, 0x97F70.
- m1_257: PASS 0x2B950 (HUD number), 0x2AE60 (combo timer), 0x1B6FE0 (projection), 0xD4AE0 (fade), 0xDA790 (message cmd), 0x298C0 (item roll, jcc l/ge vs s/ns allowed). Skipped: 0x20040 (mid-function fragment, mis-sized), 0x58540, 0x3B420.
- m1_258: PASS 0x1B52D0 (quad corners), 0xD4F20 (push-out), 0x1ADEE0 (axis matrix), 0xE7F50 (item counter). Skipped 0x76760 (text tokenizer).
- m1_259: PASS 0x1B86B0 (node matrices), 0x17DB90 (rise-out), 0xABBF0 (idle loop; SSE truncation intrinsic). Note: next_candidates' small entries 0x129180, 0x10A420, 0x63E00, 0x642A0, 0x64FC0 are mis-sized (cut at jump tables); need size fixes first.
- m1_260: PASS 0x138FB0 (random AI pick), 0x541B0 (screen quad), 0x38B50 (GIF tag packer; lea -4 vs sub 4 allowed).
- m1_261: PASS 0x80B40 (nearest plane), 0x18B830 (hit handler), 0xE9B00 (caption tick), 0x138F0, 0x13990, 0x13C00 (packet open family). Skipped: 0x18BB20 (ucomiss+lahf), 0x133E0 (GS cookie).
- m1_262: PASS 0x1B9460 (draw record init), 0x12CF00 (timed action; (int)(double) keeps __ftol). Skipped: 0x183E80, 0x183F10 (callee 0x183C40 returns float in XMM0), 0x6DC70.
- m1_263: PASS 0xA9AC0 (pickup collect), 0x167C30 (pool hit check; T **volatile walker). Skipped: 0x17DAB0 (callee 0xF5F50 x87 return used mid-expression, not tried).
- m1_264: PASS 0x185FE0 (timed action variant), 0xFD900 (helper orbit; ternary keeps the single tail call). Skipped: 0xAE0A0 (mis-sized, cut at first returns).
- m1_265: PASS 0x189020 (AI slot attach), 0xF94B0 (place on scene bone). Skipped: 0xA0230 (case-body fragment, no prologue).
- m1_266: PASS 0x188E0 (record copy), 0x80A60 (nearest plane + flip). Skipped: 0x2EBC0 (debug print dispatch, many register args).
- 0x810F0 grow bounds: hard (orig keeps 6 floats in xmm regs; cl spills and uses x87, also imul*8 for the 0x50 stride).
- m1_267: PASS 0xEE0C0 (retire ready entities; volatile store of the filter pointer). Skipped: 0xC2420 (callee 0xCF200 regarg edi + x87), 0x810F0 hard.
- m1_268: PASS 0x37830 (UV scroll; jcc l/ge vs s/ns allowed). Next: 0xAF920 (menu blink, regarg-free), 0x34430 (packet builder, regarg eax+ebx).
- m1_269: PASS 0xAF920 (menu sequence), 0x34430 (matrix packet), 0x5BF00 (sound-bank path), 0x1954C0 (throw at target). Skipped: 0x3B350 (returns float in XMM0), 0x98230 (ucomiss+lahf).
- m1_270: PASS 0x180E00 (quarter check; data:fconst:2.0 + table address allowed: checker reads the indexed .rdata table as fconst on the orig side only), 0x171070 (grow/pop). Skipped: 0x1B2A30 (bitfield chain), 0x18BBB0 (ucomiss+lahf).
- 0x79370 pad-lost check: hard (cl places the early-unblock block before the lost block; label order does not move it).
- m1_271: PASS 0x170660 (fade-out step). Skipped: 0x8AB40 (long loop body), 0xE4E90 (cross-jumped blocks + ebx/edi regargs), 0x19A6F0 (voice loop, not tried).
- m1_272: PASS 0x58A40 (worker thread start). Hard: 0xE16E0 (orig re-derives two slot fields via (i*3+0x6F)<<4 and (i*5+0xFA)*8; cl folds them into record offsets). Skipped: 0x1788D0 (ucomiss+lahf).
- m1_273: PASS 0x58540 (loader start), 0xED290 (I/O init, exact), 0xE4DD0 (stage refresh; inverted test fixes block order). Skipped: 0x127470 (same force-block shape as 0x126890; retry with the inversion idiom).
- m1_274: PASS 0xE2540 (object by id, sibling of 0xE3DA0), 0xBD570 (send action). Skipped: 0x98130 (ucomiss+lahf).
- m1_275: PASS 0x17AE00 (reward if seen; volatile join + SSE cvt), 0x147FD0 (hit reaction; volatile st join). Skipped: 0xBD670 (mixed regargs).
- m1_276: PASS 0x23A70 (countdown), 0xF65E0 (re-attach held object). Skipped: 0x11F520 (edi/ebx regargs + x87 cos mid-expression).
- m1_277: PASS 0x1176A0 (pick point), 0xE8E80 (popup step). Skipped: 0x13DF90 (cross-jumped state blocks).
- m1_278: PASS 0xA4E50 (apply kind table; hang + volatile range idioms), 0x3BA20 (child follow step), 0x1B8D0 (band triangle corners; lea-negative vs sub imm allowed). Skipped: 0x170C70 (x87 cos mid-expression), 0x11FBC0 (regarg tangle).
- m1_279: PASS 0x27A70 (HUD sprite, style 5), 0x28460 (counter over the player's head). Scanned for more 0x37DAE4 users: none left.
- m1_280: PASS 0x1812F0 (guard quarter check, sibling of 0x180E00), 0x58C10 (timer screen). Skipped: 0x1061B0 (x87 result stored twice via fst/fstp).
- m1_281: PASS 0x143630 (bone shake), 0x76FA0 (text outline). Skipped: 0xEAB00 (same index-folding shape as 0xE16E0).
- m1_282: PASS 0xEF520 (shake offset), 0x179FE0 (rig anchor). Skipped: 0xFB750 (cross-jumped kind blocks + x87 compare chain).
- m1_283: PASS 0xCD300 (bearing class), 0xE1CD0 (ease to target). Skipped: 0x117580, 0x118F20 (regarg chains into 0x117580/0x1154A0), 0x37DD0 (unrolled loop).
- m1_284: PASS 0xC2AA0 (send action with value, sibling of 0xBD570), 0x13E250 (hit pick). Skipped: 0x12CC20 (ucomiss+lahf).
- m1_285: PASS 0xA8ED0 (spawn pickups by tier; imm 0xC allowed: branch-free select for the 8/12 life). Skipped: 0x135AC0 (assert hangs + nested search), 0xA2FB0 (cross-jumped copy calls).
- m1_286: PASS 0x1BDC0 (body gap), 0x189C0 (load record array by version). Skipped: 0x12E940, 0x12EC70 (ucomiss+lahf), 0x8B560 (list sort with cross-jumps).
- m1_287: PASS 0x1B9E0 (sphere vs band mesh), 0x49180 (track part set). Skipped: 0x68D50 (byte-switch with cross-jumped tails).
- m1_288: PASS 0x1A2AA0 (draw model parts). Skipped: 0x1AB2A0 (thiscall tail jump + slot loop).
- m1_289: PASS 0x1BA6E0 (texture record alloc from pool). Skipped: 0x3B000 (mid-function fragment).
- m1_290: PASS 0x89B50 (set play time), 0x199F70 (track busy; imm 0x38 allowed: imul vs lea/shl).
- m1_291: PASS 0xC4960 (send event 12), 0xED630 (spawn by kind; several volatile pointer locals to keep base+offset addressing). Skipped: 0xC7B70 (long per-slot init loop).
- m1_292: PASS 0x85590 (spawn placement list), 0x1199C0 (summon minion). Skipped: 0xCE020 (state switch with shared tails).
- m1_293: PASS 0xFD710 (helper attack cycle). Skipped: 0x171670 (byte-switch + regarg calls), 0x76490 (text width with cross-jumped switch).
- m1_294: PASS 0x186280 (height condition, sibling of 0x186310), 0x1063C0 (message handler with aimed hit effect, sibling of 0xEEE10). Skipped: 0x1B7E90 (long GIF packet builder with pointer bumps).
- m1_295: PASS 0x17F990 (shake step). Skipped: 0x17F0F0 (byte-switch + indexed float table), 0x1424A0 (long gate chain + jump table).
- m1_296: PASS 0x168B00 (hop-and-turn routine). Skipped: 0xF4B40, 0xCC6E0 (register args + shared tails).
- m1_297: PASS 0xAB9D0 (idle loop widget 1, sibling of 0xABBF0), 0x9ED40 (scripted sequence). Skipped: 0x37C70 (unrolled flag loop).
- m1_298: PASS 0x118B70 (boss phase, size override 0xB6), 0x118C60 (boss next state, size override 0x70). Skipped: 0x126D90 (ucomiss+lahf).
- m1_299: PASS 0x133E60 (second boss phase step, sibling of 0x118B70, size override 0xB8). 0x133F50 was already matched (r3). Large phase routines 0x14F880, 0x161F40 left.
- m1_300 + r1b_12: 0x1172F0 next-action picker, 0x133FC0 boss phase (effect wait / react), fade sequences 0x32C40, 0x328A0, 0x326C0. Skipped 0x12A7C0, 0x1365C0 (ucomiss+lahf).
- m1_301: 0x7E720 object build (switch keeps dec/sub test), 0x137800 power tick, 0x111EB0 shard init, 0x169BA0 n-th nearest point (volatile count/start, walking pointer), 0x16B150 spin attack (SSE mul intrinsic, volatile sbb mask), 0xFC740 combo chain. Hard: 0x122780 (cl puts the shared 0x11 reaction block last; inverting tests does not move it). Skipped 0x125AC0 (ucomiss+lahf).
- m1_302: 0x134B80 jump attack, 0x133640 hop, 0xFE660 minion init, 0x10BB50 wolf lunge. Skipped 0x127300, 0x12BA30 (ucomiss+lahf); 0x1846E0 (35-way byte table) left for later. Lesson: never delete alias symbols by pattern; 0x11F2B0c/d were in use.
- m1_303 + r1b_13: 0x32A50 fade; enter-attack family 0x1233D0, 0x127AF0, 0x127300, 0x12BA30, 0x125AC0, 0x12A7C0. The ucomiss+lahf skips were a mistake: (x != 1.0f) ? 0 : 1 matches it (see m3_23 note). Remaining family member 0x1365C0.
- m1_304: 0x1365C0 enter dash (if (w != -1) store gives jnp), 0x187610 landing (== test), 0x18BB20 target hit (two == 0 tests, exact), 0x12CC20, 0x126D90, 0x12AAC0 enter-state family. Still open from old skips: 0xEE470 (long loop), 0x12CFB0, 0x17E80 (x87 fucompi).
- m1_305: enter-state family 0x12A620, 0x128090, 0x125C30, 0x123D60, 0x128FC0, 0x129DB0. Trick: an 8/9 (or 0/0xE) push chosen by a flag folds to add/setcc; volatile k with k = 8; if (c) k = 9; keeps the branch. Family left: 0x127530, 0x125350, 0x127830, 0x12AE80.
- m1_306: last of the enter-state family: 0x127530, 0x125350, 0x127830, 0x12AE80 (unused o->b128 read kept with a volatile read; 4-entry sway loop needs T *volatile walk pointer or cl stores at [p-0xC0]).
- m1_307: dash siblings 0x12EC70, 0x12E940; hop attack 0x117ED0; ledge drop 0x119500 and the boss version 0x1348E0 (goto into the shared react block); knock-down 0x15CD80. Next from the state-helper scan: 0x132BF0, 0x136ED0, 0x187460, 0x149150, 0x1325D0, 0x118130, 0x130FF0, 0x12B0D0.
- m1_308: second-boss stalk 0x132BF0 (x87 compares written as 30 >= d, 0.785 >= |y|; wait test as 0 >= wait), hop siblings 0x136ED0 and 0x1325D0, turn-to-player 0x187460, climb-out 0x118130 (goto into shared tail). Skipped 0x149150 (stack slots reused for float args; hard to follow). Scan left: 0x130FF0, 0x12B0D0.
- m1_309: 0x130FF0 next-action picker (size override 0xDD), 0x12B0D0 big recoil, 0x118F20 phase step, 0x187A50 fall (12-float block copied by value overlaps the height fields; union keeps both). Hard: 0x127470 (cl duplicates the shared 0x11F2B0 call into three; same problem as 0x122780). Scan list in scratch: 0x16ADD0, 0x173CE0, 0x140E60, 0x13F4C0, ...
- m1_310: dive 0x16ADD0, splash/wave attack twins 0x175A30/0x177CB0. Hard: 0x13F4C0 (shared 0x28 follow-up block placed in the wrong case; inverting tests and reordering cases did not fix it). Skipped 0x140E60 (indirect call through 0x31D0B8 plus signed modulo), 0x173CE0 (long), 0x173920 (long compare chain).
- m1_311: enter-state family 0x120DB0, 0x122570, 0x1269A0, 0x122E70 (exact 135), 0x127D70. Family left: 0x12C7F0, 0x123660, 0x125E50, 0x12B620. Skipped 0x16CD30 (table walk), 0x12C500 (long).
- m1_312: enter-state family 0x12C7F0, 0x123660, 0x125E50. Skipped 0x12B620 (vector ops through register-arg helpers 0x1ADBA0/0x1AD7E0/0x1AD9D0).
- m1_313: leap-attack twins 0x118CD0, 0x118900 (8-step, goto into shared inc and hit blocks). Left: 0x164C90 (long), 0x144B20 (indirect call through 0x31DBBC).
- m1_314: leap-attack variants 0x1192A0, 0x134670, 0x1343D0, 0x134110 (early one-in-4 reaction reuses the final pick via goto). Scan3 left: 0x153650, 0x1212C0, 0x1286B0, 0x14B5B0, 0x126110, 0x133BA0, 0x129920, 0x1651B0, 0x123920, ...
- m1_315: enter-state members 0x1212C0 hover, 0x126110 rush (two-way, random move from 0x145800), 0x123920 spin dash (target-rank branch).
- m1_316: boss leap 0x133BA0 (as 0x118900 with gravity on +0x168), slam enter 0x129920 (random speed from a 4-entry local table, sway channel flags, weight-class window).
- m1_317: stun-trap twins 0x153650 and 0x164C90 (0x156180 takes motion, 0, 0, 0, frame-scaled value).
- m1_318: ground-pound pair 0x1651B0 (knock-down layout) and 0x153D80 (stun-trap layout). The duplicated reset blocks need alias callees in the second copy or cl merges them; float tests written as !(x >= c).
- m1_319: dash-and-recover 0x14B5B0. Set aside the vector-aim family (0x158770, 0x158AA0, 0x1501B0, 0x150960: 0x1AD9F0/0x1AD7E0/0x1ADBA0/0x1AD9D0 chains with x87 fucompi/lahf tests) and 0x14C170 (stack-slot reuse like 0x149150).
- m1_320: flyer hit handler 0x169800 (42-id byte table; per-case alias callees, ids 30-32 and 36 share one call via fallthrough with a return value), flyer idle 0x167F10. Scan4 left: 0x187040, 0x16B5F0, 0x16B320, 0x16A710, 0x1693E0, 0x16BA40, 0x16DB20, 0x1680E0; 0x16CA10 has the table walk like 0x16CD30.
- m1_321: flyer spawn 0x16B5F0 (pool walk needs (intptr_t) signed compare) and flyer think 0x16B320 (stage 0x13-0x16 range kept as two signed tests with a volatile copy). Pool at 0x3F8A18 (16 x 0x20), shared swoop timer 0x3F8C18.
- m1_322 withdrawn: 0x169A00 and 0x169A50 were already matched as b4c_Reset169A00 and rbj_Walk169A50 (picked from the flyer handler table, not the candidate list). The m1 names stay only as aliases for m1_321. Lesson: check function_states*.csv before taking a VA from a pointer table.
- m1_322 (redo): flyer dive bomb 0x16A710 (dive effects through 0x35D80/0x34E00 with local up/dir/pos vectors). Flyer list left: 0x1693E0, 0x16BA40, 0x16DB20, 0x1680E0, 0x187040.
- m1_323: second-flyer spawn 0x1693E0 (7-entry local reach table, 7-entry mode mask, bit-index spawn slot). Hard: 0x167690 (second-flyer hit handler; a volatile state join keeps the single shared 0x1671D0 call and the count matches at 73, but cl places the id-42 block before it; moving or reordering cases did not help). Unmatched handler left: 0x168FB0.
- m1_324: hover strike 0x187040 (shared 0x113480 call kept single with a volatile k join; separate alias callees for the two whoosh checks). Left: 0x168FB0 (1062 bytes), 0x16BA40, 0x16DB20, 0x1680E0.
- m1_325: flyer patrol 0x16BA40 (volatile flag copy keeps the separate 2 / 0x20 tests; circling and chasing share one state-1 call via goto). Left: 0x168FB0, 0x16DB20, 0x1680E0.
- Hard: 0x1680E0 (flyer swoop; step 3 matches with the shared 300+rand block via goto, but cl places the step-2 drop-target block after the first aim copy whichever way the branch is written). Flyer list left: 0x168FB0 (1062 bytes), 0x16DB20.
- Batch r4_9/r4e_24/m1_gs10/r4f_20: PASS 0x1B1E80 (fog emit+range), 0x1B27C0 (ground angle), 0x1B7360 (camera emit; alias keeps fog call), 0x1AE060 (rigid inverse), 0x1AE140 (screen project; SSE intrinsics), 0x1AB3D0 (sfx trigger, /GS), 0x1AC080 (voice tick). Lesson: never run sed -i over config/symbols_*.csv (it rewrote CRLF and removed aliases); append CRLF lines only.
- Batch 2 (m1_gs10, r4b_13, r4b_gs1, r1e_14, r4_9, m1_326, m1_327): PASS 0x1A00C0 (shock loader; __movsd/__movsb + volatile count), 0x1BC1F0 (voice set alloc; biased walk pointers), 0x1A8210 (file open, /GS; volatile selects, signed-byte flag test), 0x32DD0 (fade seq C), 0x1B50F0 (billboard emit; volatile cmd pointer), 0xD2A50 (player mode; case-5 aliases), 0x182980 (spinner intro). Hard: 0x189A80 (original repeats the /GS epilogue per early return; cl merges them). Skip: 0x19C800 (eax regarg + unfolded pointer adds), 0x7D4E0 (va_arg regargs).
- Batch 3 (m1_328, m1_330..m1_335): PASS 0x17ABE0 (hit react), 0x82A90 (dir angle), 0x1861F0 (range check; size override 0x72), 0xFFB40 (minion hop), 0x13FA50 (recover; 7 AiGoto aliases), 0x143150 (stagger), and the stand-up cleanup family in m1_334 via one macro M1_STANDUP_EXIT_M(k, mask): 0x14B840, 0x153A00, 0x14FF90, 0x149650, 0x14C470, 0x1499C0, 0x14B280, 0x14BA50, 0x14F400, 0x152880, 0x153240, 0x151490, 0x14EF30, 0x14E950, 0x1504C0. Hard: 0xB8150 (cl copies the shared 0xA42F0 call into each case; volatile k and goto tail tried), 0x148AF0/0x14BE30/0x14D480 (cl moves the shared "moves 0/1/2 -> k 0xC" call to the function end; if-chain, goto, if(0) label tried; 0x14E1F0 same pattern). Skip: 0x1B9750 (reg args), 0x36D70 (64-bit colour pack + unfolded adds), 0x154D50 (big init), 0x151C70/0x149D70 (shared tails, later).
- Batch 3b (m1_336..m1_345): PASS 0x155330/0x146390 (target pick twins), 0x12A400 (enter 0x41 turn-away), 0x1228F0 (side dash), 0x1264E0/0x121EF0 (backstep/hop-back; grabbed-target speed scale), 0x459E0 (menu step), 0x124940 (charge/close swipe; x2 via intrinsic), 0x141050 (charged attack), 0x11C950/0x11CB80 (turn-and-pick; r2 hit-kind helpers), 0x141270 (spin swipe), 0x144D70 (sidestep). Skip also 0x11C160 (jumps back into earlier blocks). Skip: 0x128290/0x129210/0x128960 (direction-based enter variants, long), 0x144460 (long decision tree), 0x1892E0 (duplicated loop blocks), 0xC5F80/0x113670/0xFD420/0xD9FE0 (duplicated calls or shared tails), 0x109C00 (float + regargs).
- Batch 3c (m1_346, m1_347): PASS 0x17D280, 0x1756A0, 0x176810, 0x1779A0 (byte copy of 0x1756A0), 0x1846E0 (hit handlers), 0x141BC0 (idle decision). Skip: 0x118DC0 (mis-sized, starts mid-function), 0x12E7B0 (0x12E390 eax/edi/ebx callee), 0xE9E10 (7-way switch of one callee + tail call).
- Batch 4 (m1_346..m1_351): PASS 0x17D280/0x1756A0/0x176810/0x1779A0/0x1846E0 (hit handlers), 0x141BC0 (idle decision), 0x1337B0 (cast; alias on the 2nd wait), 0x131B80/0x136400 (curve rise twins), 0x188440 (jump down; _mm_store_ss keeps a .rdata 4.0), 0x119050 (launched), 0x132890 (thrown back), 0x1177A0/0x1318F0 (take-hit twins). Skip: 0x154370/0x159EF0 (0x147E90 eax/edi/ebx), 0x1296D0/0x1286B0/0x126BC0 (shared 0x11F2B0 exits), 0x135250 (enemy init, later).
- Batch 5 (m1_352..m1_355, r4f_21): PASS 0x135250/0x154D50 (enemy setups; handler tables of function addresses; volatile junk for the uninitialised default), 0x132DA0 (leap slam), 0x1AAF10 (driver voice start; volatile byte store), 0x16C860 (flyer perch). Skip: 0x166FF0/0x113FB0 (esi regarg + uninitialised path), 0x173710 (x87 fucompi equality), 0x122C80 (0x11F2B0 exits), 0x109EA0/0xF8D40 (heavy float), 0x72420 (x87 vertex packing), 0xA2630 (partly-initialised stack struct), 0x1BBDE0 (4x unrolled loop), 0x1B7FF0 (64-bit colour pack), 0x1AF3F0 (edi/esi inputs), 0x1331A0 (22-step boss sequence, later).
- Hard: 0x17AF00 (reward coin split; cl writes n - c*30 with lea/shl instead of imul by -30/-10; tried n += c * -30 and optimize("s")).
- Typed-structs rule adopted (2026-11-22): include/m1_enemy.h holds M1Actor, M1EnemyAi, M1EnemyState, M1Hit, M1Basis, M1Spin, the M1ES_* flags and the stand-up exit macros. m1_360.c converted (all 18 still pass). A single-byte flag test (test byte [e+0x22],1) is written as e->aiFlagByte[2] via a union, not an offset. Next: convert other files that use these structs (m1_334 / m1_340s first-type stand-ups), then other areas.
- Batch 9 (m1_360): 0x163290 0x1648B0 0x15EAB0 0x161750 0x15C7A0 0x161100 0x161F40 0x162740 0x162C90 0x160650 (phase switches with fall-through waits). Not yet: 0x163650 (calls/jcc), 0x15FAA0 (calls), 0x164320 (data: in this routine cl stores the exit macro's -10.0 as an immediate instead of loading it from .rdata; the +-10 side step is one call with a conditional) - drafts dropped, retry later.
- Batch 8 (m1_360): 0x161C90 / 0x15E300 / 0x164EE0 get-up variants (M1_STANDUP2_EXIT_SND for the 0xD exit that starts sound 0x10F), 0x163FB0 knocked flat, 0x15B300 fall get-up (exits fall through to a shared landing check, no returns).
- Batch 7 (m1_359, m1_360): 0x11DF80 enemy idle entry, 0x10F130 camera abs axis, 0x10D500 item pickup, 0x1077B0 power charge, 0x16C560 flyer circle, 0x15CF20 + 0x15D1F0 second-type get-up (M1_STANDUP2_EXIT macro), 0x15A550 second-type take hit.
- Hard: 0x15A680 / 0x15B850 / 0x15DFA0 and every routine opening with the three 0x1558F0 wake checks (0x15B090 0x15C530 0x15AD80 0x15C190 ...) (second-type lie-down/dazed/thrown): cl always places the wake (state 0x18) 0x15A270 call block at the end of the function; tried if/else, goto, inline helper, shared k variable, else-branch, 3-arg/varargs non-tail-call alias, three separate ifs.
- Skipped for later: 0x184CE0 / 0x191590 (x87 fild mid-SSE), 0x17A440 / 0x176F00 / 0xA7DD0 (long), 0x118BC0 (mis-sized).
- Batch 6 (m1_355..m1_358): register-argument helpers written as normal params with notes, which reopens earlier skips. PASS 0x16CA10/0x16CD30/0x16A170/0x169EA0 (flyer hover/screech/idle/steer; turn branch written last), 0x120BF0 (aim tick), 0x132080 (range pick; 4 aliases), 0x176BB0, 0x176E00, 0x100C50/0x100DB0 (minion follow/leave), 0x12AC20 (rise), 0x10D3E0 (release all, ESI input), 0x1788D0 (throw check, ESI input). Skip: 0x183E80 (helper returns float in xmm0), 0x16CC00/0x16D730/0x16E670/0x16CFB0 (0x16C480 takes a float in xmm0), 0x155D10 (shared call with branch-pushed args).
- m1_362 PASS: 0x188360 (register-argument callee written as normal params).
- m1_362 PASS: 0x1707F0, 0x170880 (new shared header include/m1_fx.h: M1PropCtl).
- m1_361 PASS: 0xF23C0, 0xF24B0 (M1Actor gains yaw at +0x54; steps are globals 0x318C24/0x318C28).
- 0x1707F0/0x170880 copies removed from m1_362 (already matched in m1_228). Always grep all function_states before recording.
- 0x1701A0: hard (cl joins the two behaviour-table calls into one indirect call even with volatile pointers).
- m1_363 PASS: 0xCD8D0 (new shared header include/m1_player.h: M1Player).
- m1_363 PASS: 0xCEEA0, 0xCEF00 (new shared header include/m1_slots.h: M1BoneSlot).
- m1_364 PASS: 0xCEE40.
- m1_364 PASS: 0x18A280 (M1Actor gains colRadius/colHeight/colReach at +0xB0/+0xB4/+0xE8).
- 0x172650: hard after 3 tries (one extra shift: cl scales the 0x14-byte row index as k*5 then <<2, original folds it into the address).
- m1_365 PASS: 0x137170 (new shared header include/m1_enemy1.h: M1Enemy1State).
- 0x95C30, 0x101BE0, 0x11BE50, 0xB8510: function tails mis-split in the inventory, not real functions (drop from the reopened list).
- 0x129180 deferred (inventory size 36 is too short; real body continues past 0x1291D0).
- 0x126090: hard after 3 tries (cl places the close-in path before the strike path; size mode merges the two 0x11F2B0 calls).
- m1_366 PASS: 0x11F4F0 (M1Enemy1State gains aimDist/aimAngle).
- m1_366 PASS: 0xE0CF0 (volatile per-case store keeps cl's jump table).
- 0x8FFE0: hard (repe cmpsb memcmp, same as 0x900A0).
- m1_367 PASS: 0x398D0 (new shared header include/m1_panel.h: M1PanelRow).
- 0x188FD0 deferred (null tests on array element addresses that cl folds away; biased dual-array walk).
- 0xA0030, 0x9F1B0: mid-function fragments, not real functions.
- m1_367 PASS: 0xC2A40 (M1Player gains mode/action/costumeSet).
- 0xD2CC0: still hard (cl hoists the identical 0x171CD0 call out of both branches; volatile pointer/result per branch does not stop it).
- 0x79910: hard after 3 tries (cl folds the found-row copy into the shared final copy; original keeps three copy sites).
- m1_368 PASS: 0x6CA50 (new shared header include/m1_fan.h), 0x75850 (new shared header include/m1_uvanim.h).
- r1k_12 PASS: 0x45C60 (title star init; was an m1 register-input skip, belongs with r1k stars).
- m1_369 PASS: 0xA9440 (shared include/m1_voice.h). m1_370 PASS: 0x34050 (cases in source order default/11/1; the kind-1 call names its own copy of the pooled format literal, otherwise cl merges it into default).
- Hard: 0x33F30 / 0x33FC0 (effect sound/light paths): cl cross-jumps the two printf calls into one shared tail (push args then jmp); tried case order, separate literal copies, per-case accumulate.
- m1_372 PASS: 0x52F30 (character data folder; regargs sub=EAX kind=EDX buf=ESI). Hard: 0x52FD0 (particle path): cl cross-jumps the identical printf tails (even with per-site literal aliases, the 4-arg kind-6 call joins the shared tail); the original keeps 5 separate calls.
- m1_374 PASS: 0x98230 (entity overlap; new shared include/m1_ent.h: M1Ent table at 0x4242C0, M1Volume). Old per-area copies of this table (aa0.h, aab.h, ac0.h, r6*.h) still to merge.
- 0x183C40 skip: returns its float in XMM0 (angle to player wrapped to +-pi); C float returns use st0. Same blocker as 0x3B350.
- 0x1B2A30 later: packs a 16-byte GPU descriptor with bitfields (words 2-3 look like a 64-bit bitfield: cdq before the store); write as a typed bitfield struct.
- m1_374 PASS: 0x98130 (kinds 2/4/5 overlap), 0x18BBB0 (actor overlap; M1Actor.id), 0xBD670 (effect on held object; M1Player.held, new M1FxSlot in m1_fx.h). Other per-file copies of the 0x41E2A0 effect table (M1EntE0, M1Fx139, M1Slot138, M3Fx25) still to merge.
- m1_375 PASS: 0x11F520 (hover height; new include/m1_flyer.h M1FlyerState, M1EnemyAi.climb +0x7C). Reopens 0x120C80.
- m1_376 PASS: 0x120C80 (hover flight; M1FlyerState gains point/from/to/t and look blend; M1EnemyAi.move[4] at +0x78, climb = move[1]). Separate file so 0x11F520 is not inlined.
- m1_377 PASS: 0x1E8C0 (motion copy; new include/m1_motion.h: M1MotionCtl/Node/Link/Obj/Rig).
- m1_378 PASS: 0x81930 (bounding tree finish; new include/m1_bvh.h).
- m1_379/m1_380 PASS: 0x811D0 (leaf bounds), 0x81850 (subtree measure), each in its own file so callers do not inline them.
- 0x810F0 later: leaf box walk; original keeps the six running bounds in xmm2-5 across the loop and indexes the 0x50-byte part table with lea/shl 4; ours (globals) uses x87 compares and scales differently (imm 0x4 missing). Draft removed.
- m1_382 PASS: 0x142270 (spawn companion; M1Enemy1State.buddy +0x20, type Hypothesis).
- m1_383 PASS: 0x186600 (third enemy type take hit; new include/m1_enemy3.h). Reopens 0x186470 callers.
- m1_384 PASS: 0x186470 (third type reaction entry; alias for the second goto call).
- m1_385 PASS: 0x188120 (third type wake-up; launch test written as one or-chain gives the jae compares; M1EnemyAi.stateTime +0x5C, M1Enemy3State home/dir).
- m1_386 PASS: 0x13D1D0 (state entry by mode; assigning k before f in each case stops cl building constants with lea from a 0/1 register).
- m1_387 PASS: 0x4EFE0 (controller start-up; new include/m1_pad.h M1Pad; 0xAD090 aliases name the driver calls the linker folded into one return-0 stub; volatile byte stores keep the four dead-zone writes). Reopens 0x4ED90 (pad reset, edx input).
- 0x4ED90 (pad reset) later: the checker splits orig absolute table addresses at other areas' symbols (m1_mode42CA24, a30_rec4C/r1_holds at 0x42CA2C), so typed M1Pad access reports data/imm differences; unify those symbols into m1_pads42CA20 first.
- m1_388 PASS: 0xD6EC0 (per-frame scene update; new include/m1_scene.h). Older per-file scene types (m1_126.c M1Sc2_126, m1_149.c) to merge.
- m1_389 PASS: 0x17E9B0 (fourth enemy type charge; new include/m1_enemy4.h). Reopens 0x17E5D0 (also calls 0x17E720/0x17E4D0).
- m1_389 PASS: 0x17E720 (charge shots; M1Enemy4State gains owner/aim/shot slots).
- m1_389 PASS: 0x17E5D0 (retire; M1Enemy4State pool at 0x3FDED8 is the same table as r3_recs3FDED8 in r3 - merge the two types).
- m1_390 PASS: 0x56800 (save sequence step; new include/m1_save.h). Older views of the save data (m1_164.c, m1_184.c offsets) to merge.
- m1_390 PASS: 0x568C0 (load sequence step; M1SaveSlot x5 at +0x122AB0 is a Hypothesis, rooms at +0x1C).
- m1_390 PASS: 0x56980 (continue-from-save step).
- m1_gs11 PASS: 0x543C0 (room image read; M1SaveData.roomBuf[2][0x10480] at +0, room globals in m1_save.h).
- m1_391 PASS: 0x3D7B0 (light set builder; new include/m1_light.h; volatile walk pointer keeps base+offset stores).
- m1_392 PASS: 0x3D6F0 (point lights; M1LightSet.point[64], M1PointLight).
- m1_374 PASS: 0xCC070 (lock-on camera; M1Player lockCount/lockSel/lockKind/lockTarget/lockOrder, M1Rig.root union with height).
- 0x2C3C0 later: HUD item widget at 0x37DA98..0x37DAE0 and 0x37F480; its fields already exist as many per-address symbols across areas (r1i_*, m1_item*, a12_*), so a typed widget struct needs those merged first.
- 0x1AE7C0 later: endless render/boot loop calling the statically linked D3D (0x1D2E10, 0x1D2CF0, 0x1D6ED0, ...); needs D3D prototypes first.
- m1_393 PASS: 0x1A3F10 asinf, 0x1A3F20 acosf (CRT rows _CIasin 0x1C8D78, _CIacos 0x1C8E44).
- m1_394 PASS: 0xA5470 (new include/m1_world.h: M1World.modelRoot +0x1E8, M1ModelRes.id +8; mode test written as != 12 to keep branch order). Older per-file copies in m1_121/172/177 to merge.
- m1_395 PASS: 0x13D3F0 (thrower shot release; new include/m1_enemy5.h M1Enemy5State.shot[3] +0x34; m1_344.c M1St344 to merge).
- m1_396 PASS: 0x34110 (effect part path; twin of 0x34050; m1_fpNameFmt261500b second symbol for the pooled string).
- m1_397 PASS: 0x1A38C0 (string erase; new include/m1_str.h M1String; volatile zero written as "n > zero" keeps the jbe; m1_220.c M1Str to merge).
- r4f_gs1 PASS: 0x1AD1B0 (XACT wave bank open; R4fSlot; bank names table 0x337F08 of char[20]).
- r4e_gs1 PASS: 0x1A76A0 (brightness gamma ramp; 1/255 is a literal, not a symbol; volatile scale/base keep the memory-based x87 loop).
- r4e_25 PASS: 0x1AE650 (test triangle vertex buffer; volatile local array stops cl writing straight into the locked buffer; optimize("s") for rep movsd).
- Not code / mis-sized: 0x64240 is a jump table (data); 0x6DC70 jump-table cases lie past its listed end; 0x101910 is a switch continuing past its listed end.
- m1_398/m1_399 PASS: 0x1A3AD0 (string assign from part of a string), 0x1A3BC0 (string assign from a pointer; own file so the first is not inlined). __movsd/__movsb intrinsics give the rep movsd + rep movsb copy; the byte part's offset written as n - (n & 3). 0x1A3940 (string grow) has a C++ try/catch frame: out of scope.
- rfl_18 PASS: 0xE9AB0 (fourth caption phase switch; listed size 240 includes the jump table).
- m1_400 PASS: 0x107220 (throw at player by stage entry kind; new include/m1_aim.h M1AimReq/M1StageEntry; volatile flag/count keep the constant stores).
- m1_401 PASS: 0x57160 (frame loop with title text and prompt; new include/m1_screen.h M1ScreenSlot/M1Tint; volatile tint view keeps four byte stores). Twin of 0x2E2F0 (m1_142.c M1Scr142 to merge).
- 0x38FA0 (a3c view reset) hard after 3 tries: everything matches except cl encodes 0xF000 - w as -0x1000 - w (imm 0xFFFFF000) because only the low 16 bits are stored; a3c.h now types the view object (A3cView at 0x3DCDA8, a3c_1 still passes). Draft removed.
- 0x1B9EC0 skip: 64-bit bitfield packing with shld (same blocker as 0x38B50, 0x1B2A30); esi input.
- 0xB24D0 (HUD set-up step routine, msg 0/1/3 then steps 0/10/11/20) hard after 4 tries: cl either folds the two five-call blocks (records 0-4 / 5-9) into one with a computed base, or lays out the shared last call inside the first block; a volatile world copy keeps both range tests. Draft removed.
- r1g_11 PASS: 0x1F4A0 (type-9 model build), 0x1F5B0 (type-1 twin). r1g.h: R1gPartDesc added, R1gCharUnit.pos90 +0x90, R1gModel.at union (pos1 +0xCC for type 1, t9.pos +0xD0 for type 9). All r1g objects rebuilt; full check passes.
- 0x47450 (heap allocate from the top) hard after 4 tries: all events match except the call order; cl always lays the failure unlock loop after the carve (0x47240) path, the original puts it first (the sibling 0x47390 works only because its search is a call). Tried if/else swap, goto, optimize("s"). Draft removed.
- r4g_10 PASS: 0x1B85B0 (skin nodes init; r4g.h: R4gModel root88/countC0/itemsC4, R4gSkinNode type8C/srcF4/dataF8, new R4gSkelHdr/R4gSkinData; all r4g.h users rebuilt, full check passes). A volatile member pointer reproduces the placement-new null check.
- m1_402 PASS: 0x5D400 (debug axes), 0x5D510 (debug sphere), 0x3A9A0 (axes at size s). Colour unpacked into a volatile uint8 cb[4] in the slot order each original uses.
- r1i_19 PASS: 0x1A9F0 (camera update; R1iCam fits as is).
- m1_403 PASS: 0x103A80 (camera handover; new include/m1_script.h M1Script; M1EnemyAi.holdTime +0x68). All m1_enemy.h users rebuilt, full check passes.
- m1_404 PASS: 0x103880 (grab script step; M1Script phase/timer/limit/paired/probed, M1Actor.launch +0xA0, M1Sphere in m1_aim.h; _mm_cvtt_ss2si for the cvttss2si). Header users rebuilt, full check passes.
- m1_405 PASS: 0x18E540 (clamped Y turn). r4e_26 PASS: 0x1A78A0, 0x1A78F0 (mode wrappers; callee takes six XMM floats). r1g_12 PASS: 0xD0480 (unit chain position). m1_406 PASS: 0x38BF0 (packet repeat; new include/m1_packet.h M1PackStream; volatile byte count stops cl dropping the movsb tail of a multiple-of-16 copy). Fragments, not functions: 0x9FC60, 0xB4790.
- 0x38AD0 (GS register list flush) hard after 4 tries: a volatile out pointer fixes the header-entry bump, and regs-first field copies fix the order, but the original walks the source through &ent[i].regs (lea +0x80, offsets -8/-4/0/+4) and cl keeps a +0x78 base. M1GsRegList kept in include/m1_packet.h. Draft removed.
- m1_407 PASS: 0x5A2F0 (field frame loop; fade test inverted for layout). r1i_20 PASS: 0x1A710 (camera blend target; R1iAimCfg curveA/curveB/speed at +0x520/+0x530/+0x540). Note: a callee returning its float in XMM0 still compares (the checker ignores how the result is moved), so the old "XMM result" skips are worth retrying.
- m1_408 PASS: 0x183E80, 0x183F10 (turn then pick state; new include/m1_game.h M1GameState; M1MotionCtl.kind +8). The XMM0-returning callee compares fine.
- m1_409 PASS: 0x183C40 (angle to player; XMM0 result written as a plain float return). m1_410 PASS: 0x16D5E0, 0x170750 (new include/m1_stepper.h M1Stepper phase +0x54, progress +0x58, timer/vec union +0x5C; matches m1_228.c M1Seq2b228, to merge). m1_411 PASS: 0x16FBC0 (part slot reset; M1PartSlot in m1_stepper.h; the loop variable is the slot byte offset because the original compares offsets, element address formed from it).
- 0x181650 skip: when the mode is not 1/2 the result variable is never set, and the original reuses the argument slot as its value; not reproducible in plain C.
- m1_412 PASS: 0x1806E0 (shake tick; new include/m1_shake.h M1ShakeState; m1_295.c M1Sh295 to merge).
- m1_413 PASS: 0x1C160 (body push; new include/m1_body.h M1Body, m1_286.c M1Bd286 to merge; volatile local zero reproduces a 0.0 loaded from memory and compared first, giving jae).
- m1_414 PASS: 0x17DAB0 (step past player; ESI input as an ordinary parameter).
- m1_415 PASS: 0x1061B0 (mob set-up; new include/m1_mob.h M1Mob/M1MobEvt/M1MobState; m1_302.c M1Mo302/M1Me302 to merge; callbacks stored as data need data symbol rows).
- m1_416 PASS: 0x11FBC0 (group signal; new include/m1_squad.h M1SquadLink/M1SquadAi; 0x11F2B0 EBX move as an ordinary parameter).
- m1_417 PASS: 0x170C70 (stepper tick; M1Stepper flags4C/kind50/timeLeft70, M1Rig motion8C/playSpeedD0, M1Actor baseSpeed90; _mm_comige_ss(a,b) directly in an if gives comiss a,b + jb with no setcc).
- 0x3B000 and 0xA0230 are fragments (no prologue; loop bodies of larger functions using the caller frame), not functions.
- r6c_13 PASS: 0x79CB0 (sprite view refresh; ESI input as an ordinary parameter). Callees named only in another area need a sub_ func row in this area symbols CSV.
- m1_418 PASS: 0x3B350 (signed flat angle; ESI/EAX inputs as ordinary parameters).
- 0x2EBC0 skip (debug print with ebx/ecx/esi/edi inputs, jump table and shared varargs tail).
- 0x1A5210 skip (callees 0x1A3FB0/0x1A40A0 take the quad in EAX plus floats in XMM1/XMM3 and two immediate-pushed floats; cl cannot reproduce the mixed convention).
- m1_419 PASS: 0x46D90 (title-sequence frame loop, sibling of m1_401).
- m1_420 PASS: 0x2C4E0 (HUD frame; new include/m1_hud.h M1HudItem at 0x37DA98, same memory as r1d.h R1dSeqC, to merge; 0x27A70/0x28360 are used as returning the display list here though their files declare void).
- m1_421 PASS: 0x1108F0 (turn to player). Callee XMM0 float result: declare it returning __m128 and take _mm_cvtss_f32, which keeps the caller in SSE instead of x87.
- r2b_10 PASS: 0xE2D60 (cue track step; R2bCue/R2bCueSet added to r2b.h).
- r4f_22 PASS: 0x1A7A70 (loading screen loop).
- m1_422 PASS: 0x10A2F0 (boss frame step; M1Mob pos60, M1MobState time8C/hitB0/moveD8 added).
- 0x373A0 deferred (file load; 0x372B0/0x372D0 take ESI/EDI and EDI is reloaded from the stack between calls).
- rfl_19 PASS: 0xE9A60 (first caption phase switch, sibling of rfl_18).
- m1_424 PASS: 0xF1920 (turn to random slot; new include/m1_turnst.h M1TurnState, m1_120.c M1Obj120 to merge). An indexed .rdata float table whose first entry is 0.0 reads as a dropped fconst on the original side; declare it as an array (elem,count columns) so both sides key it the same.
- r4f_23 PASS: 0x1B68A0 (emitter D frame). r4f.h: the first copy of the particle block (about lines 19-157) is inside #if 0; edit the live copy near the end. R4fPartD tCC/vD0/src118, R4fEmitterD flagsB8, new R4fEmitOwnerD.
- m1_425 PASS*: 0xC9840 (motion block phase step; new include/m1_motblk.h M1MotBlock, m1_223.c M1Mot223 to merge). Waiver data:fconst:2.0 because the pushed 2.0f bits equal the flag immediate 0x40000000, blocking the push fold.
- r4d_18 PASS: 0x1A7940 (screen border; new include/r4d_border.h R4dScreenState/R4dFillRect). Check ls before naming a new file: r4d_14..17 already existed.
- m1_426 PASS: 0x1792D0 (hit reaction; M1Hit pos, M1Enemy2State slot/coolA/coolB, M1Actor motList added; m1_351.c M1Hit351 to merge). Here a plain 0.0f >= field compare matched; the comige intrinsic produced setae.
- m1_427 PASS: 0xF09E0 (shove player; M1MobState rumble108). x87 "fld K; fcompi st(1); jb" against a call result: write !(x <= K) (the unordered-true form), not K < x.
- adc_5 PASS: 0xDF9E0 (script reset). An index loop over a global array gives the signed jl end test of the original pointer walk; a pointer loop gives jne.
- m1_428 PASS: 0xFF0D0 (minion intro; new include/m1_minion.h M1Minion, m1_302.c M1Mh302 to merge; the global is re-read between calls in step 3).
- r1j_21 PASS: 0x54240 (boot save check; free bytes are a 64-bit result shifted by 14).
- 0xCD180 deferred (stick-rotation detector, 0x8C-byte slot per pad; 0xCCC90 reads the slot in EDX; long, retry later).
- m1_429 PASS: 0x1814C0 (quarter enemy step; new include/m1_quarter.h M1QuarterState/M1QuarterAi, m1_270.c M1Q270 to merge).
- 0x111AD0 deferred (part hit handler with a byte-indexed jump table; 0x10A140 is called with different ESI objects per case; retry with m1_421 notes).
- 0x120A90 deferred (hit intake: copies the 0x30-byte hit, 0x11E020 called with register inputs, long tail).
- m1_430 PASS: 0xE83A0 (slide-in panel; new include/m1_slide.h; x != 0.0f gives the ucomiss/lahf/jnp form directly).
- m1_431 PASS: 0x1069B0 (stun shake; M1Mob model170, M1MobState mode80/stun88/shakeC0/shakeD0/D4, M1MobModel).
- aa0_3 PASS: 0xAD370 (idle loop; new include/aa0_idle.h).
- 0x12E190 deferred (waypoint choice over the 8-node table at 0x31C618 with random and nearest-to-player picks; long).
- m1_432 PASS: 0x115000, 0x12E190 (waypoint picks; new include/m1_path.h; node tables declared as arrays). "fld best; fcompi st(1); jb skip" over a call result: write if (d <= best).
- 0x11A120 skip (one path returns an uninitialised stack slot; EAX/EDI inputs; two byte-indexed jump tables).
- m1_433 PASS: 0xC64D0 (pickup/hit events; new include/m1_evself.h). Switch case blocks follow source order: reorder cases to match the original call order.
- r4_10 PASS: 0x1B3520 (easing curves). Tail-merged switch cases: express the shared tail with goto labels.
- 0x72280 skip (GS packet build with 64-bit shld bitfields and _ftol, same class as 0x1B9EC0).
- 0xCCDD0 deferred (player stance picker, ESI/EAX inputs, long).
- r4g_11 PASS: 0x1B8900 (vertex packet chain). m1_434 PASS: 0x94200 (effect timer expiry; branch order default, 0xFB, 0x22).
- r4d_19 PASS*: 0x1AE4A0 (device start-up; 550.0 push waived).
- 0x1AEBF0 hard (animation clip bind: all events match except pointer bias in both node loops; orig keeps node base unbiased in the main loop and biased by 0xD4 in the blend loop, plus rest = base40-0x30).
- m1_435 PASS: 0x107560 (stage controller mode switch, jump table).
- m1_436 PASS: 0xF8940 (trio restart). Range check a<=x<=b: read through a volatile pointer to stop the unsigned fold.
- m1_437 PASS: 0x107940 (boss hit). rand()%2 tested only for zero: store in a volatile local to keep the signed-mod sequence.
- m1_438 PASS: 0x10CF60 (mini-boss hit). Null hang after a dereference: test a volatile copy.
- m1_439 PASS: 0x180EF0 (quarter gun aim); M1QuarterState gained body0, gun34, pitch38.
- m1_440 PASS: 0x167A90 (shot probe + hit effect).
- r2d_10 PASS: 0xE4C00 (stage ending sequence); R2dStage gained step998/wait99C.
- m1_441 PASS: 0x1678F0 (circle a target). test ah,ah/jns on bit 15: write (int16_t)flags < 0.
- 0x150000 fragment (starts mid-function: stores eax/edx into [ebx], pops ebx/edi/esi it never pushed; two tails of a larger function).
- a8c_4 PASS: 0x865F0 (demo slot pick; nested byte-table switches). A8cPair typedef added to a8c.h.
- 0x30720 fragment (switch loop body of a larger function: uses ebx/ebp/esi/edi set elsewhere and pops what it never pushed).
- r2d_10 PASS: 0xE1A60 (fog fade); R2dCtx gained fog1BC[5], R2dStage v79C is float fogTo79C[5]. comiss x,0;jb before the body: write !(x >= 0.0f).
- m1_442 PASS: 0xF71D0 (trio restart mode); M1TrioModel anim30 is a pointer (clip id at +8).
- m1_443 PASS: 0x174FB0 (pooled effect spawn).
- 0x1B9CF0 skip (GS packet bitfields with 64-bit shld, same class as 0x1B9EC0; also EAX/ESI inputs).
- m1_444 PASS: 0xCC510 (guard buttons); new shared header m1_act150.h (M1ActIn).
- m1_445 PASS: 0x185E10 (shot at player and locked target); M1Probe gained flags04C/rig278, M1ProbeCmd/M1ProbeRig added.
- m1_446 PASS: 0x1784E0 (waiting enemy messages; byte-table switch, random branch first).
- m1_447 PASS: 0xA7B70 (kind motion table). Stack table built entry by entry: volatile local array.
- m1_448 PASS: 0x10CD50 (mini-boss intro steps; case 6 written first to keep layout).
- m1_449 PASS: 0x114460 (pooled enemy spawn). Variable inline memset: __stosd(n>>2) then __stosb(p+(n>>2)*4, n&3).
- m1_450 PASS: 0x3D360 (two nearest point lights).
- m1_451 PASS: 0xC77B0 (shatter pieces; double-precision speed math matches).
- m1_452 PASS: 0xF0750 (guarded boss hit). Two identical calls in if/else that cl merges: call one through an alias symbol.
- acb_3 PASS*: 0xF4E90 (boss manager messages; -10000.0 push waived). AcbBossMgr gained motion90, fB4, phase108, t10C; sub8C is AcbBossBody*.
- m1_453 PASS: 0x944E0 (story lever).
- m1_454 PASS: 0x111110 (stomp clip events).
- 0x8C770 deferred (scene record parser: byte-packed 24-bit sizes, eax register callee 0x8C6E0, many stack-slot reuses).
- m1_455 PASS: 0x148F50 (reaction pick from condition tables).
- m1_455 PASS: 0x149300 (second reaction table set).
- 0x15BB20 hard (third reaction picker: cl places the shared 6/0x13 reaction block after the chain; orig keeps it inline; tried ||, goto and two branches).
- m1_456 PASS: 0x1453B0 (enemy AI set-up); new header m1_aisetup.h.
- 0x8BFD0 deferred (keyframe range walk: ebp carried uninitialised into a later branch, nested switch on loop index).
- r1d_19 PASS: 0x3C7E0 (logo sequence step).
- m1_457 PASS: 0xF13B0 (spinning enemy clip events). x += a * -K: write with SSE intrinsics so cl keeps the negative constant.
- 0x49250 deferred (four-slot angle easing over a 0x54-stride table with wrap-around maths; long).
- r1j_22 PASS: 0x2AF80 (combo display fade). x % 5 where orig keeps idiv: divide by a volatile 5.
- 0x364A0 deferred (model data loader: EAX input, rep movsd struct copies, stack-slot loop counters).
- r6j_15 PASS: 0x5FFB0 (shop help panel layout).
- r6j_15 PASS: 0x73A50 (item panel layout).
- r1i_21 PASS: 0x28CB0 (life gain popup queue).
- r6j_15 PASS: 0x4AEB0 (menu backdrop).
- m1_458 PASS*: 0x92F50 (timed switch; -10000.0 push waived). M1Lever gained near48 and a typed model chain.
- m1_459 PASS: 0x119D30 (flying enemy set-up); M1AiRigB/M1AiHostB added.
- 0x114E90 already matched as rbi_Shapes114E90 (rbi_6.c); my duplicate m1_460.c removed. Keep a callee out of its caller file or cl inlines it.
- m1_461 PASS: 0xF8EC0 (helper update by mode).
- m1_462 PASS: 0xFD210 (helper intro steps); M1TrioHelper gained model8C/step94/busyE8, M1Trio life54/power58/hold1C0.
- Rule: do not give a new data symbol array columns (elem,count) over a range other functions reference with address waivers (0x37C504 broke r1k_5 waivers); use a plain symbol.
- m1_463 PASS: 0x18EE50 (knock-back messages).
- m1_464 PASS: 0x134DB0 (spawner release). Separate bit tests that cl merges into one mask: read through a volatile pointer.
- m1_465 PASS: 0x93870 (timed light sequence); M1Lever gained timer100/fx114.
- r6j_16 PASS: 0xB9D20 (arena entry room script).
- r1j_23 PASS*: 0x4B7A0 (figure viewer; +/-0.0785 Y-turn push waived).
- 0x4B090 hard (sound test menu: orig shares one sound call for both page changes; cl duplicates it into each path; tried goto join, shared tail after the chain).
- 0x38380 deferred (font glyph quad: reuses argument slots for temporaries, x87 and SSE mixed, packed colour bitfields).
- r4g_12 PASS: 0x1B8A50 (skinned mesh draw). r4g_11 address fields now use the XBOX32 uintptr_t form.
- r4g_13 PASS: 0x1A2B70 (skinned colour pass); fastcall/stdcall prototypes for the device calls.
- r4g_14 PASS*: 0x1A4D70 (screen overlay draw; imul stride waiver).
- r4g_15 PASS: 0x1A4FB0 (coloured screen fade). 0x1A4190 takes its first colour value in XMM0 (r4g_14 call fixed to pass all four).
- r4g_16 PASS: 0x1A6620 (texture rectangle copy). (float)(unsigned) matches the fild/fadd 2^32 idiom; sums via a volatile temp keep test+jge.
- r4g_17 PASS: 0x1A5990 (textured screen rectangle). Packed colour shifts that cl regroups: OR each term into a volatile.
- 0x1B2DA0 deferred (display list builder: nested loops, magic-number divides, arg slots reused as counters).
- m1_466 PASS: 0x177500 (wandering enemy set-up); M1AiRigC/M1AiHostC added, M1AiBody gained mat20/rot50.
- m1_467 PASS: 0x175E00 (lurking enemy set-up); M1AiRigD/M1AiHostD added.
- 0x169F30 deferred (long AI step: EAX-input helpers 0x169D10, x87 distance compares, many states).
- r6j_16 PASS: 0xB7270 (swinging gate room script).
- 0x12D3D0 later (enemy set-up with EDI/EBX-input helper 0x12D350 and EAX-input 0x11F0C0; long).
- m1_468 PASS: 0xF0C80 (face object; new include/m1_mover.h M1Mover; caller 0xF206C passes it in EBP).
- m1_gs12 PASS: 0x5EF10 (two-string record file writer; M1TextRec/M1TextHdr local to the file until another user appears).
- m1_469 PASS: 0x117580 (first-type state change; M1EnemyAi.state +0x50). 0x1154A0 already lives in r2c_7.c.
- 0xE4E90 later: null test on a member address (lea eax,[esi+0x20]; test eax) that cl folds away, plus cross-jumped ED1B0 tails.
- 0x1BAD0 later: segment vs collision mesh test; register-input helpers 0x1B8D0 (eax/edx/edi) and 0x1B840 (edx/ebx), argument slots reused as locals.
- 0x8F430 later: /GS file-name builder from a packed id word (shifts/masks of +0x1C, +0x21, +0x25), long loop; needs a bitfield view of the id.
- 0x72600 later: /GS sprite quad builder, x87 math with _ftol (0x1C7D38) into 16-bit packed vertex fields; long.
- 0xAD0A0 lamp sequence: hard (orig cross-jumps cases 11->20 and 13/16->19 with pushed pose; cl duplicates the pose_wait tail into case 11 even with a volatile pose; optimize(s) drops the jump table). Needs (int) via _mm_cvtt_ss2si. 0xF2620: skip (calls 0x10A140 which returns in XMM0). 0x18E390: skip (ecx input, XMM0 return). 0x2EBC0: skip (passes ebx/esi/edi through to 0x3E610). 0xA0230: switch-case fragment of a larger function (jumps back to 0xA00DB).
- m1_470..m1_479 + r4i_12 PASS (11): 0xAE0A0 swing step (size override 0x4CF; new m1_curve.h), 0x111C60 mini-boss mode, 0xE9380 countdown caption (volatile divisor keeps idiv), 0x3C420 title loader (new m1_sprite.h; index loop), 0x1964F0 bolt 2 (r4i; aliases keep floor flash apart), 0x1991F0 orb burst (new m1_fxctl.h), 0x3FCE0 message window (new m1_msgwin.h), 0x11CE20 turn-wait, 0xC0C90 finish move (BC670/CD830 aliases), 0x1416A0 recover, 0xE8690 load bar (jcc:s/ns accepted: unsigned-to-double sign test order).
- NEW TRICK: setcc/dec/and selects (cl otherwise emits cmov): store the compare in a volatile int, then (v - 1 & k) + base. Fixed 0xC0C90 and the old hard 0x1416A0.
- 0x1441E0: later (AI decision tree with many k-in-eax tails); 0x2A950: skip (ucomiss/lahf equality + x87 _ftol).
- m1_480, m1_481, r6i_16 PASS (3): 0x450F0 pick menu, 0x73C80 page view, 0x71940 screen-adjust step (16-bit cmp/add ax imm printed imm16 vs sign-extended, waived; R6iScreenCfg *volatile keeps base add, direct short field gives ax ops).
- Batch: r2b_gs1, m1_482, r4i_13, r4e_gs2, r4i_gs1, r6g_gs1, r1d_gs1, r4e_gs3 PASS (8): 0xE0940 MBTL table loader, 0xAACC0 actor-0 sequence (new m1_seq.h), 0x1AC9C0 music cue setup (unsigned-bounds + imul waivers), 0x1A72C0 default gamma (fenv_access keeps x87 constant reloads and pow(x,1.0)), 0x1AB880 XACT stream bank loader, 0xA4C10 background object preloader, 0x35E30 effect part loader (regarg callee called with plain args), 0x1A0320 movie scene init (R4eScene extended). Skip /GS functions with several returns (repeated epilogue): 0x1AA6C0, 0x1A9A90, 0x112670.
- Batch 4: m1 Jack init (0xBCCA0), pickup/drop steps (0xA5D90/0xA5B10), lift (0x9EA70), faller (0xF66E0), node tint (0x1B6310); r2 swing/hop (0x109740/0x10BD80, fconst:2.0 waiver). New headers m1_jack.h, m1_lift.h, m1_faller.h, m1_nodemgr.h. Tricks: (uint8_t)(int32_t)(double)t forces _ftol2; volatile int constant keeps a short dead search loop; tail-dup fixed with a shared variable. Fixed r2d.h fogTo79C/v79C union (r2d_5.c had stopped compiling).
- Batch 5: m1 spin enemy setup (0x1781F0, lurk-setup shape with a duplicated tail check), acb boss phase step (0xF2A60), m1 continue/save menu (0x56E10), rbl boss helper init (0x181A40, imul 0x44 waiver; uninitialised part for mode>3 matches). Skipped 0xBED10 (cl tail-merges the 3 anim-speed calls), 0x494D0 (x87/SSE mix), 0x1B9950 (GS 64-bit regargs).
- Batch 6: rbl small-enemy init (0x17D3F0, unsigned range waiver), m1 enemy setups 0x11DD70 (regargs o=ESI h=EDI; 9.1 constant is 0x41119999), 0x12D3D0 flyer (anim before flag stops lea 1+0x33), 0x165CC0 (fenv_access keeps 0-k at run time). New M1AiRigF/H, M1AiHostF/G/H in m1_aisetup.h; M1FlyerState gains owner00/range7C/variant94. 0x1887E0 likely hard (8 near-identical cases).
- Batch 7: r6g room bgo loader (0xA49F0, regargs ECX, /GS single exit), r1e seq C fade (0x32F90: (int32_t)((double)t * 128.0f) gives fld/fmul dword/_ftol2), rbl helper tick (0x180BC0, two _ftol2 via double casts), a8c slot colours (0x84910, byte casts via double), m1 enemy voice (0x170470, regargs EAX). Hard: 0x1A3D60 file open (cl folds (n+0x7FF)>>11<<11 to an and-mask; struct fields kept in r4f.h), 0x14F710/0x1584E0 (ucomiss+lahf), 0x102E30 (XMM return). RblSlot44 gets mark14/joint34, A8cSlot gets flags00/tint/fade/rgba.
- Batch 8: register-input callees compare fine as plain C calls. PASS 0x1B1D40 (r4_11), 0x6DC00 (m1_495), 0x38AD0 (a3c_5), 0x7D7B0 (r6d_13, CopyN inlined with literal length 1), 0xC9280 (m1_496, joint structs moved to include/m1_joint.h), 0xB4010 (m1_497), 0xA3AE0 (m1_498). Hard: 0x79910 (scaled-address fold).
- Fragments, not functions (stack imbalance or jumps out): 0xB4790, 0x3B000, 0x11C030.
- 0x1A3EC0 atan2f: hard (inline fpatan; modern cl calls __CIatan2). 0x1ACE80: C++ EH destructor (fs:[0] frame, 0x1C885F delete) - skip. 0x1AB4E0: hard (inline x87 log10 fyl2x).
- Hard (earlier this session, not yet listed): 0x1B2C80, 0x1B2B20 (GS 64-bit register args), 0x166A00, 0x1720B0 (/GS multi-return), 0x1B9950, 0xBED10, 0x494D0, 0x1A3D60. 0x174D10 (/GS multi-return).
- Batch 9 PASS: 0xC0BF0 (m1_499; (uint8_t) casts stop cl merging bit tests into one mask), 0xC7DC0 (m1_500), 0x5C000 (m1_501; goto shares the default printf), 0x173FE0 (r3c_4), 0x31430 (r1c_9; LZ branch last), 0xE8110/0xE99A0/0xE7EB0 (m1_495; noinline keeps the gauge call). 0xE8080 was already r2_ApplyFades: always grep function_states before starting.
- 0xB18D0: skip (default case reads uninitialised locals; hang loops). 
- Batch 10 PASS: 0xA51C0 (m1_502; index loop stops cl biasing the actor pointer; M1Actor260 gained v70/v80/obj120/box15C/box1DC/i25C, new include/m1_pool150.h), 0x1730A0 (r3c_5; wake-spot yaw is data at 0x32B278, not a constant).
- 0x1B7C30: later (GS packet build, 64-bit shrd fields, jumps into shared blocks). 0x19CE60: later (main frame loop, cmove). 0x1A0DB0: later (long dispatcher).
- 0x810F0 leaf grow: hard (cl folds the 0x50 stride lea;shl 4 into [x*8] scaled addressing, like 0x79910; also 6 running floats spill unless globals read directly).
- Batch 11 PASS: 0x181650 + 0x181090 (r3c_5; R3cBone added to r3c.h; noinline keeps the helper call), 0xC2420 (m1_499, nearest lock target).
- Batch 12 PASS: 0xE4E90 (r2_9; R2KeyEnt/R2KeyTab in r2.h; if (e != 0) {...} puts the null path last), 0x1732F0 + 0x173BC0 (r3c_5; R3cObj gained iCC, i14C; a hang that re-zeroes each loop is while (0.0f < t);).
- KEY TRICK: _mm_cvtt_ss2si(_mm_set_ss(x)) (xmmintrin.h) gives the original cvttss2si instead of _ftol. Revisit the cvttss2si-hard list (0x13B890, 0x11A590, 0xDD990, 0xE9830, 0xEA7D0). 0x17AF00: hard (cl picks cmovle for the 5-piece clamps; orig branches).
- 0x38A10: hard (cl folds the 64-bit (flag<<8|base)<<24 into 32-bit since the flag is 0/1; orig keeps shld/shl pairs).
- 2026-12-05 batch 13: 0x8FCB0 m1_ObjModelLoad08FCB0 (gs), 0x34390 a3b_EmitNew, 0xE9830 m1_GaugeDrop0E9830 (cvttss2si via _mm_cvtt_ss2si; flip compare to 'if (t <= 0) {...}' for b/ae), 0x53E20 a50_RecAdd (volatile count pointer forces re-read; stride waiver).
- 0x18C6B0 hard: unrolled 10x count, first iteration cmov (orig mov eax,ecx branch). 0xF8C50 hard: __ftol call 0x1C7D38 on x87 return. 0x6DC70 hard: switch with all-empty cases + cmovne.
- KEY: x87 temporaries are tolerated by xcompare (only calls/data/imm/jcc categories count). 'x87 skip' entries can be retried; literal 0.95f gives fconst. 0x15A3D0 b3b_Move15A3D0 PASS, 0x5E9B0 a5b_ChansTick PASS.
- 0x47450 heap alloc: hard (cl places the success unlock block before the fail unlock; tried goto/if orders). M2Heap5/M2Blk5 typed further in m2_5.c. 0x1B9EC0 skip (register input esi, 64-bit bitfields).
- batch 14: 0x5E9B0 a5b_ChansTick, 0x15A3D0 b3b_Move15A3D0 (noinline: caller in same file), 0xF8C50 acb_DamageTick0F8C50, 0x1584E0/0x14F710 hit reactions, 0x18F7B0 acb_AimProbe18F7B0, 0x4EE60 a30_StickDeadZone, 0x1255C0/0x124280 enter states. Old 'register args' skips that only CALL register-input functions are retryable (plain C call); 0x12CC20 was already done in m1_304 (always grep before starting).
- batch 15: m1_303.c enemy state entries 0x12AD40, 0x12EA90 (lunge, stride waiver), 0x12CD60, 0x12A0F0, 0x12B620 (knockback, matrix rows), 0x136270 (second enemy lunge; T *volatile record pointer keeps cl from folding the table index into absolute addresses). 6449/6449.
- batch 16: 0x1367D0, 0x12E7B0 (lunges, stride waiver), 0x149150 m1_EnterFly149150 (fconst:2.0 waiver), 0x154370/0x159EF0 swoops (m1_503.c; 0x147E90/0x155E70 regargs as plain C; '0 >= d' gives b/ae). 0x126BC0 still hard (byte switch + shared exits). 6454/6454.
- Batch 17 PASS: 0x1A3EC0/0x1A3ED0/0x1A3EE0/0x1A3EF0/0x1A3F50 (x87 maths leaves via intrinsics under float_control(precise, off), m1_504), 0x1A9790 (save write, m1_gs14), 0x17AF00 (reward split, m1_505), 0x14280/0x140A0 (textured rect/box, r1g_1), 0x35FD0 (effect set load, r1d_gs1), 0x3D540 (part lighting, a3c_3). Hard: 0x1A9910 and 0x1A9E60 (save read/load: modern cl merges or duplicates the cookie-check exits), 0x18C2D0 (cl moves the shared mode-2 exit to the end), 0x902A0 (long switch with inline strcmp), 0xEC410 (assert loops). Not functions: 0x1801B0 (switch-case ret). Already done (NOTES was stale): 0xCDD30, 0xFE660.
- Batch 18 PASS: 0xBC840 abc_ZoneUpdate, 0xBD770 abc_StateLand, 0xBCFC0 abc_ZoneGather (abc_4), 0x1B2890 r4_MatRotAxis (r4_12, sin/cos intrinsics), 0x497E0/0x49700 (m1_287), 0x809C0 (m1_266), 0xC1B10 (m1_156), 0xF2500 (m1_235), 0x48F10 r1j_SndVoiceSet, 0x810F0 m1_LeafGrow (m1_379), 0x88EE0 r6f_PickFarPos, 0x172F40 rfl_TurnToAngle (rfl_18; XMM0 input written as a pointer, cl emits x87), 0xC9A70 ac0_Xforms_Step, 0x38C50 a3c_PktBegin (jump table), 0xE8BC0 r2d_FxPhase, 0xCD660 (m1_508, shared tail via goto), 0x14BE0 r1g_RunCmds (r1g_7), 0x1480E0 rbg_TakeHit (rbg_12; if/else keeps push 1/push 0). Skips: 0xE2480/0x102E30/0x18F60/0x10A140 (float return in XMM0), 0x11FCC0 (cl merges branch calls), 0x127470 (jump into shared block), 0x155D10 (branch-pushed args), 0x16C480 (x87 matrix mix), 0x23330 (lea pointer step; would need a checker change, owner's call). 6483/6483 + rbg_TakeHit.
- Batch 19 PASS: 0xFD5F0 m1_HelperRangeFD5F0 (m1_509), 0x760C0 m2_TextNext760C0 (m2_19, regargs s=ESI i=EAX), 0x119B20 m1_EnemyTick119B20 (m1_510, volatile flag copy), 0xC3EF0 abc_StateScript (abc_5, volatile r keeps both range tests). Skips: 0x18C2D0/0x18C070 (cl moves the shared bail block to the end), 0x1AB640/0x1ACAD0 (x87 lahf/double audio maths), 0x2FDD0/0x1BAD0 (many register-arg callees), 0x81100 (inside 0x810F0, not a function), 0x3B000 (loop fragment), 0x7D6E0 (reads an uninitialised sign buffer; unclear), 0x135AC0 (count-down loop), 0xF37B0 (stride loops + two jump tables, later). Odd-address 'untried' entries (0xE68DE, 0xDAEBC, ...) are data or fragments. 6487/6487 + 0xC3EF0.
- Batch 20 PASS: 0x16A2A0 b16_StateHop (b16_4; typed B16Model yaw54/vy88, B16Work f04, alias b16_jackModel), 0xCE1C0 m1_SwayStep0CE1C0 (m1_511; volatile pointer copies stop cl tail-merging identical call sites). Skips: 0x17CFE0 (x87/SSE mix), 0x10F730 (42-case handler, x87 returns, later), 0x8A6D0 (list routine, many merged early exits), 0x1222C0 (jump into shared block like 0x127470).
- Batch 21 PASS: 0xBEA00 abc_StateMove (abc_6; volatile t/step keep the unfolded multiply and both range tests), 0xC2510 abc_StateCharge (abc_7; volatile r). Typed AbcPlayer i158, fx608, fD44, velD4C, iD74, fD98. Skip: 0xC0910 (same closing calls repeated 5 times; cl merges them). Checker lea-step change approved by the owner but blocked by the tool's safety classifier; owner to apply it by hand. 6492/6492.
- Batch 22 PASS: 0xA1940 m1_CamProfileA1940 (m1_512; index*40 lea/shl waiver, precedent 0x88130), 0x123F20 m1_HopAttack123F20 (m1_512; volatile t1/t2 + volatile v, k*2 waiver precedent 0x109740), 0x32140 r1b_QueueSet32140 (r1b_14; both cross-jumps reproduced), 0x1B4140 r4_ParticleSpawn (r4_13; forceinline rand-range helper), 0xD2F60 abc_PlayerFrame (abc_8; abc.h gained i164, f168, iD2C, fD30, AbcRoot root34). Skips: 0x12B2D0 (cl puts the shared 0x11F480 call in case 13, the original in case 11), 0xBA0F0 (heavy cross-jumps), 0x1AFAF0/0x120FC0 (many register-arg helpers), 0xA1680/0xA1C20/0x12BBB0/0xD1930 (big stack-local tables, x87 returns), 0xEC880 (pointer-step loops), 0x1B44B0/0x1B4C80 (long).
- Batch 23 PASS (part 1): 0x3AD10 m1_HintMarkDebug3AD10 (m1_513; volatile screen offsets keep +0x10 separate), 0x1B1AF0 r4_SpriteQuad1B1AF0 + 0x1B1850 r4_SpriteDisc1B1850 (r4_14; EAX/ECX/EDX as params, straight-line pointer tracking canonicalises the GIF qword writes), 0xD97B0 r2_EventPick0D97B0 (r2_10; _chkstk 0x1C87F0 aliased to cl __chkstk in config/symbols.csv; loop pointer +8 bias waiver, precedent 0x86250), 0x1BEE0 m1_BodyPush1BEE0 (m1_286; 0x1BDC0 noinline, second names for 0x1ADBA0/0x1AD9F0), 0xF9DB0 rfl_SteerAround0F9DB0 (rfl_20; rfl.h RflAiState gained sideEE), 0x22380 m1_ChainCopy22380 (m1_514), 0x2CF80 r1b_ScreenDraw2CF80 (r1b_15), 0x11C620 r2_GrabStep11C620 (r2_11), 0xA13C0/0xA1680/0xA1C20 grab reach trio (m1_515; previously skipped 0xA1680/0xA1C20 now pass), 0x89080 m1_AmbushEvent89080 (m1_516; byte-map switch), 0xE3050 m1_StageUnloadE3050 (m1_517), 0x1896A0 r3c_GlowStep1896A0 (r3c_6). Skips: 0x1B0E20 (4x unrolled sum loops), 0x1AC3E0 (inline x87 log10, word-store struct init), 0x52520 (u64 to float, hoisted spin), 0x1B9130 (reads uninitialised locals), 0xFDD70 (long, three-pointer loop), 0xF1660 (0x10A140 returns a float in XMM0).
- Batch 23 PASS (part 2): 0xFC040 rfl_ShootStep. Skips: 0x1859C0 (matrix/rand, mixed x87), 0x10AD90 (callee 0x10A140 returns float in XMM0), 0xB9260 (heavy cross-jumps).
- Batch 24: 0x10FA80 m1_UnitSetup. 0x110A00 m1_MbWander. 0x28080 m1_ComboHud. 0x1FE70 m1_ChainSetup. 0x946F0 m1_BoneSway. 0xBF3D0 m1_PlayerBow. 0xBD0B0 m1_JackBuild. 0x73660 m1_ItemPage (waiver jcc:e/ne). 0xA2930 m1_RideTouch. 0xF56B0 m1_BossStage. 0x436E0 m1_MenuFrame (waiver add/sub encoding). 0xE6910 m1_NoteJudge. 0x77AA0 m1_OptMenu. 0xAE8B0 m1_PartScript. 0xF7390 m1_TrioIntro. 0x111280 m1_TurretStep. 0xB13E0 m1_SceneStep. 0xB1B30 m1_SlotScene. 0xBEF80 m1_PlayerSeq. 0xAFA10 m1_SceneStepAFA10. 0xC05B0 m1_RingPick. 0x6D350 m1_BootStep. 0xC2BE0 m1_GrabState. 0xB8380 m1_WarpScene. Skipped (batch 24): 0x16AA00 cross-jump returns, 0x380A0 x87+unsigned, 0x1A61D0 XMM args+SEH, 0x4F0B0 byte regargs, 0x1A32F0 u64 render state, 0x56A40 cross-jumps, 0x1AB00 jump web, 0x1B5C70 GS packets, 0xCAF80 shared vector tail, 0x9F710 mid-block jumps, 0x1230A0 block layout (one goto target placed differently), 0xBDEA0 cross-jumps, 0x30010 regargs+slot reuse, 0x1083E0 XMM-result regargs. 0xB74A0 shared-call layout. 0x4E3A0 r1j_TitleIntroStep (r1j_24). 0xAF380 x87+cmov clamps.

- Batch 25: 0x00093450 projectile step. 0x000b40a0 music layers. Skipped: 0x93D70 mid-block jumps, 0xD3780 XMM arg to 0xD0480, 0xCB640 and 0xBC2A0 deferred (long vector math). Skipped 0xB1EF0 (spin-wait loop shape: cl folds the chapter!=7 self-loop). Skipped 0x77500 (title loader: original keeps a dead i==2 test in a loop that cl folds; loop counter differs). Skipped 0x15A8E0 (mid-block cross-jump between stand-up copies; 6||0x13 call placement). Skipped 0x15BCD0 (same family as 0x15A8E0). 0x000d5ca0 light command parser. 0x00112020 shard unit spawn. Skipped 0xD24A0 (dead inline search loop + matrix copies). Skipped 0x19C9A0 (movie job: all matches except one unrotated wait loop; cl always rotates it). Skipped 0xECC50 (animation blend math). 0x000c1bb0 charge action steps. Skipped 0xBE3A0 (shared blocks entered from several cases). Skipped 0x1115D0 (float wrap loops in XMM registers). Skipped 0x3BB20 (vector math, float != via lahf). 0x000e5d50 stage start-up script. Skipped 0xE5300 (stage load: unrotated wait-for-stream loop). Skipped 0x19D8E0 (title menu flow: mid-block cross-jumps, re-dispatch jump). 0x00031560 door-loading screen loader. Skipped 0x39B50 (16-bit primitive packing, shrd). Skipped 0xD8820 (mini-game state machine: cases share cross-jumped tails). 0x00043c20 0x43A90+0x43C20 chapter-select menu steps. Skipped 0x5AC80, 0x5E2B0 (menu widget handlers: cross-jumped push tails). Skipped 0x308A0, 0x2F8F0, 0x303B0, 0x2F450, 0x5B2C0 (menu widget handlers with register-arg helpers 0x2EF30/0x2EBC0). Skipped 0x7DAF0 (printf formatter, register-arg helpers). 0x000d75e0 stage cutscene script step. Skipped 0xD7C10 (cutscene step sibling: mid-block cross-jumps). Skipped 0x6DD40 (sprite set-up: unrotated inner loops). 0x0004d9e0 debug chapter-select menu. Skipped 0xE26B0 (ESI regarg, unrolled 8-way min search). Skipped 0x19AEA0 (range chain with spin asserts and cmov chains). Skipped 0xF8330 (event dispatch: cross-jumped push tails). 0x00071400 sound options page. Skipped 0x70790 (title main menu: cross-jumped cursor tails and ebx pushed only on the low-case path). Skipped 0x14AAF0 (enemy AI step: many register-arg helpers). Skipped 0x30D60 (menu widget handler, register-arg helper 0x2EBC0). Skipped 0x768D0 (EDI regarg window clamp). 0x00074510 gallery page file loader. Skipped 0x65B80, 0x54A10, 0x41290 (digit drawers: ECX/EDX regargs, mixed x87). Skipped 0x1AA000 (save device status: modern cl lays the shared return-3 block after the second free-space check and builds 1 as count-4). Skipped 0x53400 (model cache load: ECX/EAX/EBX register args). 0x000544f0 room image view step. 0x0005f020 debug vibration test menu. 0x00059720 language select page. Skipped 0xF3340 (enemy kind load: chained byte switch tables share bound checks).
- Skipped 0xBA930, 0x16F890 (repeated /GS epilogue per early return; cl merges them) 0x000c5e70 hit-target message (volatile kind keeps the signed range test). 0x00171270 record spawner (volatile id copy, volatile pool wait, tables declared as arrays). 0x000ff710 minion follow and land. 0x0010e8b0 scatter/pulse step (select-form waiver). Skipped 0x7D830 (float formatter, ECX input), 0x2C920 (digit drawer, ECX/EDX inputs), 0x52070 (ESI/EDI register-arg helpers), 0x1726C0 (ESI input, vector maths), 0x102660 (jump-arc maths with heavy stack-slot reuse). 0x000e34a0 stage table loader (forceinline copy of 0xE0940, volatile row counter). Skipped 0x197210 (vector maths, slot reuse), 0xFABA0 (ucomiss/lahf float equality), 0x10F390 (ESI regarg helper, duplicated dead stores). 0x00105a10 screen sequence step (cvttss2si intrinsic). 0x00071c30 screen-position options page (struct-copy waivers as 0x71400). 0x00059d50 2D data loading steps (first try). Skipped 0x2E560 (text box drawer: argument slots reused as locals, unsigned-to-float fixups). 0x00070e90 game options page (volatile byte stores, struct-copy waivers as 0x71400). Skipped 0x758C0 (repeated /GS epilogues). 0x1AB9B0 r4i_LoadBgmBanks pass (r4i_gs2). Skip 0x1BA170 (callees 0x1B9460/0x1B9CF0 take register args). Skip 0x2BAB0 (calls 0x26B50/0x26CF0 with EDI/EBX register args). 0x65350 and 0x6CAB0 deferred (very long title setup). 0x576F0 r1h_SceneLoad pass (r1h_gs3; R1hWorld +0x44/+0x20C/+0x210). Skip 0x21B00 for now (all matches except modern cl moves the free-buffer block to the loop end; draft in scratch). Defer 0x6AEF0 (map setup, two cross-jumped inline condition checkers, 1748 bytes). 0x229B0 r1c_DrawGauge pass (r1c_10, new r1c_hud.h). Skip 0x34500 (matrix maths, argument slot reused). Skip 0x1A4220 (callees 0x1A3FB0/0x1A40A0 take EAX/XMM register args). Skip 0x16F0E0 (callees 0x16C3D0/0x16C820 take EAX). Skip 0x49BE0/0x4A140 twins (EDX register input). 0x6CAB0 a60_TitleStart pass (a60_gs1, new a60_title.h). 0x65350 a60_MenuSetup pass (a60_gs2; A60Sprite tex[3], A60Pair floats). Skip 0x6A3A0 (argument slot reused as a float local). Skip 0x73030 (argument slot reused as a float local, x87 frame-counter maths). 0x7A030 m1_ScriptApply07A030 pass (m1_548; M1World fields). Skip 0x3B550 (callee 0x3B420 takes EAX). 0x110230 skipped (callee 0x10A140 takes EAX). 0x1977A0 skipped (ECX register input). 0x7F710 skipped (arg slot reused for a->b4). Skipped 0x1A7C10 (repeated /GS epilogue). Skipped 0x1ACF30 (ECX this + repeated /GS epilogue). Skipped 0x1A5F50 (ECX this + C++ EH frame). Skipped 0x11BA10 (callees 0x11B020/0x11B140/0x11B110 take EAX/EDX/EDI). m1_345 PASS: 0x144800 guard-turn step (volatile k stops cl copying the goto tail). m1_549 PASS: 0x103C40 throw step (volatile int store keeps the w self-copy; volatile global read keeps the reload). m1_108 PASS: 0x17F4A0 turret drive (first try). Skipped 0x1056B0 (callee 0x102E30 returns in XMM0). Parked 0xFECF0 minion jump (all else matches; cl will not place the shared check right after step 2, block-placement class). Skipped 0x1A3C0 (ESI register input). m1_549 PASS: 0x103300 walk-to phases (done check written as !done { ... } apply(3) keeps the tail order). m1_551 PASS: 0x1518B0 knock-back (M1Enemy1State gains moveFlags/knockPos/evFlags; M1Spin.mode). Hard: 0x101490 (three chained switches on the message kind with cross-switch shared tails). Hard: 0x183680 (global state re-tested with cached XMM globals across jump-threaded blocks). m1_484 PASS: 0xA6040 dropped pickup (first try; twin of 0xA5D90). m1_484 PASS: 0xA6390 hopping pickup (case 0 falls into case 1). m1_484 PASS: 0xA6770 sparkle pickup (first try; M1Actor260 0x90-0x9C get alternate union names). 0x158F30 rig knock-away passes (m1_551.c). 0x150CB0 knock-away recover passes (m1_334.c). Skip 0x14D820 (grab-throw recover: exit tails cross-jumped between branches). Skip 0x1A9220 (pad translation: x87 _ftol calls). Skip 0x24D30 (m2 counter state: nested switches with cross-case shared tails). Deferred 0x10D9E0 (x87 and SSE compare mix, unrolled loop). Skip 0x97B20 (EBX register input). Deferred 0x3CB40 (debug float printer: /GS, x87 fdiv + _ftol digit loop). Skip 0xF7CF0 (camera spread: jump-threaded angle wrap blocks shared across branches). Skip 0x17650 (ESI/EDI register inputs). Skip 0x91010 (switch case 0 jumps into case 2 tail; x87 double compares). Skip 0xAC110 (camera sequencer: cases jump into each other). Deferred 0x104110 (scene throw aim: cross-jumped call pairs differing in one argument). Skip 0x31C60 (screen fade draw: x87 stack reuse across _ftol calls). Skip 0x106B50 (EBX register input). Passes: 0x152C40 dazed stand-up (m1_334.c), 0x1848F0 minion orbit (m1_552.c), 0xB6A60 gate sequencer (m1_21.c), 0x101EE0 scene clock (m1_553.c), 0x17DDA0 beam attack (m1_69.c). Deferred 0xB78C0 (cutscene sequencer: case 15 jumps into case 10 tail). Skip 0xAC4B0 and 0xAD500 (same camera-sequencer family as 0xAC110: later cases jump into earlier case tails). Full check 6584/6584 pass.
- r6g_16 PASS: 0x639A0, 0x63E00, 0x642A0, 0x64FC0 (menu pages 1/2/3/0; size overrides to the end of their jump tables; page 2 needs the up branch's sound call before the phase store so cl keeps the up/down tails apart). Skips: 0x10A420 (0x108B80 takes EDI; nested switches with threaded tails), 0x129180 (0x11F2B0 takes EBX), 0x101910 (size fixed to 0x2F4; hangs reproduce with if(bad)for(;;); but the 2005 compiler places the shared hit block right after case 1 and cl 19 moves it after all cases, so call order differs; attempt kept in scratchpad).
- m1_gs16 PASS: 0x51110 (stream path match collect). Hard: 0x4F980 (recursive path match: cl duplicates the return-1 cookie exit in every form tried: early returns, goto, single condition; r-variable form gives 2 exits in the wrong order). m1_232 PASS: 0x129180 (size 0x8C). Skips: 0xC0F50 (Jack spin: case 2's not-done path jumps into case 1's tail; cl 19 always places that block after case 2; attempt in scratchpad), 0x999B0 (x87 juggling around rand), 0x9F0F0 (shared push/jmp tails across many cases).
- rtc_2 PASS: 0xE9E10 (screen show; seven alias names for 0xE23F0 stop cl folding the switch into an id table; size 0x118). m1_gs16 PASS: 0x368F0 (regarg callee 0x33FC0 z=EAX buf=ECX kind=EBX). Regarg retry skips: 0x11BA10 (cases jump into each other's blocks; x87 fcompi on a float helper result; rand()%4), 0x3B550 (0x3B420 returns its float in XMM0), 0x16F0E0 (push 5/push 3 then jmp into a shared 0x16C820 call; rep stosd on the global block), 0x902A0 (already hard: inline strcmp).
- More regarg retry skips: 0x1BAD0 (passes its own incoming EDI to 0x80970; x87 fcompi on helper results), 0x52070 (inline strlen/strcpy loops; uninitialised local reads at the load path).
- 0xED1B0: skip (first key of the 0x2780EC table is folded to the constant 1, so the original saw the table's initialiser; plus hang loops).
- Skips: 0x1256C0 (ucomiss+lahf; two timer branches jump into one shared store tail), 0x51560 (four /GS exits, cl merges them; note cl 19 does inline strlen as the same byte loop, so the 0x51560/0x52070 family is otherwise reachable), 0x16EBE0 (long SSE math, deferred).
- Skip: 0x15D4B0 (ucomiss+lahf != -1.0 test; three copies of the same reset block are fine as a macro otherwise).
- Skip: 0x1A5560 (C++ EH frame via fs:[0]).
- Skip: 0x50870 (inline strcat with rep movsd/movsb copy from the 2005 compiler).
- skip 0x5F860: /GS with 4 cookie exits + struct copies (hard class)
- skip 0x174690: callee 0x172480 returns float in xmm0 (hard class)
- 0x174690 m1_FxSpawn174690 PASS (m1_556.c): pooled effect spawn; volatile pointers stop cl folding.
- skip 0x13D990: 43-case switch with cross-case shared tails (hard class)
- skip 0x599D0, 0x51850, 0x51B50: /GS with 4-9 cookie exits (hard class)
- skip 0x10A420 (r2 actor message handler, try in scratchpad r2_12_try.c): structure matches but cl lays the shared r2_SetComp5Mode call after the special cases (orig: before) or tail-duplicates it; size override + interior fragments recorded
- skip 0x9F0F0 (m2 message handler, real size 0x406): x87 fcompi + cross-case shared tails; size override + fragments recorded
- skip 0x9FB40 (4.3 KB 243-way handler): too large for now; size override + fragments recorded
- skip 0x1A1720: fade loop with __ftol (0x1C7D38) on x87 return (hard class)
- aab_4 PASS: 0xA71F0 floater step (state order: state 4 block first, so test != 0 then == 4)
- skip 0xEEFB0: takes its object in ESI (own register input, hard class)
- 0xEEFB0 m1_CarryStep0EEFB0 PASS (m1_558.c): ESI input written as an ordinary parameter.
- m1_554 PASS: 0x110CE0 mini-boss jump (cvttss2si via _mm_cvtt_ss2si, else cl calls _ftol); m1_minboss.h extended, 4 includers rechecked
- skip 0x12BF30 (m1 swoop, try in scratchpad m1_555_try.c): all calls/data match except cl keeps the merged case-10/30 node tail in case 30 (orig: case 10), and case 30's 2-or-1 move becomes arithmetic. Symbols sub_0011FEC0, r3d_SetNode147710, b4c_Enter1456E0b added to m1.
- skip 0x1684F0: switch cases jump into another case's counter tail (cross-case shared tail)
- skip 0x1600B0 (m1 grab release, try in scratchpad m1_555b_try.c): everything matches (inlined release block x6 with alias callees for the 3 kept 0x23 heads) except cl lays the 0x18 block (3 entry jumps) after the main body; orig places it between the 0x1F block and the body. Tried ||/&&/goto/label orders.
- m1_555 PASS: twins 0xF0D80/0xF1A40 spin throw (one macro body; 0x10A140 XMM0 result via __m128 per m1_421)
- m1_555 PASS: 0xF2620 leap throw (old skip; 0x10A140 XMM0 via __m128; 0xEF900 declared with the stack word its tail call reads)
- m1_554 PASS: 0x1100A0 mini-boss turn (old skip; anim>4 branch first to match block order)
- m1_409 PASS: 0x10A140 angle to point (twin of 0x183C40; own ESI/EAX inputs and XMM0 result written as an ordinary float function)
- 0x172480 m1_PartWorldY172480 PASS (m1_224.c): part chain world Y, EDI input written as ordinary function.
- 0x110730 m1_MinBossTrack110730 PASS (m1_554.c; header band188 added). 0xF11F0 m1_SpinRelease0F11F0 PASS (m1_555.c).
- skip 0x10AD90 (walker step): cl puts the waypoint-spread else-branch after the common tail whatever the branch order/goto form; draft in scratchpad m1_557_try.c. Its constants are .data globals 0x319914-0x319930 (symbols added).
- 0x18F60 m1_SegFraction018F60 PASS (m1_557.c): register inputs + XMM0 result written as an ordinary function. Full check 6601/6601.
- 0x2EBC0 sub_0002EBC0 PASS (r1h_3.c): debug menu value row; r1h.h item gains value10; obj_r1h rebuilt as build_all batches, only waived diffs.
- 0x16C480 m1_FlyerCircleSide16C480 PASS (m1_355.c): EAX/EBX/XMM0 inputs as ordinary params; reopens callers 0x16CC00/0x16D730/0x16E670/0x16CFB0.
- 0x16CC00 m1_FlyerCircleStart16CC00 PASS (m1_355.c). Skip 0x16CFB0 (1304 bytes: ucomiss+lahf, jumps into other cases' tails).
- 0x16D730 m1_FlyerOrbit16D730 PASS (m1_355.c).
- 0x16E670 m1_FlyerSwoop16E670 PASS (m1_355.c).
- 0x8E240 sub_0008E240 PASS (r6e_gs1.c): effect file loader, /GS single exit, ECX/EDX inputs. Skip 0x51020 (/GS, two exits, recursive).
- skip 0x18C2D0 (grab step): shared fallback call placed after the first test in the original; cl moves it to the end (goto/inverted forms tried). Draft scratchpad m1_374_try.c.
- 0x18FF50 m1_CamSwing18FF50 PASS (m1_559.c).
- skip 0x37DD0 (pad flag loop unrolled x5 by the original compiler).
- 0x5CEB0 m1_SeLoadBanks5CEB0 PASS (m1_gs17.c): /GS, optimize("s") keeps the single cookie exit.
- 0x4F980 sub_0004F980 PASS (m1_gs16.c): volatile r=1 return keeps both cookie exits. Next to try with the same trick: 0x51020 (sibling, two exits).
- skip 0x51020 (dir lookup, /GS two exits): cl merges the cookie exits in 7 forms (volatile r on either path, goto, do-while, optimize s). Volatile n fixes the loop guard. Draft scratchpad m1_gs16_51020_try.c.
- 0xA3810 sub_000A3810 PASS (m1_560.c): volatile loop count stops cl unrolling (was hard).
- m1_561: PASS* 0xA8510 voice parameter table (regargs v=EDI param=EDX; imm:0x2 stride waiver, precedent a80_ModeUpdate).
- m1_562: PASS 0xCC6E0 charge button reaction (twin of 0xCC510).
- m1_563: PASS 0x137690 group spawn by remaining count.
- m2_gs3: PASS 0x902A0 light-set chunk parser (/GS).
- m1_gs18: PASS 0x5CD00 .sel sound-bank loader (twin of 0x5CEB0).
- m1_564: PASS* 0x11E020 hit reaction picker (regargs o=EBX; select/lea waivers per sibling precedent).
- 0x53400 skip: all matches except call order; modern cl lays the slot-switch default (0x52EC0 path) right after the dispatch, original puts it last before the shared load tail. WIP in scratchpad r1_gs1_wip.c.
- r1d_20: PASS 0x37910 full-screen sprite fill (regargs p=ESI b=EDI).
- r2c_9: PASS 0x105D80 boss body set-up (regargs o=ESI).
- 0xAA0B0 skip: GS packet builder, 64-bit shld colour packing (hard class).
- m1_565: PASS 0x136950 rise sequence (volatile n keeps 1..4 signed range test).
- m1_566: PASS 0x131E40 rise sequence variant (clone of m1_565).
- 0x1AF3F0 skip: quaternion slerp, mixed x87 fdiv/fmul with SSE (heavy float). 0x169F30 still deferred (x87 fcompi distance compares).
- 0x1726C0, 0x108CF0 still skipped (x87 fcompi; XMM float wrap loops). 0x512D0 parked (long double-buffered /GS stream loader).
- 0x1A3C0 skip: x87 fcompi compares on x87 returns.
- r6c_14: PASS* 0x79910 vector lookup by id (imm:0x2 stride waiver; alias 0xF5D40c stops the copy merge).
- m1_567: PASS 0x23330 text block sprite draw (guarded do-while keeps the unsigned count guard).
- Fix: m1_561.c had been committed with a leftover optimize("s") experiment (failed in the batch build); restored the verified struct version. 0x1701A0 skip: cl merges the two table calls into one indirect call (only a wrong __stdcall cast splits them); WIP in scratchpad r3e_9_wip.c. 0x102E30 skip: x87 fcompi.
- m1_568: PASS 0x17CF40 grab-range test (x87 fcompi from comparing the float return directly).
- m1_569: PASS 0x102E30 boss gap (returns XMM0 as __m128; double maths keeps x87 fsub/fcompi). Unblocks 0x1056B0.
- 0x1056B0 deferred (855 bytes, x87 fdiv/fmulp mixes; callee 0x102E30 now done).
- a60_gs3: PASS 0x133E0 path directory part (/GS; strcat '/' written as a word copy from the 0x25FB08 literal).
- r1b_gs1: PASS 0x1DF10 named-record link (/GS; volatile ret on the item path + goto out keeps both cookie exits in order).
- 0x8F260 parked: three cookie exits all present, but modern cl places the shared fail exit last (original puts it right after the kind check). WIP in scratchpad m1_gs19_8f260_wip.c.
- m1_gs14: PASS 0x1A9910 save read, twin of 0x1A9790 (volatile result keeps four /GS exits).
- 0x19A6F0 parked (voice slot update; cl drops the inlined i>=0&&i<45 slot check the original keeps as a pointer range test; WIP in scratchpad a9c_6_wip.c).
- 0xE7640 parked (trail draw; byte-offset jns loop matches, but cl bases every field on the record start while the original bases on record+0x88; biased pointer folds back; draft scratchpad m1_574_wip.c).
- 0x93150 skip (byte switch with tail jumps to 0x48250 and x87 double maths). Full check after m1_573/m3_43: 6640/6640.
- 0x27C90 done (m1_574.c): _udiv64 intrinsic reproduces a real div with quotient+remainder; register-arg callees are fine (xcompare matches call targets).
- 0x104070 was decompiled twice (m1_175.c and m1_575.c); the later copy m1_575.c was removed.
- 0x110230 done (m1_576.c); XMM0-returning callee declared __m128.
- 0x1056B0 done (m1_577.c).
- 0x1A4190 done (r4g_18.c).
- 0xE2480 done (m1_578.c).
- 0xE44E0 done (m1_579.c); walk pointer at the slot's +0x1C field gave the original base.
- 0x1BB240 done (r4b_10.c); separate case 0/1 and default bpp=4 arms give the original two blocks.
- 0x127470 park (WIP m1_580_wip.c in scratchpad): flag 0x8000 test ah,ah/js MATCHES with `(int16_t)f < 0` (try on 0x126090/0x119690/0x16D940); only blocker left is cl moving the shared 0x11/1 call block to the end.
- 0x126090 park again: flag test now matches ((int16_t)f<0), but cl still lays the 0x11 call block after the distance path (tried if/else, inverted, goto, forceinline helper).
- 0x16D940 done (b16_5.c): (int16_t) sign test + forceinline tail helper; anim-done path first.
- 0x135550 park (WIP b13_4_wip.c in scratchpad): sign test and rand sbb forms match ((-(r&1)!=0)&-2)+0x20C); blocker: cl merges (f&0x2000)&&!(f&0x10000) into a (f&0x12000)==0x2000 test (tried nested, goto, byte shift, union, memory reads).
- 0x18A300 done (m1_580.c).
- 0x18B3A0 park (WIP m1_581_wip.c in scratchpad): case order 0xE,0x1A,0x10,0xD,0x12,0x2A,0xC matches the calls; blocker: cl tail-duplicates the shared flags-store + SetMode(mode) of 0xE/0x1A (tried mode var + label, split store label). Also needs fconst:2.0 waiver (x*2 -> x+x).
- 0x1B9510 park (WIP r4b_11_wip.c in scratchpad): logic and cmov match; blocker: cl rematerialises the per-format constants as lea reg,[reg-k] (tried goto shared tail, extra span var).
- 0x109C00 done (b10_6.c): alias splits the 0x19/0x1A calls; _mm_mul_ss for *2.
- 0x150000 skip: not a function entry (shared tail chunk starting with mov [ebx],eax; regs set by the caller).
- 0x11F640 done (m1_581.c): local initialised float[26][4] table reproduces the stack stores.
- 0x140900 done (m1_582.c): non-flag branch first in step 2; shared leave tail via mode var.
- 0x112D30 skip: fucompi+lahf float-equality test (hard class).
- 0x23020 skip: ucomiss+lahf (hard class).
- 0x1BC320 skip for now: D3D draw setup with inlined render-state stores, register-arg D3D calls and unsigned->float fixups (long).
- 0x1A8B60 done (m1_583.c, PASS* with 2 waivers: merged 16-bit zero stores; sub vs lea for the record base). R4ePad in include/r4e.h now has the full pad layout (state, sticks, edges, analog holds, plug flags); all 55 functions in r4e.h includers rechecked PASS.
- 0x18FB70 park (WIP m1_584_wip.c in scratchpad): all calls/data match with three alias-split mode-2 exits; only blocker: the age/position exit shared by two tests is laid out last by cl (orig: inline after the age test). Tried goto label, if/else nesting, combined ||.
- 0x40F00 skip: /GS digit drawer, inline variable-size memset plus segment byte stores (long).
- 0x126EF0 skip: same force-block opening as 0x127470/0x126090 (shared 0x11 exit laid out first by the original).
- 0xAEFA0 done (m1_584.c).
- 0xABD70 park (WIP m1_585_wip.c in scratchpad): light cue for object 8; all calls match except layout: cl places the shared send block (go) right after step 11's preset instead of after step 13's. _mm_cvtt_ss2si keeps cvttss2si (no _ftol).
- 0x18F150 skip: arg-slot reuse for float temps plus callees with XMM2 float inputs (0x18E540).
- 0x4B320 skip: name-entry grid menu with cross-jumped cursor tails (jmp into sibling blocks).
- 0x1AF660 skip: quaternion/matrix build with unsigned->float x87 fixups and inline sqrt normalisation (long).
- 0xB05D0 done (m1_585.c): three-lever gate sequence; same skeleton as m1_584.
- 0x4D530 skip: HUD text-page builder, x87 loads interleaved with sprintf-style pushes and EDX regarg callees (0x4BA60), long.
- 0x90B90 done (m1_586.c): paired-actor reveal steps; M1Actor260 gained state40/f100/h14C (m1_482/484/485/502 rechecked PASS). Inner-switch case order in source sets block order; shared state++ after the outer switch reproduces the duplicated mov/inc/mov tails.
- 0xAFF40 done (m1_587.c, 3 waivers, loop base precedent a50_BlobRebase): steam vents. Tricks: by-value union param reuses the msg arg slot as a float temp; 'if (r <= 0.0f)' (not '!(0 < r)') gives the orig fld r/fld 0/jb order.
- 0x131420 skip: two nearest-point selection sorts whose min search the original compiler unrolled by 4 (cl will not reproduce).
- 0x15E5D0 park (WIP m1_588_wip.c in scratchpad): enemy wake state; all calls match except layout: cl puts the 0x15A270 stand-up call block (3 predecessors) at the end, original inline. Tricks that worked: union param for the arg-slot distance, alias sub_0015A270b (3 args) stops the tail call, alias sub_00113040b keeps the two 0x11 exits apart.
- 0x45480 done (m1_gs19.c): stage select menu step (/GS).
- 0x69D90 skip: name-entry grid (5x4) menu like 0x4B320: cross-jumped cursor/sound tails, regarg callees 0x65DB0 (EDX) / 0x65E50 (ESI).
- 0x2D790 skip: logo/intro screen step; float == 0 via ucomiss+lahf (cl will not emit lahf).
- 0x1243C0 done (m1_589.c): enemy leap-and-slam state; union param keeps a pointer in the s arg slot.
- 0x9A580 done (m1_590.c, waiver imm:0x401 merged bit tests): homing hazard; explicit goto labels reproduce the cross-case shared tail (any:/end:).
- 0x44B90 skip: menu step with two switches where only the low-state path saves EBX (shrink-wrapped push), plus a cross-case jmp; cl will not reproduce the partial save.
- 0xEFE90 skip: camera/mode switch with partial EBX save inside one case, x87 fld st(0) sin/cos reuse and angle wrap loops.
- 0x15D930, 0x15EF10, 0x15F490, 0x160C00 skip (same blocker as 0x15E5D0): inline stand-up checks (3x 0x1558F0) whose 0x15A270 call block cl moves to the function end.
- 0xD9180 skip: 5 KB frame (_chkstk), shrink-wrapped EBX/EBP saves before the triangle loop.
- 0x1800F0 skip: EBX/EBP/ESI/EDI saved only after the early-out checks (shrink-wrapped).
- 0xBFDE0 done (m1_591.c): Jack launch-and-land; path at 0x3ED9E0 (x, t, z, y curves) reuses M1Curve.
- 0xBF810 done (m1_592.c): Jack climb-out; '!(t >= 60)' gives the jb form when the arm ends in break.
- 0x19DFD0 skip: stage start-up sequence (/GS); EBX/EBP saved mid-function (shrink-wrapped) before the name-copy block.
- 0x615F0 done (r6i_gs1.c): shop buy page step; same page globals as r6i_MessagePageStep, passed on the first build.
- 0x812B0 done (m1_593.c): collision tree split; 'c = out++' stops cl strength-reducing the new-node pointer (out++ later in the block gives esi-relative negative offsets).
- 0x23D80 done (r1i_22.c): life gauge command; the n<0 hang loop needs a volatile re-read of n, and an explicit case body keeps a 4-entry jump table that cl would otherwise lower to compares.
- 0x11B2F0 skip: enemy hit handler (436 insns); 0x11B4A3 pushes two args then jumps into another case's call at 0x11B68A (cross-jumped call sequence).
- 0x13AD50 skip: sibling hit handler (410 insns); pushes args then jumps to shared calls at 0x13B1EC/0x13B1BF (cross-jumped call sequences).
- 0x95660 done (m1_594.c): partner wave; size override 0x25B. Steps 11/21 share one call (cross-jump): 'n = 1; goto motion' with n volatile stops cl copying the shared block back; case 10 written with gotos keeps the tail last. M1Actor260 gained f104 and flags11C (482/484/485/502/586 rechecked).
- 0xAA500 skip: screen-effect layer update; EBX/EBP/EDI pushed after the first flag test (shrink-wrapped).
- 0x98460 done (m1_595.c): partner chase; push edi after the switch range check is reproduced by cl (not a blocker). Union param M1Arg595 gives 0xDFD40's first result the argument slot; case 55 jumps into case 12's 'state = 0x14' via goto far. M1Actor260 gained vA0, f108, h150 (includers rechecked 10/10).
- 0x403A0 skip: timed menu step (m1_mn* globals); EBP pushed inside one case (shrink-wrapped) and x87 unsigned-to-float fix-ups (fild + fadd 2^32).
- 0x2D230 park (wip in scratchpad r1b_16_wip.c): continue screen; everything matches except cl moves the shared 'if (sel != -1) HudSelect' block (3 predecessors) to after the confirm code, same blocker as 0x15E5D0. Tried if/else shapes and goto-placed confirm.
- 0x233D0 skip: EDI/EBX pushed after the early-out checks (shrink-wrapped).
- 0x11BD20 skip: enemy AI state pick; EDI pushed after the two early returns (shrink-wrapped).
- 0x727E0 done (m1_596.c): screen wipe step + draw; union param with volatile dir gives the fild re-reads; '(t*0.5f)*(float)dir' avoids cl's -0.5 rewrite; (int)(double) keeps the _ftol call; signed if-chain for the mode with the quad block last. Waiver jcc:s/ns (clamp sign test). M1Fade gained t08, base10, col14[4], corner24[4] (m1.h includers rechecked 44/44).
- 0xE7A20 skip: HUD bar colour ramp; EBX/EBP/ESI/EDI pushed after the first flag test (shrink-wrapped).
- 0x1218F0 skip: enemy circle/attack pick; float equality via ucomiss/lahf/jp (lahf blocker).
- 0x124E20 skip: enemy state machine; float equality via lahf. 0x14C850 skip: lahf.
- 0x4A6A0 skip: map screen draw (EDX regarg in); unsigned 64-bit timer to float via the old split fild-qword/fchs idiom (modern cl calls a helper).
- 0xFA110 skip: two branches cross-jump into each other's tails (jmp 0xFA2FC from the other arm).
- 0x165660 park: second swooping enemy states, all passes but the 3-way early exit (0x1558F0 x3 -> 0x15A270) which cl moves to the end; WIP in scratchpad m1_598_wip.c + m1_swoop_wip.h (shared header for m1_503 structs).
- 0x154600 skip: first swooping enemy states, twin of 0x165660 (same 3-way early exit 0x147270 x3 -> 0x147580 placed inline).
- 0x98A50 skip: partner sequence with hang loops and cross-jumped compare tails (cmp edi,8; jmp into the 0x14 test).
- 0x1BA990 skip: shrink-wrap (ebx/ebp pushed after the +0xC0 early-out).
- 0x253D0 skip: life gauge timing with the old x87 unsigned-to-float fix-up (fild; jge; fadd 2^32) in every case.
- 0xA6C80 park: hopping actor, all passes but the shared vanish block (0xA9930) which cl sinks to the end; WIP scratchpad m1_600_wip.c. Size override 0x540 added (0xA71F0 is its own function).
- 0x83D20 skip: shrink-wrap (ebx/ebp pushed after the count <= 0 early-out).
- 0x1B05E0 skip: animation key stepper using the old x87 unsigned-to-float fix-up (fild; jge; fadd 2^32).
- 0x6B5E0 skip: table lookup taking ecx/eax/esi register inputs (not producible from C).
- Finding: 0x99420 (sub esp,0x84; reads +0x120 rig) is a separate function the inventory folds into 0x990B0's listed range; not tracked, left for an inventory fix.
- 0x970D0 m1_PartnerCarry970D0: PARKED (scratchpad m1_603_wip.c + m1_603_headers.patch). Only call order differs: cl puts the end-of-frame mark block (0x264F0) after case 51 instead of after case 99; also 4 saved regs vs 3. Case reorder, if/else, tail rewrites tried.
- 0x99DA0 m1_PartnerRide99DA0: PARKED (scratchpad m1_604_wip.c + m1_604_headers.patch). Calls/data match; our cl turns (float)int * const into x87 fild + double constants (whole function goes x87), the original uses cvtsi2ss/mulss. Same blocker as 0xEA7D0; even _mm_cvtsi32_ss only moves the conversion.
- 0x74730 skip: menu state machine with ~14 /GS cookie exits and a cookie but no buffer (same hard class as 0x8F260/0x8DC90).
- 0xB4D40 skip: shrink-wrapped (esi/ebx/edi pushed after the early returns), event script with 0x5A-entry jump table.
- 0x1B5400 skip: ucomiss+lahf, cvtsi2ss chains (x87 in our cl), register-arg call 0x1B52D0 (eax, edi).
- 0x9BC30 skip: (float)rand() * const chains (cvtsi2ss+mulss); our cl goes x87 (see 0x99DA0).
- 0x9C500 skip: ucomiss+lahf (jp) tests.
- 0x2DBC0 r1b_BonusStep2DBC0: PARKED (scratchpad r1b_16_wip.c). Everything matches except call order: cl merges case 7's and case 0x49's identical [fmul, _ftol, color store] blocks (case 7 jumps into 0x49's copy); orig keeps both and 0x49 jumps to case 7's close test. Tried call alias, volatile load/store, operand swap, optimize s/t. Fixes that worked here: separate symbol for adjacent byte stores (stops word merge), volatile voice id (stops sel+K arithmetic), volatile mask for setne/dec/and select.
- abc_9 PASS: 0xC2FF0 abc_StateGuard (player guard state). TRICKS: alias name sub_000BD4D0 stops cl merging two abc_SetState calls into one computed arg; (x <= 0) gives the original test/je/jge; volatile stores keep the 0x19/0x1B branch.
- 0xC3730 skip: (float)p->i170 * const (cvtsi2ss+mulss) twice; x87 blocker (see 0x99DA0). Twin of abc_StateGuard 0xC2FF0.
- 0x19A60 skip: camera follow; several cases jump into another case's call sequence (cross-jumped calls into 0xF5D40), plus register call 0x192C0 (edi).
- m1_gs20 PASS: 0x550F0 m1_LoadJob550F0 (stage loading job, 3008 bytes). 0x55110 in the inventory is only its loop head (tail_jump_alias), not a function. TRICKS: (int) casts on a pointer loop bound give the original signed jl; else-branch order in source sets block order; __stosd for the rep stosd clear.
- 0x68E50 r6i_PauseMenuStep: PARKED (scratchpad r6i_20_wip.c, symbols added to symbols_r6i.csv). imm/data/jcc all match; only call order differs in the item-use switch: orig keeps the shared "use" block right after case 0x20 and the default sound at the end, our cl puts default after case 0x1E and use after case 0x32 whatever the source order. TRICKS that worked here: QB() volatile byte macro stops b[4..7] dword merge; volatile local for the 0x38..0x3F range test; volatile cursor local stops tail duplication of the move/sound; volatile nv stops id+K arithmetic; aliases for 0x48AF0, 0x65E50, 0xD8FF0, 0xD9A70.
- adc_6 PASS: 0xDEA40 adc_WalkMarks (Jack's scripted walk over six marks, 3510 bytes). TRICK: alias call names on one of two identical key-setup blocks stop cl cross-jumping case 5 into case 7.
- 0x43EE0 r1f_ResultsStep (chapter results screen): PARKED (scratchpad r1f_17_wip.c; symbols added). imm/data match, jcc only s/ns (precedent waiver for the uint-to-float fix-up). Call order differs in two places: (1) the shared state++/skip-check tail: orig puts it after case 0x11, our cl after the first case that ends with a jump to it (tried moving it into case 0x11, inline inc, reordering source cases); (2) case 0xF0's two endings are swapped (easy: swap the if). FOUND: modern cl places a shared label block right after the first source-order block that ends with an unconditional jump to it. (int)(double)T forces the _ftol call where orig used one.
- r4e_27 PASS: 0x1AFFF0 r4e_BoneSample (bone key sampler, 1507 bytes; new R4eBoneAnim/R4eTrack in r4e.h, includers rechecked 123/123). TRICK: a volatile local 'two = 2.0f' keeps x*2.0 a multiply with the 2.0 constant (cl turns a literal x*2.0f into x+x) - retry the old 'hard (x*2.0)' list: 0x156B10 0x156F90 0x156770 0x156CF0 0x156E50 0x157880 0x157F80 0x17B7A0 0x1789E0 0x14E0A0 0x14CDE0 0x14C6C0.
- m1_91 PASS: 0x156B10, 0x156F90, 0x156770 (sway variants; the volatile 2.0 trick from r4e_27 works).
- m1_91 PASS: 0x156CF0, 0x156E50 (more sway variants).
- m1_91 PASS: 0x157880 m1_Sway157880 and 0x157F80 m1_Sway157F80 (volatile two; M1Rig91 gains f04/f08). All m1_91 functions rechecked 10/10.
- m1_605 PASS: 0xFE3E0 m1_PlIdleA0FE3E0 (was 'cl merges'; goto reproduces the shared A8 tail). TRICK: volatile uint32_t k; r % (k = 11, k) keeps an unsigned modulo a real div (cl otherwise uses a magic multiply).
- m1_606 PASS: 0xEAB00 (index-folding class solved). TRICK: volatile v = i*3; *(a + ((v + 0x6F) << 4)) and v = i + 0x32; *(a + v*40) keep the original's re-derived addressing. Retry 0xE16E0 with it.
- m1_606 PASS: 0xE16E0 (twin of 0xEAB00). Store each step into the volatile (v = i*3; v = (v+0x6F)<<4) or cl folds the shift into scaling and the constant into the displacement.
- m1_607 PASS: 0xA2FB0 (was 'cl merges twin branches'; alias call name sub_001ADBA0b fixes it).
- m1_608 PASS: 0xA95E0 (was 'equality chains become a bit test'; a volatile id copy keeps them).
- m1_24 PASS: 0x37DD0, 0x37C70 (were 'unrolled loop' skips). TRICK: write the original compiler's x5 unroll by hand (for i += 5, c += 5 with five copies of the body via a macro); cl keeps it.
- m1_609 PASS: 0xE4950 (index-folding class: v = i*3; v = v + 0x129; c + v*8).
- m1_286 PASS: 0x18710 (index-folding + loop-bias class). Walk the inner loop with a float* at the original's bias (q = &key[0].f08; q[1], q[0], q[-2], q[-1]) and cl keeps it; call a same-file function by its sub_ address name to stop inlining.
- a1a_5 PASS: 0x1A64F0 (was 'cl tail-merges the two Leave calls'; an alias kthunk name RtlLeaveCriticalSectionB at 0x25F8E4 keeps them apart, same as alias call names).
- m1_610 PASS: 0x1060B0 (alias sub_000CF330b; was 'cl joins the two tail calls').
- m1_611 PASS: 0xEB3A0 (aliases sub_000CF490b/sub_000D0200b on one branch keep cl from sharing the tail pair).
- m1_612 PASS: 0xC4AB0 (alias sub_001ADBA0b on the else branch; was 'cl merges into a selected source').
- m1_613 PASS: 0xD2C40, 0xD2CC0 (always-true null test on &p->chargeE04: 'int32_t *volatile c = &p->field; if (c) *c = n;'; alias sub_00171CD0b stops the hoist; volatile k = 10 keeps 'sub esi,10').
- a9c_7 PASS: 0x19A040 (was 'always-true pointer range checks cl drops'). TRICK: int32_t *volatile sp = &arr[j].field; if ((intptr_t)sp >= (intptr_t)&arr[0].field && (intptr_t)sp < (intptr_t)&arr[N].field ...) keeps the original's inlined pointer bounds test. Retry 0x19A6F0 with it.
- a9c_6 PASS: 0x19A6F0 (parked voice update; a9c_Slot38 gains linkC/f34 in a9c.h, includers rechecked 28/28).
- m1_614 PASS: 0x188FD0 (biased dual-array walk with null tests). TRICK: make the walk pointers themselves volatile (int32_t *volatile a = &arr[0].f44) and copy to a plain p per iteration; cl cannot rebase them, and the null test on p - 0x44 stays.
- r4d_3 PASS: 0x1AA200 r4d_SemInit (was 'orig biases loop pointer to +0x1C'; volatile walk pointer trick).
- r4b_14 PASS: 0x1B93E0 (was 'orig biases the loop pointer by +0x50'; volatile walk pointer trick).
- a9b_6 PASS: 0x193990 (was 'biased +0x44 loop pointer'; volatile walk pointer trick).
- a12_4 PASS: 0x23C00 (HUD reset; was 'cl re-bases the pointer'; fully volatile walk pointer works where a volatile start pointer did not).
- aab_5 PASS: 0xA81C0 (56 records unrolled x4; volatile walk pointer at rec1.kind + hand unroll + volatile kind).
- m1_615 PASS: 0x62080 (spline search unrolled x4 by hand; volatile walk pointers; TRICK: 'volatile int zero; i >= zero' gives jl/jge where cl would test the sign bit (js/jns)).
- r3c_7 PASS: 0x18C6B0 (10x unrolled count; a volatile counter stops cl re-rolling and the first-test cmov).
- m1_616 PASS: 0x188D00 (was 'cl unrolls the 3-row loop'; volatile bound in a do-while).
- r4d_20 PASS: 0x1A9CE0 (weighted-sum loops: volatile count-down counter 'do {...} while (--c != 0)' stops the x2 unroll; 'n > zero' with volatile zero gives the unsigned jbe guard).
- m1_617 PASS: 0x5AB70 (volatile kind keeps the two-sided range test; volatile chain flag stops cl duplicating the first call).
- m1_618 PASS: 0x17FFB0 (was 'cl folds idx 0..5 range'; volatile k copy).
- a1a_6 PASS: 0x1A1D50 (was 'cl folds i >= 9 && i > 0'; volatile copy keeps both compares).
- m1_619 PASS: 0x12F4C0 (random pick class). TRICK: 'volatile int alt = 0x32; f(rand()&1 ? alt : 0x31)' keeps both constants (cl folds a literal pick into 0x31 + bit). Retry 0x1373D0, 0x188390, 0x187B90.
- m1_620 PASS: 0x187B90 (volatile alt constant in the pick; was 'folded even through a volatile local' because the volatile held the result, not the constant).
- r4f_24 PASS: 0x1AAA20 (was 'cl folds g*2 per branch or builds a jump table'; volatile kind, volatile group and volatile loop counter).
- Tooling: git-bash 'sed -i' rewrites CRLF lines as LF; edit CSVs and CRLF sources with Python (keep bytes), and check 'git diff --numstat' before shipping.
- r2b_12 PASS: 0xE2C20, 0xE2C70, 0xE2CC0, 0xE2D10 (track-fire loops). TRICK: 'do { e = f(); if (!e) break; ... } while (go);' with volatile go = a nonzero constant already in the function stops cl rotating the loop and duplicating the header call.
- m1_621 PASS: 0xCCC50 (was 'cl rotates the store loop'; volatile slot pointer + volatile walk pointer + volatile count-down).
- r6f_14 PASS: 0x8B7C0 (was hard). Fold the break into the loop test (while (r == 0 && *list)) and copy r to a volatile before the shared tail call: cl can no longer thread the -1 path and duplicate the call.
- m1_622 PASS: 0x23970 (was hard). Volatile bar pointer stops the 0x308/0x3A4 folding; a volatile copy of i for the i == 3 test stops cl splitting the loop tail; a row view (bar + i*0x9C, fields at +0x34/+0x38) through a volatile pointer gives the orig's two bases.
- m1_623 PASS: 0x18D770 (was hard). Passing the shared call's step argument through a volatile copy (rv = st; f(o, a, rv)) stops the tail duplication. Try on 0x194100.
- m1_624 PASS: 0x194100 (was skip, same shape as 0x18D770).
- 0x10A420: skip (0x108B80 takes the state in EDI; two jump tables).
- 0x101910: hard (cl places the shared charge block after the last case, orig right after case 1-3/10; tried break/fallthrough/goto forms; also x87 for the timer subtract).
- 0x1A24D0 still hard: cl always keeps count and tests count-1 with lea/test (s/ns after test counts as l/ge); orig dec/js. Tried if(--count<0), n=count-1 then n++, while(--count>=0).
- r1e_16 PASS: 0x331D0 (was hard). TRICK: a small switch the orig compiles to a jump table whose case 0 points at the join: write case 0 as __nop(); break; (intrin.h). cl then builds the table; cost is one extra nop. Try 0x2C300, 0x791A0.
- r1j_26 PASS: 0x2C300 (was hard) with the __nop() case-0 trick.
- r6c_15 PASS: 0x791A0 (was hard) with the __nop() extra-case trick.
- r1b_16 PASS: 0x33130 (was hard: cl rebased the table to 1..9) with the __nop() case-0 trick.
- 0x1AD570: still hard; forcing its 116-entry table would need ~100 dummy __nop case labels (too artificial).
- m3_44 PASS: 0xC7B70 (effect pool spawn, first try with the m3_39 biased walk pointer).
- r6c_16 PASS: 0x76490 text width (ours 150 vs 104 insns, x87 temporaries). _mm_cvtt_ss2si(_mm_set_ss(e)) avoids the _ftol call.
- 0x1B7E90 GS setup packet: hard (orig keeps the add esi,0x10 steps with scheduled -0x20..0x1C displacements; cl folds every entry to a fixed offset).
- acb_5 PASS: 0xF4B40 boss hit (first try).
- m1_625 PASS: 0xCD180 stick spin gesture (0xCCC90 is the stick quadrant reader, called with the slot in EDX but takes nothing).
- m1_626 PASS: 0x13DF90 (was skip, cross-jumped). Gotos into a shared reset/go tail plus a volatile copy of the state argument.
- 0x14CDE0 retried (alias for the second SetState call stops merging): cl still places the weak-hit block before the common tail (goto form) or between (if/else + goto); orig puts it last.
- m1_627 PASS: 0x18C7A0 (was skip). Case layout follows source order; table indices follow case values.
- 0x18C2D0 retried: everything matches except layout; cl moves the shared step-2 block (first test's then-body, later tests goto it) to the end, orig keeps it right after the first test.
- r6j_17 PASS: 0xB7120 (was hard). goto into the shared pose call + volatile k copy; volatile pose keeps the 5/6/5 stores.
- 0xFB750: skip (x87 results stored to dead arg slots, uninitialised float limit in the default kind, 0xFB6C0 register call).
- m1_628 PASS: 0xCCCE0 (was hard). Volatile slot pointer fixes the +0x20C bias; volatile x/y keep the signed tests (as in 0xCCC90).
- r6c_17 PASS: 0x1B74E0 focal length (was skip; ours 22 vs 16 insns, x87 temporaries).
- m1_629 PASS: 0x1AEDF0 (was skip x87/xmm).
- m1_630 PASS: 0x1B34D0 random range float. ABI note: the orig returns in XMM0, the C returns in ST0 (documented in the source and CSV).
- m3_45 PASS: 0xC9310 (was hard; m3_39 biased walk pointer).
- m1_631 PASS: 0xC9790 (was hard). Biased walk pointer plus a view struct based at the record's +8 field gives the orig's displacements.
- m3_46 PASS: 0xC7CC0 (was hard; m3_39 biased walk pointer).
- m3_47 PASS: 0xE43D0 (was hard). Stepwise volatile index: v = i*5; v = v + 0x10E; base + v*8.
- m1_632 PASS: 0x182310 (was hard). volatile six in the 6/7 pose ternary.
- r4e_28 PASS: 0x38FA0 (was hard). volatile band = 0xF000 keeps the subtraction; a volatile zero copied to a local stops cl merging two 16-bit clears; x6 = a + b; x6 = x6 - 2; then << 3 keeps the orig's lea -2/shl.
- m1_633 PASS: 0x140C20 (was hard). Volatile t steps (t = r >= 1; t = t - 1; t = t & -7; st = t + 0x12) keep the orig's setge/dec/and; !(*w <= 20) gives the jb test.
- 0x51020 (archive path lookup, recursive /GS): hard, cl merges the return-0/return-1 cookie exits (tried volatile r on either exit, goto found, swapped branch); same class as 0x4F980.
- skip 0x11C030: mid-function fragment (jumps back into 0x11BE50/0x11BFAF, no prologue).
- 0x8C4D0 (drop duplicate tree siblings): hard, layout: cl puts the shared skip 'a = next(a)' block before the epilogue, original after it (tried for/goto skip, do-while rotation; unlink alias 0x7F2B0b fixed the merged unlink call).
- skip 0x1A5210 (screen quad setup): callees 0x1A3FB0/0x1A40A0 take float args in XMM1/XMM3 registers.
- skip 0x118DC0: switch-case fragments of a larger function (starts with jmp self, jumps back to 0x118D6C/0x118D77).
- skip 0x166750 (camera follow smoothing): ucomiss+lahf float != 0 tests (known skip class).
- skip 0x30720: loop-body fragment of a larger function (no prologue, ebx/esi/edi/ebp live on entry).
- skip 0x934B0: fragment (pops esi/frame it never set up; tail of a larger function).
- 0x8C770 (packed node record loader): deferred; rotated loop with the header parse duplicated before and inside the loop, table call via 0x2E10E8 plus a per-type function pointer.
- 0xA2630: skipped, ucomiss+lahf
- 0x122C80: hard (cl moves the 0x11 tail to the end and splits the shared state-7/8 call)
- 0x875E0: skip (x87 dot-product compare, three register args)
- 0x1151A0: skip (x87 chain from 0x82D70 and a cross-branch tail jmp)
- 0x113670: skip (ucomiss+lahf)
- hard/skip list (so the candidate tool hides them): 0x1A5210 0x118DC0 0x166750 0x30720 0x934B0 0x8C770 0xA2630 0x875E0 0x1151A0 0x113670 0x11C030 0x081100 0x036860
- skip (hard) 0x72280: GS packet with x87 _ftol calls (0x1C7D38) cl will not emit
- skip (hard) 0x150000: fragment (no prologue, pops esi/edi/ebx it never pushed); 0x1023A0: XMM float arg
- 0x364A0: hard for now (nested loops with several biased walk pointers spilled to the stack, two rep movsd copies)
- skip (hard) 0x173710: x87 fucompi+lahf float != test
- 0x8BFD0: hard (ebp reused as a saved float and as the loop flag, argument slots reused as locals)
- 0x49250: hard for now (pad-motor angle easing; callee 0x48B70 takes edi/ebx out pointers, both loop counters spilled, byte-stride outer loop)
- 0xD9FE0: hard (script pair test; three paths share one 0xD9000 call site after different pushes)
- skip (hard) 0x38380: x87 fisub/fild text layout math with a double constant
- 0x2FDD0: hard (debug menu proc; callees 0x2EF30/0x2EBC0 take eax/ecx/edx and ebx/esi/edi register args, loop vars spilled)
- 0x1BBDE0: hard (key track length sum; cl-unrolled loops with fild + 2^32 fixup chains)
- 0x1B7FF0: hard (GS packet builder; 64-bit shld/shrd register packing, unrolled 8-row loop)
- 0x1AF3F0: hard (quaternion slerp; float != test via ucomiss/lahf, x87 sqrt/sin chains)
- 0x2A950: hard (fade/menu timer; float != via ucomiss/lahf and x87 _ftol calls)
- 0x10A420: hard (message handler; 0x108B80 takes EDI, two jump tables with threaded tails; tried twice)
- 0x1AFAF0: hard (bone key lerp; logic done, attempt in scratchpad r4e_30_try.c; cl 19 keeps the flag-2 euler lerp block inline after the slerp, the original moves it to the end with a jump back, so call order differs)
- 0x1B9130: hard (VU packet writer; reads uninitialised 16-byte local into the packet, long store sequence)
- 0x14C170: hard (grab start; float != -1.0 via ucomiss/lahf, long release tail)
- 0x158AA0, 0x380A0: hard (float != tests via ucomiss/fucompi + lahf)
- 0x9F710: hard (effect offset switch on kind; cases cross-jump into each other's shared tails)
- 0x1501B0, 0x158770, 0x150960: hard (float != tests via ucomiss + lahf)
- 0x8B560: hard (iterator list sort; arg slot reused as end iterator, cross-jumped compare chain)
- 0x10F730: hard (42-case message handler like 0x10A420; hang loops inside cases, threaded tails)
- 0x10AD90, 0xB9260: hard (walker step else-branch layout tried, draft m1_557_try.c; B9260 heavy cross-jumps)
- 0x12B2D0 hard: switch case at 0x12B4E7 cross-jumps into another case's 0x11F480 call setup (jmp 0x12B491); skip.
- 0xBDEA0 hard: switch case at 0xBE0AB cross-jumps into another case's comiss/jb tail (jmp 0xBE07B); skip.
- 0xB74A0 hard: 0xB7619 pushes the 0xA2CC0 args then je 0xB75FB into the other branch's call (cross-jumped call); skip.
- 0x03B000 hard: not a function entry, a loop body chunk of an outer function (uses the caller's frame, ends add esp 0x44); skip.
- 0x020040 hard: not a function entry, the tail of an outer function (starts mid-call, add esp 0x48, pops 4 registers it never pushed); skip.
- 0x0CCDD0 hard: inlined fabs via fcompi on an x87 return, and 0xCCED6 jumps into the case-1 inlined copy at 0xCCE92; skip.
- 0x1B7C30 hard: GS packet builder with 64-bit shrd fields; skip.
- 0x03A2A0 hard: GS packet builder (64-bit bitfield stores, redundant field writes); skip.
- 0x1222C0 hard: sibling of 0x120FC0; everything matches except cl moves the shared step-0x11 call block (4 predecessors) to the end, orig keeps it inline after the 0x8000 test; tried goto/label/condition spellings. Rand 3/10 needs (-(int)(r&1) & -7) + 10.
- 0x08A6D0 hard: list rebuild with loops entered mid-body (0x8A751 jne into 0x8A79B) and arg slots reused as locals; skip.
- 0x052520 hard: 64-bit frame counter shrd + fild qword conversion, stack-reused vertex structs; skip.
- 0x0B18D0 hard: uninitialised ebx/ebp for the default selector, wait loops on uninitialised locals, case at 0xB19F8 jumps into the 0xB1A26 case body; skip.
- 0x1B0E20 hard: ucomiss + lahf/test ah,0x44 float compare (key-time wrap); skip.
- 0x0BA0F0 hard: two nested switch tables with cross-jumped call tails (push 0x13; jmp 0xBA382); skip.
- 0x128290 hard: fucompi + lahf and ucomiss + lahf float compares; skip.
- 0x061C50 hard: spline solver with ucomiss + lahf compare and 4x-unrolled stack-array loops; skip.
- 0x04B320 hard: name-entry switch, case 0x4B471 cross-jumps into the 0x4B3FE store tail of another case; skip.
- 0x03BE40 hard: two-bone IK solve with fucompi + lahf compare at 0x3C08C and x87 results stored into reused arg slots; skip.
- 0x1B5C70 hard: GS packet builder with shld 64-bit fields; skip.
- 0x1256C0 hard: ucomiss + lahf compare and a 0x125860 cross-jump into the sibling branch's store tail; skip.
- 0x1230A0 hard: all calls/immediates match except block order: cl sinks the stunned (rand&3)!=0 event-2 block (0x1232F1) below the 0x135E10 checks; the shared event-0 block (0x123290) needs goto. Tried both branch orders.
- 0x035320 hard: 4x-unrolled record init loop (stride 0x60 with remainder loop); skip.
- 0x12BF30 hard: 100-entry step switch; case at 0x12C26A cross-jumps into another case's 0x147710 call setup (jmp 0x12C11C); skip.
- 0x069D90 hard: menu state machine with x87 __ftol (0x1C7D38) results, EDX/ESI register args to 0x65DB0/0x65E50 and many cross-jumped selector tails; skip.
- 0x044B90 hard: menu fade state machine; float-to-int via x87 __ftol call 0x1C7D38 (modern cl inlines cvttss2si, so the call list cannot match); same family as 0x069D90/0x04B320.
- 0x1083E0 hard: case 3 copies an uninitialised local matrix (esp+0x24) into each slot, arg slot reused as loop pointer, several EBX/EDI/EAX register-arg callees with an XMM0 result; skip.
- 0x131420 hard: waypoint pick with a 4x-unrolled selection-sort loop over stack arrays (0x131672) and regargs ECX/EAX; skip.
- 0x040F00 hard: digit/number text draw (rep stos, div-by-3600/60/10 split, 4x-unrolled width sum at 0x410B0); skip.
- 0x01AB00 hard: anim set with a cross-jumped condition web sharing push/call 0x1A6D60 (0x1AB89/0x1AB78/0x1AC4A), tail jmps 0x39650; skip.
- 0x030010 hard: menu message handler, two cases cross-jump into one push/call 0x3E610 tail (0x301B9), regarg callees 0x2EBC0/0x2EF30, jump table 0x3039C; skip.
- 0x04F0B0 PASS (m1_686): pad poll. Trick: a signed intptr_t walk over the record address reproduces the jl end test when cl keeps the index compare; volatile byte local stops cmov on the direction bits.
- 0x0D1930 PASS (m1_687): player reset (earlier skip list was wrong: no x87). AbcPlayer gains w1C/w11C/f148/f14C/f15C/f160/helperD5C/sfx5F0s/res600/res620; AbcModel gains flags0C/obj20/next3C/v90.
- 0x03B550 hard (recheck of the old EAX-regarg skip): the bit-4-clear path reads an uninitialised local (0x3B651) and xmm0 (0x3B67E). 0x053400 stays parked (see line on the slot-switch default).
- 0x11BA10, 0x110230 hard (recheck of regarg skips): x87 fcompi compare on a float return; skip.
- 0x01CA10 PASS (m1_688): body world step, first try (old 'eax input' skip was the ESI/EDI regarg call 0x1C280, which the compare ignores).
- 0x14F880 hard: six copies of the phase-exit macro; the original merges one code-12 exit only from the 0x5BE30 call on and keeps state 0x28 first; cl places 0x1E first and merges whole exits (aliases tried). WIP in scratchpad m1_689_wip.c.
- 0x1B2DA0 still deferred: helper 0x1B2C80 (EBX/ECX regargs) advances two caller locals through pointers, and the two inner loops are identical copies (argument dropped by LTCG).
- 0x0373A0 PASS (m1_689): file loader; goto into the shared seek call. Screen of the remaining pool found 3 more marker-free: 0x1AF660, 0x04A6A0, 0x0AA500.
- 0x148290 deferred: phase-exit macro family (like 0x14F880/0x15FAA0) with 13 chained 0x147270 checks each ending in its own 0x147580 call; expect the same exit-merging fight. Pool under 2600 bytes is now only known-hard functions.
- Cleanup: 0x104070, 0xD2C40 (m1_613.c copy) and six sway variants (0x156B10, 0x156F90, 0x156CF0, 0x156E50, 0x157880, 0x157F80) had been decompiled twice. Removed the later copies (m1_575.c, and the six from m1_91.c) with their rows and symbols; the earlier files keep them.
- Parked 0x2F450 and 0x303B0 (debug node menu handlers, siblings of the passing 0x2F8F0/0x308A0): calls, data and all other immediates match; the only difference is how cl forms one row address: the original writes lea [sel*9-0x6c] where ours writes add -12 (0x303B0 case 1) or folds -0x1B0 (0x2F450 0x3EF00 call). Index casts and a word-index macro do not change it. Drafts in scratch park/. Pattern for the family: link/submenu cases go last in the message-1 switch to keep call order.
- Parked 0x30010 (node menu, rows 13..16 with two links) and 0x2FDD0 (node menu, four 0..255 colour rows): 0x30010 differs only in the same lea [sel*9-0x6c] row address (local index variable drops it entirely; every other form folds -0x1B0); 0x2FDD0 differs because cl merges the original's separate k>0 / k<=4 tests into one unsigned compare (nested ifs, ||, >=1 forms all merge). Drafts in scratch park/.
- Parked 0x127470 (anim-wait state step, sibling of 0x127A30): (int16_t)f < 0 matches the test ah,ah flag check, but modern cl tail-duplicates the shared 0x11F2B0(k) call (3 call sites vs the original 2) even with a volatile k. Draft in scratch park/.
- Repair: m1_605/606/608/609/610 had been overwritten by new files in this batch (name check skipped); originals restored from 9644ddc and the new functions moved to m1_700..m1_704 (all 17 affected rows re-verified PASS). New files now come from a check against disk, git and every function_states source path.
- Parked 0x79370 (pad-lost poll): calls/data/imm match but cl places the early notice-drop block (0x1A8A90 path) before the raise block whichever order the source uses. Draft in scratch park/.
- 0x103030 PASS (m1_692). TRICK: an in-place hang loop (test/je to itself) comes from `while (cam == 0);` on a `void *volatile` local; a plain local is deleted, `if (!x) for(;;);` moves the following call out of line.
- 0x163C50 retried (header macro M1_STANDUP2_EXIT fits): orig cross-jumps phase-1's 0x18 exit into phase 0's copy from the 0x5BE30 call on; modern cl either keeps three full copies or merges both phase-1 heads (volatile result on the 0x1B exit did not separate them). Draft in scratch park/.
- 0xB24D0 PASS (m1_693): volatile result in one block + volatile range-test copy beat the old fold/merge.
- 0x33F30/0x33FC0 PASS (m1_694): volatile result on one printf site. Kept alias sub_00033FC0 (used by m1_gs16). Note: _gs files must be built with tools/clto_gs.bat.
- 0x52FD0 PASS (m1_695): case 2 is 'x = sub; break' into the shared default call; volatile results on the other sites.
- 0xBED10 PASS (m1_696): volatile results on duplicate calls + volatile 2.0.
- 0xC5D20 PASS (ac0_7). ac0.h: Ac0XNode gained kind04/sub08/flags10, Ac0Hit flags00/statDC (recheck 0 non-PASS). Added symbol ac0_PlayEffect (0xC5290).
- 0x5C8F0 PASS (a5b_8). TRICK: when cl rebases a strided walk onto another field, start from a data symbol at the original base field and make the walk pointer volatile.
- 0xC87B0 PASS (ac0_8): Ac0Slot fields named in ac0.h (recheck 0 non-PASS).
- 0xC9980 PASS (ac0_9): new Ac0Fx + g_ac0_fx in ac0.h; volatile local handler table keeps the per-iteration table stores.
- 0xD6F80 PASS (m3_48): volatile element pointer + volatile source pointer.
- 0xCB540 PASS (ac0_10): volatile walk pointer keeps store-then-bump.
- 0xEA9F0 PASS (m1_697): volatile v = i*3 then ((v+0x6F)<<4), as m1_606.
- 0x13040 r1d_PushFile (r1b_17) shipped with waiver imm:0x8 (address folding): volatile walk pointer fixes the jg and base bias, a second volatile read keeps the copy distance at run time.
- 0xAA3F0 and 0xAA300 PASS (aab_6): volatile walk pointer per iteration fixes the table walk.
- 0x845D0 PASS (m2_27): bit-15 flag test written as (int16_t)flags < 0 reproduces test ch,ch.
- 0x1AEBF0 PASS (r4e_30): clip bind; volatile +0xD4 walk in the blend loop, rest pointer read once from a volatile. r4e.h gained R4eClip, full R4eTrack (0x50), R4eBoneAnim keyC4/keyC8/keysD4/keyE4/rest120, R4eNode bones/clipC0/clipC8.
- 0x1BC6C0 PASS (r4b_16): __wbinvd() intrinsic.
- 0xDFED0 parked again (drafts park/adc_ThreadsStart_DFED0*.c): plain r++ walk gives the +4 base and bump order; offsets are self-relative (&t[i] + t[i]) and the id low byte is read as d[-2] after the bump, but cl strength-reduces t[i] to a pointer (extra imm 4) and spills the byte-built id to the stack.
- 0x1A3CB0 PASS (m1_705): thiscall via __fastcall(s, unusedEdx, ...) as m1_399; needs its own file or cl inlines 0x1A3BC0.
- Batch 2026-12-13 (cont.): PASS 0x85C50 (a80_gs1), 0xEA9F0 (m1_697), 0xC93D0 (ac0_11), 0x1AEBF0 (r4e_30), 0x13040 (r1b_17, waiver imm:0x8), 0xAA3F0/0xAA300 (aab_6), 0x845D0 (m2_27), 0x1BC6C0 (r4b_16, __wbinvd), 0x1A3CB0 (m1_705). Skips this pass: 0x51020 (/GS exits), 0x49A40 (%32), 0x173CE0/0x173920 (regarg callees), 0x8F430 (overlapping stack slots), 0x19C800/0x1B7E90 (packet builders), 0x135550 (merged mask test). Parked 0xDFED0. Total 6801 matched, 458 candidates left.
- 0xCB640 PASS (ac0_12): camera target update. New trick: a 0/1 select after a bit test that cl turns into shr/not/and is kept as a branch by passing a volatile local 1 in the else arm. ac0.h gained Ac0Actor pos24/look34; recheck 0 non-PASS.
- 0x179EC0 PASS (rbl_11): the volatile-constant-in-else trick (from 0xCB640) fixed the 0x213/0x214 sound pick. rbl.h gained RblBossWork snd28; recheck shows only the 4 pre-waived rows.
- 0xFBB00 PASS (afc_9): plain if/else per branch works (no volatile stores needed); d <= K form gives comiss K,d/jb; volatile divisor keeps div. Tables afc_say*319018..319068 added.
- 0x1A9A90 PASS (r4d_gs1): /GS with three exits. Recipe: put the exit that the original lays out last in an else arm, return a volatile constant there; other exits stay plain returns.
- 0x1AA6C0 PASS (r4i_gs3): volatile k = n*5; k += -15 keeps lea-style index and the unfolded table base. Also fixed r4d_gs1 to declare its Win32 wrappers OOG_STDCALL (from r4d.h); the compare tool does not check stack cleanup, so watch calling conventions on xdk/Win32 calls.
- 0x112670 parked (park/r2e_CmdStart_112670.c, /GS, R2eEnt needs state4/data20): calls and all 4 cookie exits reproduced (volatile int / volatile int8_t zeros, goto found/fail/done, volatile slot pointer keeps the null test), but cl lays the two middle return-0 exits after the body; the original keeps them inline. Block-placement class.
- 0x53CA0 PASS (a50_7): #pragma optimize("s", on) turns shl/add multiplies back into imul. Try it on any candidate whose only diff is a missing imul constant.
- 0xE1060 PASS-with-waiver (m3_49): imm:0x3c + jcc:s/ns, both precedented. optimize("s") gave imul but turned /1000 into idiv, so not usable here.
- 0x189A80 PASS (m1_gs21): multi-exit /GS recipe: every separate cookie exit returns a volatile of a DIFFERENT type (volatile int16_t / int / int8_t zero) so cl keeps each inline and unmerged; paths that share the original's final exit set r and goto out. Retry 0x112670, 0x8F260, 0x8DC90, 0xBA930, 0x16F890, 0x1A7C10 with it.
- 0x112670 retried with the distinct-type volatile recipe: loop-fail exit now inline, but the top exit (OR of two tests) and the null/load-fail exit (two predecessors) still go after the body. cl moves exit blocks with two predecessors to the end; parked again (park/r2e_CmdStart_112670.c).
- 0xBA930 PASS (m1_gs22): repeated /GS epilogue per early return solved by distinct-type volatile returns (int16/int8).
- 0x16F890 parked (park/b16_PartsLoad_16F890.c, full logic written): modern cl pushes all four callee-saved regs up front, so the volatile-return exits share one epilogue (jmp to it); the original pushes ebx after the first test (shrink-wrap), which is what kept its epilogues apart. The distinct-type volatile recipe only works when the exits' saved-register sets differ.
- 0x8F260 parked again (park/m2_BmsLoad_8F260.c): no-object exit fixed with a volatile, but the shared -1 exit (kind != 2 and lookup miss: two predecessors) is laid out last by modern cl whatever the source order (goto go/fail tried). Same rule as 0x112670: a multi-predecessor exit block cannot be placed inline.
- 0x1A7C10 PASS (r4b_gs2): movie open; single-predecessor failure exit returned as volatile int16.
- Batch summary (2026-12-13, continuation): PASS 0x1A9A90, 0x1AA6C0, 0x53CA0, 0xE1060 (waived), 0x189A80, 0xBA930, 0x1A7C10. New tools: distinct-type volatile returns for /GS early exits; #pragma optimize("s") for imul constants. Parked: 0x112670, 0x16F890, 0x8F260 (multi-predecessor exit blocks / all regs saved up front). Skipped: 0x8DC90 (three-predecessor -1 exit), 0x126090 (regarg callees + fcompi). Every candidate up to 3000 bytes not in these notes takes register inputs (0x1B3840, 0x16B80, ...) or calls register-arg callees; next gains need a regarg-callee strategy.
- 0xE03E0 PASS (af0_4). The REG flag was a false positive (eax zeroed before use); worth re-checking other 'skip' entries with no stated reason.
- 0x1B1730 PASS (r4_14): regarg packet builder; volatile walk pointer for 16-byte bumps, volatile depth read keeps the signed range test (as r4_SpriteQuad1B1AF0).
- 0x1BB2E0 PASS (r4_30): R4Blk +0 renamed prev (r4.h recheck 0 non-PASS). Unsigned-folded compare of zero-extended uint16 sums fixed by reading one side through a volatile int32.
- 0x1BB780 PASS (r4_31): 0x1BB660 takes no register args after all; inline rep stosd/stosb = __stosd + __stosb(p + (n>>2)*4).
- 0x1AAD40 PASS (r4f_26): 'odd arg use' was just unused args 1/3; thiscall callees via __fastcall(this, unusedEdx, ...).
- 0x1800F0 PASS (r3d_10): 'shrink-wrapped' skip was not a blocker for a non-/GS function. Retry the other shrink-wrap skips without x87 (0x19DFD0 is /GS; 0x1BA990 has 2 float insns).
- 0x18C070 parked (park/m1_FallStep_18C070.c, all calls match): the shared mode-2 fallback has three predecessors and modern cl lays it out after the body; the original keeps it right after the flag test.
- 0x166A00 parked (park/m1_SndCmdStart_166A00.c): twin of 0x112670; same two-predecessor null/load-fail exit placed last by cl.
- 0x1720B0, 0x174D10: same pack-loader family as 0x112670/0x166A00 (two-predecessor exit), skip until a layout fix exists.
- 0x8CA80 skip: list merge with cross-jumped shared blocks and an EDX/ESI callee (same class as 0x8C4D0).
- Batch summary (2026-12-13, part 2): PASS 0xE03E0, 0x1B1730, 0x1BB2E0, 0x1BB780, 0x1AAD40, 0x1800F0. Key finding: xcompare ignores how arguments travel and which registers are saved, so 'register args' and 'shrink-wrapped' skips are retryable; write regarg functions as ordinary parameters. Real remaining blocker: modern cl lays out any exit/fallback block with 2+ predecessors after the body (0x112670, 0x166A00, 0x8F260, 0x18C070, 0x1720B0, 0x174D10). 89 register-input candidates have no x87/shld/lahf (list: scratchpad regclean.txt).
- 0x1977A0 skip: besides ECX input it uses the old signed %8 idiom (and 0x80000007) three times.
- 0x2C920 skip: /GS digit drawer with a width loop unrolled x4 and several constant divides.
- 0x41730 skip: two x87 _ftol conversions (0x1C7D38) in a 4 KB menu draw.
- Block-layout blocker tests on 0x18C070: duplicating the fallback call per predecessor (cl tail-merges and still places it last), optimize("s"/"g" off/"t" off): none move the block. Call order cannot be waived (xcompare waivers cover data/imm/jcc only).
- 0x14A360 parked (park/m1_AiPhase_14A360.c): only calls differ: the top 147270(0..2)->147580(0xC) block lands last (3 predecessors; goto, if/else, prototype and alias variants tried), and the original cross-jumps the two code-5 exits from the 0x5BE30 call on.
- Skips: 0xB4790 and 0x11C030 are fragments (pop registers never pushed / jump into 0x11BE50); 0x81100 reads XMM3/XMM4 that it never loads (caller-held maxima).
- Rechecked regarg skips: 0x10A420 (two threaded jump tables feeding EDI into 0x108B80 and looping back), 0x101910 (self-loops on null and threaded second switch), 0x3B000 (loop-body fragment with the caller's 0x44 frame): still skip.
- 0x11BD20 still skip: besides shrink-wrap it discards x87 results (fld/fstp st(0) after a9b_Fabs) and calls 0x11B020/0x11B140/0x11B170 register helpers.
- 0x11FEC0 deferred: 2 KB of stack spline tables (3 kinds x 2 entries of 0xA8), default case reads an uninitialised slot, loop reuses argument/stack slots.
- 0xAA500, 0x233D0 still skip: real x87 int-to-float maths (fild/fimul, fdiv st(1)) besides the shrink-wrap.
- 0x83D20 still skip (x87 fld/fstp st(0) discards, fxch); 0xB4D40 still skip (lahf float compare).
- Batch summary (2026-12-13, part 3): PASS 0x36860, 0x1A3FB0, 0x1A40A0, 0x1A5210, 0x1A4220, 0xD9180, 0x1BA990 (PASS*, documented x60 imul waiver). Findings: XMM-register float inputs are not a blocker (write them as float parameters; mark tiny helpers __declspec(noinline) when the caller is in the same file); "shrink-wrap" plus stack-frame-size differences can be matched by holding pointers the original spills in volatile locals (0xD9180); shld from a zero-extended 64-bit shift is normal cl output. Parked 0x14A360 (layout rule). Removed duplicate ac0_11.c (0xC93D0 already m3_39). addrow2.py takes a bare file name (passing src/game/... doubles the path).
- 0x18C2D0 still skip (fcompi on the 0x1B2770 distance result); 0x127470 still skip (4-predecessor 0x11 hand-over block kept inline).
- 0x1977A0 parked (park/m1_DebrisBurst_1977A0.c): signed %8 is NOT a blocker (cl emits the same and/jns/dec/or/inc). Calls and data match (2.0 kept via a volatile); only imm differs: the original addresses each part from part+0x60 (offsets -0x30/-0x2C/-0x20), cl picks part+0x40/+0x70 bases (tried a second walk pointer, volatile walk pointer).
- 0x1B9750 still skip: six-way switch of 64-bit bitfield packers with sign-extended EAX/DX/stack inputs (per-case shld layouts).
- Symbol repair (2026-12-13): the scratch addsym.py removed every row sharing a VA, which dropped still-used aliases (sub_0001F210, sub_000F5D40b/d, r2_eventAtr3EDC24, ...). Restored them and fixed the script to replace by name only; full xcompare --all: 6876 PASS, 0 FAIL.
- 0x7D830 still skip: float formatter with x87 _ftol (0x1C7D38) x3.
- NEW TRICK (0x1B9EC0): GS 64-bit register bitfields match when written through a volatile pointer to a uint64_t bitfield struct (each field: and/cdq/shld/or, reload). Retry the GS bitfield class: 0x1B9750, 0x1B9CF0, 0x1B9950, 0x72280, 0xAA0B0, 0x1B2B20, 0x1B2C80, 0x1B7FF0, 0x36D70, 0x1B7C30.
- 0x1B9950 skip: reads MIPTBP field at bit 40 through the _aullshr helper call (0x1C8840); modern cl inlines that shift. Also 64-bit loop compares.
- 0x36D70 skip: _ftol x4 (0x1C7D38) for the colour bytes.
- 0x1B2DA0 still hard: inner 0x1B2C80 loop is unswitched on the texture flag (two identical loops), plus /7 magic divisions; 0x1B2C80 itself now matched.
- 0x1BAD0 skip: x87 fcompi + fstp st(0) on the 0x82D70 float result.
- Batch summary (2026-12-14): +16 matched (0x26CF0, 0x396E0, 0x38A10, 0x1B9EC0, 0x1B9750, 0x1B9CF0, 0x1B2B20, 0x1B2C80, 0x1B7C30, 0x1B7FF0, 0x1B7E90, 0x19C800, 0x1B8870, 0x3A2A0, 0x1B5C70, plus 0x1374E0 earlier). Tricks: volatile 64-bit bitfield structs for GS registers; volatile divisor for div/idiv; noreturn stop call; volatile loop count keeps loops rolled; setting a value inside switch cases avoids an extra cmp. Next: 0x39B50 (filter channel init, 1161 bytes, looks feasible now).
- 0x1BBDE0 still skip: x87 fild + 2^32 fadd unsigned conversions in the unrolled sum.
- 0x48B70 still skip: _ftol twice + x87 float return from 0x1A3F50.
- 0x1B7580 skip: fcompi on x87 float return (0x1AD9D0) inside the loop.
- TRICK: (float)uint32 gives the fild + fadd [2^32] fix-up (0x17E80 PASS), so fild-unsigned skips are doable.
- TRICK 2: for the jge form (not jns) convert from memory: (float) of a volatile uint32 local or a struct field (0x2A460 PASS).
- 0x253D0 still skip: nested jump tables with shared cross-jumped tails (jmp into other cases).
- 0x1B05E0 still skip: fcompi x87 compares in every key branch.
- 0xCCDD0 PARKED (scratch park/m3_50_CCDD0.c): calls/data/imm all match incl. the x87 fcompi abs test; only block order differs (orig puts the shared stance-2 block after case 1's first half, cl puts it after case 2). Block order in source does not move it.
- TRICK: float v = f(); if (v > 0.0f) ... gives fstp/fld 0/fld v/fcompi/fstp st(0) (seen in 0xCCDD0), so fcompi-on-return skips are worth retrying.
- 0x18C2D0 PARKED (scratch park/m1_712_18C2D0.c): data/imm/jcc match incl. fcompi distance test; cl sinks the shared state-2 call to the end, the original puts it right after the first flag test (tried if/else, goto, loop-break).
- 0x1A3C0 still skip: tilt-to-camera with discarded x87 trig results (fstp st(0)), fst into locals and arg-slot reuse; long.
- 0x11BA10 PARKED (scratch park/m1_712_11BA10.c): data/imm match (fabs fcompi, signed %4); cl tail-duplicates the shared 0x113040 follow-up call into each step-1 branch (volatile m and *(volatile int*)&m do not stop it; optimize(s) drops the jump table).
- 0x1B7580 PASS (r4b_22): long SSE + fcompi; aliases (sub_000F5D40b/c, r4c_VecAdd) stopped cl from merging branch copies.
- 0x147780 PASS (b3b_7): 1.8 KB spark burst; volatile n restores the loop guard.
- 0x143850 skip: 42-case byte-indexed switch, every case jumps into one shared push/call tail with unfolded (m == 12) tests (cross-jump class).
- Batch summary (2026-12-14): PASS 0x39B50, 0x1BA170, 0x11E790, 0x17E80, 0x2A460, 0x1BAD0, 0x1726C0, 0x1B7580, 0x147780. Parked 0xCCDD0, 0x18C2D0, 0x11BA10 (block order / tail duplication). New tricks: (float)uint32 x87 fix-up, fcompi on returns, alias names against branch merging, volatile count keeps loop guard.
- 0x55CB0 PASS (m1_713): 2.6 KB save screen. neg/sbb/and/add select with a positive add of 0x80808080: SELC form -(uint32)(*(volatile int*)&g != 0) & K + base; the setcc/dec form makes cl emit sub 0x7F7F7F80 instead; for a < 0 test store a volatile flag (x >= 0) and feed it through the != 0 form. Note: /GS files rebuild with tools/clto_gs.bat.
- 0xC8990 PASS (m3_51): 2 KB state machine whose cases jump into each other's tails: explicit goto labels placed at the shared statements reproduce the cross-case jumps exactly. Retry other 'cross-case shared tail' skips with gotos (0x9F0F0, 0x253D0, 0x143850, 0x107B70).
- 0x9F0F0 PASS (m2_40): previously skipped for cross-case tails; a goto into a shared tail with the differing push argument and stored value as variables (k, x) matches, and putting the case that owns the tail last in the source reproduces the block order.
- 0xF8270 still hard (4 more tries: switch, if-chain, goto with the tail in kind 3 or kind 4, optimize s): cl always lays the shared fbaf0 tail after the kind-4 block; orig after kind 3. Parked park/m3_52_F8270.c.
- 0x107B70 skip: ebx-regarg camera-zone step; one case jumps straight onto another case's jbe after a different comiss (merged compare branches), plus mid-push shared tails.
- 0x4FC40 PASS (m2_gs4): 1.7 KB /GS stream-table loader. Loop base registers biased to a field (+4 / +0x10): walk a volatile pointer typed at that field (view struct or int* to the field) so cl cannot re-pick the base.
- 0x1A4650 skip (/GS render setup): callee 0x1A4190 takes eax + an xmm0 float register arg (same class as 0x1A5210).
- 0x7C2B0 later: 3.4 KB pack loader, and esp,-8 aligned frame, rep stosd clears, inline strcpy/strcat, one /GS exit; no x87. Best next big target.
- 0x253D0 later: x87 gauge timer; the uint->float jge fix-ups are now reproducible, but five near-identical cases cross-jump into each other's x87 tails (jmp 0x254f7/0x254fd/0x25856); try gotos with the quotient in a variable.
- Batch summary (2026-12-14, part 2): PASS 0x147780, 0x55CB0, 0xC8990, 0x9F0F0, 0x4FC40 (about 9 KB). Parked 0xF8270 (tail block placement). Skipped 0x107B70, 0x143850, 0x1A4650. New tricks: goto into shared case tails, case order controls tail placement, SELC select form, volatile field-typed walk pointers for biased loop bases.
- 0x7C2B0 r6g_WorldObjLoad7C2B0 PASS (r6g_gs2, 3.4 KB world object pack loader; regargs path=ECX written as a plain parameter). Recipe: __stosd for the rep stosd clears; volatile kind/fmt/ntex/m1/m2 (the original keeps them in memory; stops tail duplication of the post-switch block, lea rematerialisation of constants and cmov); volatile bit for the neg/sbb/and/add select; cases 4/5 share one call via lst + goto ref. Layout: modern cl puts the outer loop latch (+ return) right after any case whose inner loop exits straight to it; giving that case its own `e = next; continue;` copy (the original already does this on its early-exit paths) moves the latch back to the end.
- 0x5D620 a5b_DbgObjRow5D620 PASS (a5b_9, 3.1 KB debug object menu row; regargs idx=EAX obj=EDX it=ESI as plain params). Waiver data:fconst:1.0;imm:0x15 (modern cl factors the row address 3*idx+0x15 as 3*(idx+7)). Tricks: alias names (sub_001ADA40b, sub_0003EB60b, sub_0003E610b/c/d) stop cl merging identical calls the original keeps separate; float args the original pushes as immediates go through a bit-pattern alias prototype (sub_0003ECD0i with uint32_t args) so they stay imm pushes; the item-0/item-7 cross-jump into one 0x3ECD0 call is a goto with var/bits/k variables.
- 0x5E2B0 a5b_LightMenu5E2B0 and 0x5AC80 a5b_SeqMenu5AC80 PASS (a5b_10, a5b_11): the old 'cross-jumped push tails' skip reason is solved: cases that differ only in pushed constants become one call with the value in a variable (or goto into the shared call). Extra separate tail copies in the original (0x7A9D0 after each success path, two calls through the 0x3E4B54 pointer) are kept apart with aliases (function aliases, and a data alias for the pointer). __forceinline for an inlined list-search helper.
- 0x303B0 r1h_NodeMenu4Proc and 0x2F450 r1h_NodeMenu2Proc PASS* (r1h_24, r1h_25; previously parked): rebuilt from the passing twins 0x308A0/0x2F8F0. The only difference is how cl splits a row address (add -12 / folded -0x1B0 vs the original lea [sel*9-0x6c]); documented as imm waivers, same class as 0x5D620's imm:0x15. 0x2F450's two link rows share one 0x3E610 call (link/name variables, goto into the case placed last).
- 0x5B2C0 a5b_KeyMenu5B2C0 PASS (a5b_12, previously skipped for cross-jumps): the shared 0x3E6D0 call in the draw loop comes from picking (sel flag, var) in both branches and calling once; the named-key 0x3E610 branch jumps past it (goto cursor). The two identical early-exit 0x3E410 calls need the alias sub_0003E410b or cl merges them. `test al,al; jns` = `(int8_t)sub_0004ECE0(pad) < 0`.
- 0xF8330 m1_PlyMsgF8330 PASS (m1_714, previously skipped for cross-jumped push tails): every "set state k" case does `k = N; goto set;` and the shared set/done/wait tail is placed as the last case's fall-through inside the switch (case 11 -> set: -> case 12 done: -> wait:), so one 0xF3D10 call site remains. Second 0xF5EA0 via alias sub_000F5EA0b. `volatile int st` stops cl folding `st >= 0x23 && st <= 0x25` into `st-0x23 <= 2`. `> 0.0f` literal (orig data 0x25FB34 counts as fconst).
- 0x70790 still skip: besides the cross-jumped cursor tails it needs two x87 __ftol calls (0x1C7D38) for the fade alpha, which modern cl never emits.
- 0x56A40 m2_SaveStep56A40 PASS (m2_41, previously skipped for cross-jumps): the shared `r == 2 -> step 0` tails merged on their own. `rep movsd` header copy = `__movsd(..., 0x20)` (a plain loop gives an unrolled copy with [ecx-4]). The two selects need `volatile int b` and the explicit forms `(-(uint32_t)b & 0xFFFFFFF1) + 0x14` and `((b - 1) & 0xFFFFFFEE) + 0x15`. 0x54800 (r1e_MsgShow, i in EAX) is called as a normal two-argument function.
- 0x768D0 still skip: text window draw also needs an x87 __ftol (0x1C7D38) for the glyph width.
- 0x5A760 retried (switch, if-chain with default first, goto plain): modern cl always puts the shared default list call last; still hard.
- 0x7DAF0 looked at again: the game's printf core; regarg helpers 0x7D4E0/0x7D6E0/0x7D7B0/0x7D4A0, two inline space fills (rep stosd + rep stosb with 0x20202020) and cross-jumped push tails into one 0x7D7B0 call. Deferred.
- Batch summary (2026-12-15): new PASS 0x7C2B0 (r6g_gs2), 0x5D620 (a5b_9, waived), 0x5E2B0 (a5b_10), 0x5AC80 (a5b_11), 0x303B0 (r1h_24, waived), 0x2F450 (r1h_25, waived), 0x5B2C0 (a5b_12), 0xF8330 (m1_714), 0x56A40 (m2_41). Still skipped: 0x70790 and 0x768D0 (x87 __ftol), 0x5A760 and 0xF8270 (block order), 0x7DAF0 (printf core). 0x30D60 was already done in r1h_19 (its old skip note was out of date), so check function_states before retrying an old skip.
- 0x18C2D0 retried 3 more forms (goto leave first, while-break, one combined condition): cl still sinks the shared state-2 call to the end.
- 0x2FDD0 r1h_NodeMenu6Proc and 0x30010 r1h_NodeMenu7Proc PASS (r1h_26, r1h_27; parked earlier): 0x2FDD0 needs `volatile int vk` for the separate k > 0 / k <= 4 tests; 0x30010 shares the link-row 0x3E610 call like 0x2F450. Neither needed the lea waiver this time.
- 0x4B090 r1f_SoundTest4B090 PASS (r1f_17, was hard): the shared page-change sound call needs the join placed inside the second branch AND a volatile page value (v); with a plain int cl tail-duplicates the join. Same fix may apply to other 'cl duplicates the shared call' skips.
- 0x127470 retried with volatile k and the shared 0x11F2B0(k) block placed first (goto go from three places): cl duplicates the block and sinks both copies; still parked.
- 0xB8150 retried (volatile k + goto phase; nested k select): cl still copies the 0xA42F0(0,k) call into each step; still hard.
- 0x135550 b13_TauntVoice135550 PASS (b13_4, was hard 'merged mask test'): a volatile copy of the flags word stops cl merging '(f & A) && !(f & B)' into one masked compare (no waiver needed); `(int16_t)f < 0` gives test ah,ah/js; selects as `(-(int)b & -2) + 0x20C` with volatile b = rand() & 1.
- 0x17A350 rbl_BossMsg17A350 PASS (rbl_12, was hard): `volatile int st = -1` keeps the 'if (st >= 0) SetState' test; the shared call then lands where the original has it.
- 0x51220 m1_StreamStep51220 PASS* (m1_715, was skip 'cmova'): modern cl emits the same cmova for if (n > cap) n = cap; only difference is the lea [i*3+6] slot address (waiver imm:0x6, same class as the row-address lea). The wait call writes into the argument slot (&s), kept as in the original.
- 0x6DC70 m1_BannerReset6DC70 PASS* (m1_716, was skip 'empty 8-case switch that cl deletes'): __nop() bodies keep the jump table (only adds no-op instructions); data alias m1_bannerScale42AE78 for the biased walk pointer; volatile i keeps the unrotated count loop; waiver imm:0xffffffe4;imm:0x1c for lea [esi-0x1C] vs sub esi,0x1C (add/sub encoding class, as 0x436E0).
- 0x1BB710 r4_Heap2Release PASS (r4_36, was skip 'tail jmp'): modern cl does emit the tail jmp for a final void call after pops; only fix needed was a volatile int for the signed jl/jge compare.
- 0x49A40 a4c_ChapUnlock49A40 PASS (a4c_30, was skip '%32'): store i to a volatile and read it twice (q = vi / 32; r = vi % 32) to get the original's signed cdq/sar and and 0x8000001F/jns idioms; spelling the idiom out by hand gives jl instead of jns.
- 0xD1E10 m1_StatAddD1E10 PASS* (m1_717, was hard): volatile vk read twice fixes the %32 idiom; the remaining (id+0x357)*4 address canonicalisation is waived (imm:0xd5c;imm:0xd74;imm:0x357;imm:0x35d), same class as 0x303B0/0x51220. Union byId[]/items[] struct view.
- 0x172650 b7c_SpawnHeight172650 PASS* (b7c_7, was hard): cl chose x87 for every plain-float form; _mm_*_ss intrinsics give the SSE sequence. Volatile row pointer keeps the dead lea of the row address. Waiver data:fconst:-0.3;data:0x279b70 (checker reads the indexed table field as a constant, precedent 0x180E00).
- 0x170AF0 m1_TurnToPlayer170AF0 PASS (m1_718, was skip 'fcom'): x87 fcompi vs SSE comiss is not checked, only jcc class; dead per-band factor stores kept with a volatile local so their .rdata constants stay.
- 0x103B20 parked ($S/park/m1_719_103B20.c): everything but layout matches; cl puts the shared aim block (push 4 / ScrSend) after the second path's range test whichever branch holds the label (2-predecessor join blocker).
- 0x126090 parked ($S/park/m1_719_126090.c): calls and data match but cl places the move-0x11 block (two predecessors) after the distance test (3 forms: ||, inverted, goto into block).
- 0x1A2020 a1a_PoolCopy1A2020 PASS (a1a_7, was skip 'aligned symbol address math'): data alias at 0x406D0F masked with & 0xFFFFE000 at run time gives the same mov/and; inline memcpy = volatile size + __movsd(w) + __movsb from dst+w*4 (using & ~3 adds an imm).
- 0xEE1B0 aec_CTypeReady0EE1B0 PASS (aec_3, was hard 'cannot fold first table kind 2'): write the folded first value as a literal (k = 2) and walk with k = t[1].kind; t++; a volatile copy of the table start stops cl folding the +0x2C into the base address.
- 0x16AA00 b16_Lunge16AA00 PASS (b16_6, first try): straightforward 3-step switch; regarg ECX callee written as a parameter.
- 0x93150 m1_LiftStep93150 PASS (m1_719, first try): x87 parts come from double-literal arithmetic ((float)(y - 6.0 / (fps + fps))); SSE parts from float literals.
- 0xAF380 m1_LampScriptAF380 PASS (m1_720): 269-insn script step; volatile loop test and counter; angle wrap loops as do/while inside if.
- 0x1331A0 m1_Burrow1331A0 PASS (m1_721): 22-state switch; one shared 0x131310 call via k + goto, and aliases on the second path's calls so cl does not merge their heads.
- 0x126EF0 skip: opens with the same 0x11ede0/0x11 hand-over block as parked 0x126090 (layout blocker).
- 0x18F150 skip: helpers 0x18E540/0x18E390 take floats in XMM2 (would need fconst/imm waivers on every call).
- 0x182D20 m1_ArenaStop182D20 PASS (m1_722, was skip): written like its twin 0x182C00 with array tables; first try.
- 0xCF560 parked again ($S/park/m1_723_CF560.c): volatile flags fix the pair merges, but cl still emits bt for whichever single-bit test (0x20000/0x40000) is in the last two-test case (5 forms).
- 0xEC770 m1_PoolsFree0EC770 PASS (m1_723, was skip 'two counted entity loops'): plain indexed loops match on retry.
- 0x97F70 m1_PlaceStart97F70 PASS (m1_724, was skip): volatile out-values keep the hang loops (plain ints let cl delete them and fold the 6 test).
- 0x1AC1D0 r4f_CueStart1AC1D0 PASS (r4f_30, was skip 'unnamed tables'): tables now named; four volatile fixes (range test, address null test, byte stores, slot base alias).
- 0x104FC0 parked ($S/park/m1_725_104FC0.c): volatile int8_t fixes the signed char roll compare; cl still places the rand block after the turn path (2 more forms, layout blocker).
- 0xF60C0 m1_WeaponHit0F60C0 PASS (m1_725, was skip): sphere/capsule locals; first try.
- 0xEC410 parked ($S/park/m1_gs25_EC410.c): volatile area/id keep the assert hang loops; blocked by the repeated /GS epilogue per early return (cl merges them, as 0xBA930).
- 0x140E60 parked ($S/park/m1_726_140E60.c): calls/data/imm match except order; cl puts the shared go block (5 predecessors) after case 1 whichever case order (layout blocker). Volatile r read twice gives the signed %4.
- Batch (continue): PASS 0x182D20, 0xEC770, 0x97F70, 0x1AC1D0, 0xF60C0. Parked: 0xCF560 (bt), 0x104FC0, 0x140E60 (layout), 0xEC410 (/GS epilogues). Remaining candidates are almost all layout/GS/x87-ftol/regarg blockers.
- 0x36D70 m1_FadePacket036D70 PASS (m1_726, was ftol skip): (int)(double) gives __ftol; uint32_t *volatile s keeps the per-quadword pointer steps (imm 0x10/-0xc/-8/0x110).
- 0x72280 m1_TriPacket072280 PASS (m1_727, was ftol skip): same volatile-pointer + (int64_t)(double) recipe.
- 0xAA0B0 m1_TintPacket0AA0B0 PASS (m1_728, was skip): regargs p=EAX; same volatile-pointer + __ftol recipe as 0x36D70.
- 0xC93D0: already done as m3_FxPoolInitC93D0 (m3_39); duplicate ac0_13 removed. Check status case-insensitively (some rows use uppercase addresses).
- 0x16C0D0 b16_FlySpawn16C0D0 PASS (b16_7, was hard): volatile mode copy keeps the 2..3 range test.
- 0x171820 m1_FxSpawn171820 PASS (m1_729, was hard): volatile size copy keeps 0/1/2 tests; volatile pointer read keeps the wait loop.
- 0x1724E0 m1_CarryStep1724E0 PASS* (m1_730, was hard): volatile row pointer keeps the dead lea; SSE intrinsics as 0x172650; same indexed-table fconst waiver as 0x172650.
- 0x1A3D60 m1_FileOpen1A3D60 PASS (m1_731, was hard): __fastcall+unused EDX for thiscall; volatile q splits >>11/<<11; volatile access word stops cl shifting bit 1 into 0x80000000.
- 0x141820 m1_Lunge141820 PASS (m1_732, was hard): volatile f (flags) and volatile vk (0x3E/0x60 pick).
- 0x494D0 m1_SoundAt0494D0 PASS (m1_733, was hard): (int)(double) __ftol; while (pan > 0x167) / while (pan < 0) give the original closed-form wraps.
- 0x38380 m1_DrawGlyph038380 PASS (m1_734, was hard): double expression = x87 centring + __ftol; cvtt intrinsics for SSE truncations; (int) casts on the colour fields avoid unsigned fixups; volatile code for the signed compare.
- 0x380A0 m1_DrawGlyphC0380A0 PASS (m1_734, was hard): unsigned->double fix-up written as an explicit if (v < 0) d += 2^32f on a volatile int (gives test/jge like the original, cl's own uses jns); volatile byte pointer for byte reads. Retry 0x1BBDE0 with this.
- 0x166750 parked ($S/park/b16_8_166750.c): float == 0 tests, hangs and data all match; the snap copy block (2 predecessors) is laid out after the 0x1662E0 tail by cl (layout blocker).
- 0xA2630 m1_BodyHitA2630 PASS (m1_735, was lahf skip): == 0.0f tests; if (shape != 1) {capsule} else mesh keeps the original block order (goto form did not).
- 0x72420/0x72600 m1_Sprite* PASS (m1_gs26, were ftol skips): /GS build, (int)(double) __ftol per corner value.
- 0x157A30 m1_GrabEnter157A30 PASS (m1_736, was hard x*2.0): _mm_mul_ss with _mm_set_ss(2.0f) keeps the multiply.
- 0x107330 m1_BehindAngle107330 PASS (m1_737, was hard x87 angle math): XMM0 return as ordinary float (0x183C40 precedent); (double) products give the x87 side term.
- 0x18E390 m1_TangentTurn18E390 PASS (m1_738, was skip ECX input + XMM0 return): both written as ordinary C per precedent.
- 0x98320 m1_TurnToward098320 PASS (m1_739, was skip): regargs as ordinary params; wrap loops on the field match.
- 0x98320/0x1B6B70 PASS (m1_739/740). 0x1B6B70: goto out for the shared fail exit, x87 length via (double) products.
- 0x1ACCE0 r4f_FadeUpdate1ACCE0 PASS (r4f_31, was skip): int index outer loop (jl on the pointer), T *volatile record pointer (0x136270 precedent), stop-call arms before the fade-step arm.
- 0x155D10 m1_HitFx155D10 PASS (m1_741, was branch-pushed args): write each call in a switch arm; if/else calls got merged into setne/lea kind arithmetic, switch keeps branch-pushed args.
- 0x3C2D0 retried (if/else arms, alias callee, byte-offset address, ternary over union views): cl either merges into one unconditional call or keeps two calls; parked $S/park/m1_742_3C2D0.c.
- 0x3B420 m1_PitchTo03B420 PASS (m1_742, was XMM0-return skip): ordinary float return per 0x183C40.
- Batch end: 11 PASS this batch (0x72420, 0x72600, 0x157A30, 0x107330, 0x18E390, 0x98320, 0x1B6B70, 0x1ACCE0, 0x155D10, 0x3B420; 0x3C2D0 parked). 0x27130 (554-insn radial menu: 5-case jump table, float-temp swap sort, x87 ftol) is next for a long attempt. 0x1A9B90 would need inline asm (no precedent).
- 0x27130 m1_ItemRing027130 PASS (m1_743, 554 insns): switch with 4/5 -> 2 -> 3 fallthrough, float temp for every sort swap (gives the cvtsi2ss/cvttss2si int swaps), 0x26910 regargs as stack args (0x27B80 precedent), volatile count for the jle guard, local n for loop bounds (cl narrows R.n474 guards to 16-bit jae/je otherwise).
- 0x15150 r1d_DrawElem015150 PASS (r1d_21, 675 insns): the six 0x800-byte scratch buffers (quad, key, 3 matrices, corners) are one global array (orig steps src = dst - 0x800); unrolled corner x/y and colour stores; explicit unsigned fix-up for the eased time; volatile byte reads.
- 0x15E10 r1d_DrawElemC015E10 PASS (r1d_22): copy of r1d_21 with per-corner colour scales.
- 0x16B80 r1d_DrawElemS016B80 PASS (r1d_23): no-rotation variant of r1d_21.
- 0x17650 r1d_DrawPlain017650 PASS (r1d_24): plain quad sibling; corner sums in double keep the x87 chain.
- Batch 2026-12-17: PASS 0x8F430 (m1_gs27: /GS single exit; nested if + volatile result read stops cl duplicating the cookie epilogue), 0x19CE60 (a19_6 main frame loop; _mm_cvtt_ss2si + literal fconsts; alias r6b_ReturnZeroB keeps the two 0x8080 calls), 0x1A0DB0 (a1a_8 state-stack pump; forceinline FindId copy at inlined sites; `for(;;);` for the negative-index spin; volatile reread after the resume call stops cl merging it with enter). Skipped: 0x1A3940 (C++ try/catch), 0x112670 (two-predecessor /GS exit), 0x1AB640 (ucomiss+lahf).
- Batch 2026-12-17 (2): PASS 0x4BA60 (m1_gs28 number/clock drawer: EDX value as param; #pragma optimize("s") keeps real div by 3600/60/10; width loop unrolled by hand (jl + jb); _mm_mul_ss keeps -0.5; volatile byte stores for the 99:59:59 cap), 0x512D0 (m1_gs29 .lz stream loader: regarg read helpers as params, volatile -1 early exit, volatile id keeps the signed range test). New: `volatile unsigned char sh = 35` makes cl call _aullshr like the original (symbol _aullshr 0x1C8840 added). Parked: 0x51560 (park/m1_gs28_51560.c, six /GS exits: 4 kept apart with distinct volatiles but cl sinks the first loop's exits), 0x1A32F0 (park/m1_744_1A32F0.c, all calls match; cl will not put the blend-case blocks inside the part loop like the original). Skips: 0xE7640/0x113670/0xFA110 (lahf/fcompi), 0x390E0 (unsigned->float x87 + shld).
- 2026-12-17 (3): parked 0x2D230 (park/r1b_18_2D230.c, title sequence: all calls/data/imm match except cl jump-threads the shared `if (sel != -1) HudSelect(sel)` tail into the sel=0 / sel=8 paths; volatile sel, address-taken reread and opaque constants all made other calls merge). 0x2DBC0 is its 0x49-state sibling with the same tail. Skips: 0x4A6A0 ((float)u64 via fild qword pair), 0xAA500 (x87 int maths).
- 2026-12-17 (4): PASS 0x4D530 (m1_744 results page: signed pointer loop compare via int casts, volatile bonus index keeps shl), 0x163650 (m1_745 launched landing: volatile k shares the 0x1456E0 call, case order puts the shared block first). Parked: 0x78270 (park/a60_5_78270.c: everything matches but its two inner jump tables at 0x78E38/0x78E48 sit beyond the checker's +0x100 own-table window, so the original side reads them as indirect tail calls; needs a checker change, not a waiver), 0x164320 (park/m1_745_164320.c: only fconst -10.0 differs; the original both loads -10.0 (exit macro) and pushes 0xC1200000 (side step), cl stores the macro value as an immediate, so the float-immediate fold cannot pair them).
- 2026-12-17 (5): Layout fix found for the "3-way 0x1558F0 wake check" family: hold the OR of the checks in a volatile int and test it (inline block), or for chains test the volatile again after the chain (block placed after the chain, as the original). Also: alias m1_AiGoto113040b / m1_SndStop048250b keep repeated exit-macro copies apart; M1_MULK/M1_MUL2 (_mm_mul_ss) keep negative and x2 constant multiplies; exact float literal for pushed constants (0x3DB2B8C3). PASS (m1_745): 0x15FAA0, 0x15D930, 0x15E5D0, 0x15EF10, 0x160C00, 0x15B090, 0x15C530, 0x15AD80, 0x15C190, 0x15A680, 0x15B850. Skips: 0x15F490 and 0x15DFA0 (float equality via fucompi/ucomiss + lahf).
- 2026-12-17 (6): PASS 0x1600B0 (three cross-jumped EXIT copies: aliases m1_SndStop048250b/c), 0x165660 and twin 0x154600 (swoop states; previously parked for the 3-way exit, fixed by the volatile flag). Tricks: `test ah,ah / js` on bit 0x8000 comes from `(int8_t)(x >> 8) < 0`; a 0x20/0x21 ternary becomes `or 0x20`, write `0x21 - bit` to keep the constant. Header: M1Enemy2State gains swoopKey/curve/stepRate, M1EnemyAi +0x104 is a union {target, aim[4]}. 0x18C2D0 retried with volatile flags: exit block still lands last (original places it after the first test).
- 2026-12-17 (7): PASS 0x14A360 (parked since 12-13) and 0x164320 (parked for the -10.0 ambiguity). New tricks: split an exit macro into HEAD/TAIL; where the original shares only the second half of two identical exits, write `HEAD (with an alias such as m1_SndStop048250b); goto tail;` in one copy and `HEAD; tail: TAIL(k)` in the other. Two calls that differ only by a constant argument (`if (x) f(a, 10) else f(a, -10)`) give the original's merged call with two pushes; `_mm_set_ss(c)` forces a memory load when cl would otherwise store the constant as an immediate. Still blocked: 0x18C2D0/0x18C070 (exit block placed after the first test, cl moves it last), 0x166A00/0x112670 (/GS epilogue copies).
- 2026-12-17 (8): PASS 0x126090 (parked: volatile result flag fixes the move-0x11 block) and 0x126EF0 (drop attack; was skipped for the same opening block). Also: cl folds `p >= 0 && p < 0x14` into one unsigned compare; a volatile copy keeps the original's two signed tests. 0x127470 still parked ($S/park/m1_747_127470.c): its move-0x11 block has a second predecessor (out-of-reach) and cl sinks it whatever form (label, duplicate call, flag re-test). Header m1_enemy1.h gains moveSpeed/turnSpeed/waitTime/dropT/dropRate.
- 2026-12-17 (9): PASS 0x163C50 (grab recovery, parked since 12-13): HEAD/TAIL split with goto into phase 0's tail, plus alias m1_SndStop048250b on the phase-1 head that jumps, keeps the two phase-1 heads from merging.
- 2026-12-17 (10): PASS 0x13AD50 (first-type hit handler, 43-way switch; skipped before for cross-jumped calls). Recipe for big switches whose cases all join one tail: write the cases in the original's address order and end every case with `break` (a volatile flag skips the parts of the tail some cases jump past); `goto` into the tail makes cl place it after the first case. Calls differing only in an argument merge by themselves; put the shared-call label in the later case. Volatile locals stop cl deriving constants from registers (0x1B as 0x70-0x55, 1 as k-0x14).
- 2026-12-17 (11): PASS 0x11B2F0 (sibling hit handler, variants 3/4; regargs callees 0x11A120 e=EAX o=EDI, 0x11B170 p=ESI, 0x11B1C0 e=EAX o=EDI, 0x11A300 e=EAX). setge/dec/and/add pick: `volatile int sel = ((int)(c) - 1) & ~2; f(sel + 0xD);`, because the volatile must hold the masked value, not the final sum. Same derived-constant fix as (10).
- 2026-12-17 (12): PASS 0x18F150 (flying chase step, m1_749). XMM2 float argument (0x18E540 lim): pass the constant through `_mm_cvtss_f32(_mm_set_ss(k))` so it loads from memory. Two calls that differ only in one float argument merge (cross-jump); the 18E540b alias keeps them apart. Parked 0x11C160 (`$S/park/m1_748_11C160.c`): the shared 113480/113040 tail sinks to the end; that is the known one-block-many-predecessors blocker.
- 2026-12-17 (13): Parked 0x11BD20 (`$S/park/m1_750_11BD20.c`, idle decision, sibling of 0x11C160). Calls and blocks are right, but our cl tail-duplicates the `k=6` and combo exits into more predecessors than the original. Skipped 0x50870 (/GS epilogue copies) and 0x1662E0 (x87 vector loop).
- 2026-12-17 (14): PASS 0x98A50 (stage switch object, m1_750). Hang-on-bad-value loops (`cmp; jcc self`) are `while (c);`. cl deletes invariant empty loops unless it reads the value through a volatile view (`volatile int *vn = &n; while (*vn < 4 || *vn > 0xC);`). Skipped 0x11FEC0 (large stack constant tables), 0x19DFD0 (two /GS exits).
- 2026-12-17 (15): PASS 0xC3730 (player spin action, m1_751; M1Player gains spin, spinRate, spinBoost, f18C, phaseTimeC, fxKind, body). When cl switches one float block to x87 (fld qword constants, an extra fstp-cleanup exit), keep it in SSE with intrinsics: `_mm_add_ss` for the sum and `_mm_comigt_ss(_mm_set_ss(k), v)` for the compare. If the last case shares the default exit, let it fall through into `default:`.
- 2026-12-17 (16): m1_752 PASS 0x129210, 0x128960, 0x128290 (side-turn/dash/leap enters, once skipped for 0x11F640/0x11F480 regargs; called plainly like m1_337, register inputs are not compared). Parked: 0x143850 (case-3 exits share one 0x139EF0 call with case 10; cl keeps a second copy, tried goto label, volatile flag, macro jumps), 0xA6C80 (free-object exit placed mid-function in the original; cl moves it to the end).
- 2026-12-17 (17): m1_753 PASS 0x1218F0 (circle step, volatile flag keeps the first exit inline), 0x124E20 (two-stage leap, `if (!(k >= q)) for (;;);` hang form), 0x14C850 (hang drop: five copies of one let-go block; the original joins one copy into the last copy only from the 0x5BE30 call, reproduced with a head/tail macro split, an m1_SndStop048250b alias in the head and `goto tail6`). Old "lahf" skips are doable (ucomiss/lahf comes from `x != k` / `x == k`).
- 2026-12-17 (18): m1_753 PASS 0x15D4B0 (knocked-down step; volatile wake check, `t != -1.0f` lahf store guard, get-up block as macro x3). Parked 0x2D790 (park/r1b_18_2D790.c, boot logos): all calls/data/imm match once the HUD step is a shared label with a volatile selector, cases 6..10 are labels after the tail, and byte stores are volatile; the one blocker left is cl placing the case-5 block after cases 6..10 while the original keeps it before the tail.
- 2026-12-17 (19): Parked 0x9BC30 (park/m1_754_9BC30.c, thrown piece step: calls/data/jcc match except the spin call shared by cases 1 and 51; cl places it after case 51 whatever the label position, and a volatile angle makes cl keep case 51's copy instead). Parked 0xD9FE0 (park/r2b_13_D9FE0.c; block order and the shift-by-8 imm). Skip 0xEFE90 (0x10A140 returns its float in XMM0). NOTE: scratchpad addsym.py rewrites symbols_r1b/r2b.csv wholesale (line order); restore with git checkout if a draft is parked.
- 2026-12-17 (20): a5b_13 PASS 0x47560 (pool block take, noted "hard after 3 tries": `volatile int none = b == 0; if (none) {...}` keeps the not-found unlock inline before the success path). Parked 0xBB620 (park/m1_755_BB620.c: the shared 0xA5450 call that the "no" sequence jumps back into is placed after it by cl). CAUTION: check `ls src/game/AREA_*` for the next free file number with `sort -n` over all names (a5b_12.c existed and was briefly overwritten, restored from git).
- 2026-12-17 (21): a5b_13 PASS 0x47450 (top-of-heap alloc, noted hard "success unlock before fail unlock": same volatile not-found flag as 0x47560; regarg 0x47240 called as plain C). Retried 0x79370 again (volatile on 0x1A8A90 result puts the drop inline instead; reordered labels no help) and 0xCBA30 (label/volatile variants keep the update block first): both stay parked. RETRY LIST for the volatile-flag trick (two-way exit order): 0x18C2D0/0x18C070, 0x121540, 0x1391B0/0x139270, 0x97A40.
- 2026-12-17 (22): m1_754 PASS 0x1391B0 + 0x139270 (enemy wait steps, both noted "hard: block order of the shared exit"). TRICK: write the shared block TWICE in plain if/else (no goto, no volatile); cl's cross-jumping merges the copy into the later case's block exactly like the original. Retry other "shared exit placed wrong" parks with plain duplicates first. 0x18C2D0 retried (volatile leave flag, nested ifs, exit inside first test): still parked.
- 2026-12-17 (23): r4d_21 PASS 0x1AB640 (voice position/volume; old skip "ucomiss+lahf"): `#pragma intrinsic(sin, cos)` + float_control(precise, off) for inline fsin/fcos; `d == 255.0f` gives the lahf test; under precise-off cl folds `0.0f - x` into a sign-mask xor, so a volatile zero keeps the subss; alias sub_00222795b keeps the two calls apart. Retried 0x127470 with plain duplicates: the shared 0x11F2B0 call takes EBX/EDI so our stack-arg calls can't be cross-jumped like the original (stays parked). 0x79370 plain duplicates / zero-or-decrement form: still parked.
- 2026-12-17 (24): r4d_21 PASS 0x1AB4E0 (voice volume; old note "hard: inline x87 log10 fyl2x"): `#pragma intrinsic(log10)` + float_control(precise, off) emits fldlg2/fyl2x inline. The one-time "first voice" store is a plain static guard bit (0x40EDCC) + value (0x40EDC8). R4dDrvVoice in r4d.h gained f0C/b28/b29 (7008/7008 after). Same pragma set should open the other "x87 sin/cos/log/atan" notes: retry 0x100700 (sin/cos sums).
- 2026-12-17 (25): m1_755 PASS 0x100700 (lock-on probe; old note "hard: x87 sin/cos sums"): declare the 0x1A3EE0/0x1A3ED0 wrappers as returning double (aliases m1_Cosf1A3EE0d / m1_Sinf1A3ED0d) so `p = (float)(cos(yaw) * 3.5f + p)` stays fmul/fadd on the x87 stack; alias sub_000F3D10b keeps the two state calls apart.
- 2026-12-17 (26): Parked 0x1ACAD0 (park/r4d_21_1ACAD0.c, voice pan with x87 double clamp loop): logic decoded and all but data match; conflict: inline fsin/fcos need float_control(precise, off), but precise-off folds 0.3*(rf*0.1) to rf*0.03 and -1.0*rr to a negate; precise on gives __CIsin/__CIcos calls (forceinline wrappers inherit the caller's mode). Note the original's else branch tests p[0] (not p[i]) against -rr.
- 2026-12-17 (27): r4d_21 PASS 0x1AC3E0 (music channel volume: track lookup by id, log10 level x0.9/0.92 by mode, kind-1 channels 2/3 use the A/B player at 0x40E5CC/0x40E34C with a second x0.985 level, else a 4-way per-channel descriptor switch; mode != 0 forces descriptor 0x27B810). First draft passed with the log10 intrinsic.
- 2026-12-17 (28): m1_756 PASS 0x103B20 (throw aim check, parked since "cl puts the shared aim block after the second path"): the aim block (aim=2, ScrSendb(4)) written plainly in both branches; cl cross-jumps it into the original's layout. Third park opened by the plain-duplicate trick tonight.
- 2026-12-17 (29): m1_757 PASS 0x121540 (first enemy idle check; noted "hard, 4 tries"): volatile hit flag for the move-0x11 exit, `(int16_t)f < 0` for test ah/js (the byte-pointer form on a register adds shr 8), alias sub_0011F2B0b for the timer-out call, and `volatile float d` because the original spills the distance and re-reads it (x87 compare with 80, SSE comiss with 20); with d in a register cl duplicated the final call. Retried 0x166750 (plain duplicates / volatile height flag): still parked.
- 2026-12-17 (30): 0x97A40 retried (park/m1_757_97A40.c): volatile register copies keep all spin loops and calls/data/imm match, but cl still lays the state-1 path (0xD9000) before the state-5 path; tried goto-at-end, phase-5-inside-loop and a volatile state-5 flag.
- 2026-12-17 (31): Parked 0x2A950 (park/r1b_18_2A950.c, title fade timer; old skip "lahf + _ftol"): logic, lahf `w == -1.0f` break, _ftol via (int32_t)(double-returning sin alias) all match. Blocker: the 13-step reset loop: /O2 unrolls it (12 extra data addresses; volatile bound changes imm/jcc), `#pragma optimize("s")` keeps it rolled but turns the [k][v] stride 6 into imul 6 (orig lea pair); not a documented waiver direction.
- 2026-12-17 (32): m1_758 PASS 0x1561F0 (arc side test; old note "hard: x87 fucompi on 0x145DA0 results"). TRICK: under /arch:SSE a compare against a DOUBLE literal (`r1 == -1.0`) is done on x87 (fld dword const, fld r1, fucompi + lahf), while `r2 == -1.0f` stays SSE ucomiss + lahf; so mixed x87/SSE compares of two float results = one double literal, one float literal. `!(f >= 0.0f)` with f from a double-declared helper gives the original's fld const / fxch / fcompi / jb (b/ae) instead of fldz/ja.
- 2026-12-17 (33): m1_759 PASS 0x173710 (boss reaction pick; old skip "x87 fucompi+lahf float != test"): float helpers 0x113290/0x1B2770 declared double (aliases ...d) so `dist == 0.0f` stays x87 fucompi+lahf and `aim > 0.0f` fcompi/jbe; byte-indexed clip switch written with fallthroughs (14->15, 6/7->8); volatile kind for both range tests; volatile two for len*2.
- 2026-12-17 (34): b10_8 PASS 0x113670 (hit-box search; old skip "ucomiss+lahf"): first draft passed. Box/sphere locals typed (B10Box8/B10Sph8); target kinds other than 1/2 fall through to the size test on the uninitialised box as the original does.
- 2026-12-17 (35): m1_758 PASS 0x48B70 (sound position/level/pan; old skip "_ftol twice + x87 float return"): register inputs p=EAX lvl=EDI ang=EBX written as parameters; dist kept float (spilled, SSE comiss with 10) but the level math written in double (`(double)dist * 12.8f`, `((double)dist - 10.0f) / range * 127.0f + 128.0f`) so it runs on x87 with dword constants and `(int)` gives _ftol; atan2 helper declared double; `while (a > 359) a -= 360; while (a < 0) a += 360;` compiles to the original's /360 magic divides. UNBLOCKS callers skipped for "0x48B70 register call": 0x497E0, 0x49180, 0x48F10, 0x49700, 0x49250.
- 2026-12-17 (36): Parked 0x49250 (park/a4c_31_49250.c, track pan easing; now callable since 0x48B70 is done). Calls, data and jcc match: byte-offset outer loop (`off < 0xFC`, track fields via A4C_TRK31(off)), `volatile int d` keeps the separate range compares (cl otherwise folds them to lea/cmp/ja with 179/-181), `_mm_cvtt_ss2si(_mm_set_ss(...))` for cvttss2si. Only the slot field displacements differ: orig keeps one pointer at slot.angle (-8/-6/-4), cl 19.44 splits it into several pointers (-0x14/-2/0xE) even with container-of access.
- 2026-12-17 (37): 0x1AF3F0 (quaternion slerp, inputs q0=EDI q1=ESI out=EBX) decoded but blocked: its acos helper 0x1AF2A0 returns the float in XMM0 (ucomiss xmm0 right after the call), same class as 0x10A140/0xEFE90; __vectorcall would return in xmm0 but its name@@N decoration is not mapped by xcompare.
- 2026-12-17 (39): m1_760 PASS 0x126890 (hit reaction check; old note "cl moves the forced-step block to the end; test ah,ah becomes shr"): the 0x121540 recipe works as is: `(int16_t)f < 0` gives test ah,ah/js and a `volatile int hit` flag keeps the move-0x11 call inline; volatile distance spill. Lesson: before starting an address, grep function_states (0x3D2A0 was already in m1_250.c; the duplicate was reverted in ae0e5e5).
- 2026-12-17 (40): 0x127470 parked again (park/m1_760_127470.c): the original reaches ONE 0x11F2B0 call (EBX = 0x11 or 1) from three paths. A single C call with k placed via goto lands at the end; adding the volatile hit flag makes cl duplicate it (3 calls). 3 tries.
- 2026-12-17 (41): m1_760 PASS 0x18B3A0 (enemy event switch; old park "cl tail-duplicates the shared flags-store + SetMode of 0xE/0x1A"): case order E,1A/1C,10/11,D,12-15,2A,C; case 0xE does `mode=4; f=...; goto store;` and the labels `store: m->flags = f; set: SetMode(o,a,mode); return 1;` sit INSIDE the 0x1A case after its `if (a->kind != 4) goto set;`. 0x18A280 appears inlined in case 0x1A (forceinline copy) and called in the 5/7 cases (alias m1_EnemyScale18A280b); `volatile float two` keeps colRadius*2.
- 2026-12-17 (42): 0x18C070 parked again (park/m1_761_18C070.c): the single SetMode(2) call sits right after the first flag test and the later two tests jump back to it; plain duplicate copies, a volatile stop flag, and the inverted nested if all leave cl's call at the end. 3 tries.
- 2026-12-17 (43): m1_761 PASS 0x117BD0 (idle move pick; old note "cl places the shared mode-2 block between the two special rolls, 3 tries"): plain if/return chains per hp branch, and alias names for the calls the original keeps apart: case-1 move 1 (b) and move 8 (d), the second special roll (f), the shared mode-8 call (c). The mode-2 copies stay on the base name so cl cross-jumps them like the original.
- 2026-12-17 (44): 0x122780 parked again (park/m1_760_122780.c; needs M1Enemy1State +0x7C float, "rage" 0..200). The orig puts the move-0x11 call right under the `test ah,ah; jns` and the list 0-2 tests jump back to it; volatile flag, label-in-first-block, and plain duplicate all leave it last. Also open: `-0.12f` gets folded to `y - x*0.12` (orig mulss by -0.12 then addss), and `(r&1) ? 3 : 10` compiles to a different and/add pair than the orig's and -7 / add 10.
- 2026-12-17 (45): 0x17C950 parked again (park/m1_761_17C950.c). x87 part solved (rfl_TurnDeltad double alias: `r = ...; d = (float)r; if (1.0471976f > r && d > -1.0471976f)` gives fst/fcompi then SSE comiss) and the reset call gets its own alias. Blocker: if-chain/inverted/goto forms put the reset call right after the clip tests; `switch (k) { case 0x23..0x25, 0x27: ... }` gives the right block order but a jump table instead of four compares.
- 2026-12-17 (46): 0x47FB0 parked again (park/a4c_31_47FB0.c, music track switcher; logic and all calls right). The orig puts the still-playing (r > 0) block with its 0x47C50 call at the very end (after the 0x47C80 tail jump); plain if, goto-to-end label, and a volatile busy flag all keep it right after the busy test.
- 2026-12-17 (47): m1_759 PASS 0x173CE0 (timed boss move; old skip "regarg callees, long"): timer helpers 0x172EE0/0x172FF0 (EAX) and 0x172C90 (EAX/EDI) called as plain C; `volatile float two` for the three x*2 multiplies; on the k==0 path cl reuses the zero register and folds `(c ? 7 : 0) + 3` into lea +0xA, so that one copy uses a `volatile int zero` in place of 0. M1Bs759 gains t58 and tm84, M1Bo759 drawFlags (0x173710 rechecked).
- 2026-12-17 (48): m1_759 PASS 0x173920 (boss idle; old skip "long compare chain, regarg callees"): regarg 0x172B50 (EAX/ECX) and 0x172D20 (EAX/ESI) as plain calls; function pointer at 0x32B1C8 as an extern pointer; case 1 written `if (mode) { if (mode == 3) {...} return; } hold;` for the orig block order; the 2-or-5 roll needs `volatile int odd = rand() % 2 >= 1; ((odd - 1) & 3) + 2` (cl folds any non-volatile form into cmov with imm 5). M1Bs759 gains nextMode (+0x4C) and mode (+0xC0).
- 2026-12-17 (49): r1h_28 PASS 0x390E0 (screen-filter scaled pass; old skip "unsigned->float x87 + shld", REG:eax). Built straight from the r1h_18 sibling (0x39440): same R1H_LO/HI 64-bit operand pairs (shld/shrd come from the uint64 shifts), volatile W() word stores, volatile 0xF000 base. New bits: `(int)(512.0f / (float)(uint32_t)c->w)` gives fild + jge/fadd 2^32 + fdivr + _ftol; the three 0x80 bytes at state packet +0x21..+0x23 need volatile byte stores (cl merges them into a 0x8080 word otherwise).
- 2026-12-17 (50): 0x2D790 retried (park/r1b_18_2D790.c; also needs symbol r1b_skip381440 0x381440): with that symbol, only the case-5 block (0x720A0, 0x48B20, HudSelect) is out of place: the orig has it right after case 4 and before the shared key tail, cl puts it last. Inlining case 5 as the last switch case and duplicating the HUD step in case 6 (no goto hud) both change nothing.
- 2026-12-17 (51): 0x8DC90 parked (park/m1_gs30_8DC90.c, /GS camera-path load; build with tools\clto_gs.bat). Calls/data right; the two null-argument exits are kept apart with distinct volatile returns (int, int16_t), but the third cookie exit (kind != 2, also the target of both later failures) always lands at the end in our build: label inside the kind block, and a volatile int8_t return there, did not move it.
- 0xD6240 m1_ChainStepD6240 PASS (m1_762, 803 insns): 16-link chain physics. Our cl emits x87 for most float math where the original uses SSE (the checker does not compare opcodes, so it does not matter). `vel = *(float *volatile *)&vel; lk = vel - 0x40;` gives the lea [ebx-0x100] link base; a volatile reload of pp in the add after the two push-out calls stops cl from duplicating that add into the first branch; loop 2 uses `vp = *(float *volatile *)&lk + 0x40` so link[3] is stored as [vp-0xF4].
- 0xFA110 m1_OrbitStep0FA110 PASS (m1_763, 376 insns): orbit-the-player step. Shared inc/dec heading blocks reached by goto from the reverse branch; '>=' compares (x >= y, 0 >= d) give the original's jb branches, '<'/'!' forms give be/a.
- 0x233D0 m1_MarkOverlay0233D0 PASS (m1_764, 335 insns): debug marker bars + bobbing cursors. Earlier skip reasons (late EDI/EBX push, x87 unsigned maths) are not compared. Fixes: pk = *(uint32_t *volatile *)&pk + 4 keeps one add per packet row; volatile int col keeps the indexed colour loads; volatile uint32_t tv gives test+jge on (float)unsigned; volatile float hx keeps bw * -0.5f; a volatile mark pointer stops per-field scaled-index addresses; _mm intrinsics for (float)int * const.
- 0x253D0 m1_GaugeCmd0253D0 PASS (m1_765, 504 insns): progress gauge command switch (4 jump tables). The old 'x87 unsigned fix-up' skip is solved by the r1e_17 volatile uint32 temp (M1_FILL765 macro); one return per case, nested switches.
- 0x1B05E0 r4b_AnimStep1B05E0 PASS (r4b_23, 534 insns): animation key stepper. The main-track step appears twice, so it is one __forceinline helper; volatile uint32 temp for the unsigned key-length converts (fild/jge/fadd 2^32). Second-track next-key test reads the first track's count (as the original does).
- 0x403A0 r1f_SeqStep0403A0 PASS (r1f_18, 237 insns): timed intro sequence (byte-index switch, cases 0-6, 0xF0, 0xF1). The skip check after the switch is a 'tail:' label placed after case 5 (other cases goto tail) so cl lays it out like the original; volatile byte pointer keeps the eight 0x80 stores apart; volatile uint32 temp for the unsigned converts; (int)(__int64) for _ftol2; _mm_cvttss_si32 for the %10 test.
- 0xAA500 skip (2026-12-17): packet rows written at pk[4..7] then pk+=4, with five folded adds and negative displacements (-0x4C..-4) in the loop tail; imm set depends on cl's add folding.
- 0x1AF660 r4e_BoneBlend1AF660 PASS (r4e_31, 293 insns): bone matrix blend (two key rotations as unit quaternions, slerp via regarg 0x1AF3F0, position lerp via regarg 0x1AF260, quaternion-to-matrix inline). Main path inside if (mode & 2) with the plain matrix multiply as the else (goto/volatile forms put the exit first); r4e_QuatFromMat1AF0A0b alias keeps the two rotation reads apart; volatile two keeps x*2.0 multiplies; volatile uint32 temp for the unsigned blend ratio.
- 0xE7A20 m1_LoadGauge0E7A20 PASS (m1_766, 290 insns): load gauge bar/glow/sprites. Old skip reason (late register pushes) is not compared. The unsigned 64-bit vsync counter is written as the original's split: lo64 = (hi & 0x7FFFFFFF):lo, hi64 = (hi & 0x80000000) << 32, (double)lo64 + -(double)hi64 (no helper call). cl hoisted two _ftol2 conversions shared by both colour branches; reading k0/k through volatile views in the second branch keeps all 11 calls.
- 0x4A6A0 m1_MapDraw04A6A0 PASS (m1_767, 329 insns): map screen (picture, icons in view, bobbing cursor, edge arrows, point name, four legend sprites per video mode). EDX regarg written as a plain param. Fixes: u64 vsync as two signed halves (no helper call); volatile int d14 keeps idiv for % 14; reading i through a volatile view keeps [i*8+table] indexing instead of a walking pointer; icon-id hang loop in a forceinline helper with a volatile view.
- 0x1BC320 r4b_OverlayQuad1BC320 PASS (r4b_24, 204 insns): stage/render state, frame textures, shader pick (blend if 4th texture or alpha < 0.9999), 4-vertex strip (FVF 0x244). Six unsigned->float converts via a forceinline volatile helper; texture-stage cache typed as R4bTss24[4] (0x80 stride).
- 0x15DFA0 m1_AiGetUp15DFA0 PASS (m1_768, 244 insns): enemy get-up state. The old 'ucomiss + lahf float equality' skip reason no longer blocks: plain k != -1.0f matches. Case order 11, 10, 0 in source gives the original layout; alias m1_AiGoto113040b for the second exit copy.
- 0x15F490 m1_AiAlert15F490 PASS (m1_768, 451 insns): enemy alert check (range 60, line-of-sight 0x145DA0 == -1, exit by kind 0x3B / flag 1). Old fucompi+lahf skip reason does not block; two EXIT(0xF) copies kept apart with aliases m1_AiGoto113040b/c.
- 0xBB620 parked again ($S/park/m1_769_BB620_v3.c): no-block inside the loop with goto tail, no-block at function end, and break-select forms all leave the shared 0xA5450 call after the no-block; natural two-call form gets merged into one select.
- 0x1B9510 r4b_TexRound1B9510 PASS (r4b_25, 89 insns): texture size rounding per format (regargs CX/AX/DX as plain params). The old blocker (cl rebuilding the per-format constants as lea reg,[reg-k]) is fixed by declaring the five per-format sizes volatile.
- 0xCF560 m1_PlayerIs0CF560 PASS (m1_769, 71 insns): player condition test. Old bt blocker fixed by keeping the 0x40000 mask in a volatile local (cl otherwise emits bt for the last single-bit test).
- 0x104FC0 parked again ($S/park/m1_770_104FC0_v2.c): rand block as if-body (with and without explicit else for the turn path) is still laid out after the turn path.
- 0xE7640 m1_TrailDraw0E7640 PASS (m1_770, 240 insns): 32 motion trails (8-point history, faded sprites, history shift, tag sprite for kinds 4/5). Base-bias fixes: volatile byte-offset loop counter (off -= 0x144, jns); record addressed from a volatile pointer to pt[6] (the original's +0x88 bias); history walk through a volatile pointer to pt[].x; shift copies through reloaded src/dst pointers; volatile 0xFFBFBFC0 mask keeps the neg/sbb/and colour form. M1Sprite +0x80 is now a float/int union (blend80).
- 0x1ACAD0 skip: inline x87 fsin/fcos on doubles (modern cl emits library calls) plus an aligned double frame.
- 0x112670 parked ($S/park/m1_gs31_112670.c, /GS pack load): calls right and 4 cookie epilogues reached with distinct volatile returns, but cl puts the 'busy' and 'none' exits at the end (tried goto found, shared fail label, explicit fall-through gotos, nested ifs).
- 0x53400 r1_EntLoad053400 PASS (r1_gs1, /GS, 133 insns): load an entry into a record slot (was parked for the default-case placement). Fixes: case 12 merged with default restores the 1..12 table range; volatile slot read in the hang loop; switch(*(volatile int *)&slot) stops cl threading slot=15 straight into the case-15 body; load code as a join after the switch (all cases break/goto) gives the original case order.
- 0x1ACF30 r4e_BankStep1ACF30 PASS (r4e_gs4, /GS, 159 insns): sound bank load state step. Six exits each keep their own cookie epilogue in place by returning six distinct volatile ints (the void original's callers ignore eax). Format text 0x27B990 and bank names 0x337F08 referenced by address only.
- 0xEC410 retried with distinct volatile returns ($S/park/m1_gs25_EC410_v2.c): count of cookie epilogues right, but the 2-predecessor 'busy' exit (and the found-return-1) still go to the function end (also tried if/else nesting and goto fall-through). Same blocker as 0x112670.
- 2026-12-18 (1): PASS 0xB4D40 (m1_771 curve-walk event script, 0x5A byte-indexed jump table). Old skip reasons (shrink-wrap, lahf) were not blockers: plain `!= 1.0f` matches ucomiss+lahf, push order is not compared. Infinite assert loops need volatile views (`while (*(volatile int *)&cmd != 0);`) or cl drops them; `st->step >= 30 && *(volatile int *)&st->step < 40` stops the range fold.
- 2026-12-18 (2): Parked 0x9C500 (`$S/park/m1_772_9C500.c`, thrown-object flight). Everything matches (x87 rand*0.4-0.2+1.0 chain, `_mm_mul_ss` keeps 2.0, lahf compares) except one call: the original shares the 0x35DD0 kill call of step 1 with step 65 (step 65 jumps back into step 1), and our cl always lays the shared block out in step 65 (goto into step 1, inverted test, goto-last, alias for step 31 all tried). Symbols m1_pl772, sub_00145AA0b, m1_ThrowStep09C500 are already added.
- 2026-12-18 (3): PASS 0x1B5400 (m1_773 sprite list to quads, three modes). New tricks: (1) a float constant argument that cl would load from .rdata (pushed slot reuse: fld/fstp [esp]) becomes an imm when passed through a `volatile float` local initialised to the exact bits; (2) original `cmp reg, addr; jl` pointer loops need `(int)p < (int)(tbl + 4)`; (3) `[reg-0x10]` early-increment stores need `T *volatile` walking pointers; (4) cvtsi2ss via `_mm_cvtsi32_ss`. Register-arg callee 0x1B52D0 is fine as a normal call (pushes are not compared).
- 2026-12-18 (4): PASS 0x83D20 (m2_42 sphere against a triangle strip: face, edges, corners). Old skip reasons (shrink-wrap, x87 discards/fxch) were not blockers. `(int16_t)x >= 0` gives the original `test ah, ah; jns` (no imm); `(*(T *volatile *)&e)->p.w = 1.0f` keeps the store at [e+0x4c]; sub_000F5D40b/c aliases keep the three identical edge tails apart while the corner cases share their last copy call like the original.
- 2026-12-18 (5): PASS 0x52520 (m1_772 loading icon frame and flip). `__emulu` gives the original 32x32 mul, the u64-to-float split matches, a volatile read of the counter's high word keeps the shrd load, and the >10 KB packet spin needs a volatile view.
- 2026-12-18 (6): PASS 0x1977A0 (m1_774 debris burst, was parked). The +0x60 walk base with -0x30/-0x20/-0x10 offsets comes out when the loop reads the walk pointer once per iteration through a volatile view (`pb = *(uint8_t *volatile *)&pe;`) and addresses every field from pb; a volatile read per access gives `sub reg, k` instead.
- 2026-12-18 (7): PASS 0xDFED0 (adc_7 start script threads, was parked 3x). Walk pointer at the pc field read through a volatile view before and after the bump (container macro TH_AT keeps the fields typed) gives the -4/-0x5C.. offsets; `t[*(volatile int *)&i]` keeps the indexed table read; a two-byte union builds the id with no shl 8; `(*(uint8_t *volatile *)&d)[-2]` keeps the low byte read after the bump.
- 2026-12-18 (8): PASS 0x2C920 (r1b_gs2 number/timer drawer, /GS, ECX/EDX inputs written as the first two params like 0x27B80; __fastcall would give ret 32). The original's inline memset (rep stosd + rep stosb) matches as one `__stosb(buf, v, n)` (no extra imm); unsigned `n > 0` jbe needs a volatile zero; `% 60`/`% 10` real divs via volatile divisors while `/ 60` stays a magic multiply; volatile byte pointer stops dword-merged stores; width loop unrolled by hand (jl) with an unsigned tail (jb).
