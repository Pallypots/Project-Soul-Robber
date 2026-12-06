# Verification

Byte matching is blocked (no legitimate original compiler, see `toolchain.md`). Until that changes, a function is promoted to **Structurally compared** only by `tools/xcompare.py`, and to **Semantic-tested** only by a behaviour test in the recomp test bench (`swap_plan.md`).

## The structural checker (`tools/xcompare.py`)
Our C is compiled by VS 2022 `cl` 19.44 for x86 (`/O2 /Oy /GS- /Gy /Zl /arch:SSE`, see `tools/cl.bat`). The checker disassembles the original function from the XBE and our function from the COFF object, resolves our relocations through `config/symbols.csv`, and requires these to be equal:

| Category | What is compared |
|---|---|
| calls | Ordered call targets, including tail calls (`jmp` to another function). Imports resolve to their kernel thunk slot. |
| data | Set of absolute addresses touched (globals, `.rdata`). Float constants in `.rdata` compare by value (ours are cl's `__real@` literals). Indexed access into a record array listed in `symbols.csv` (`elem`, `count`) compares as array + field offset. The function's own jump tables are skipped on both sides. |
| imm | Set of constants: immediates and structure offsets in one class (compilers pick `lea r,[r+k]` or `add r,k` freely). 0, 1 and -1 are ignored. Stack-pointer arithmetic is ignored; EBP offsets are ignored only in functions that set up an EBP frame (otherwise EBP is an ordinary register under /Oy and its offsets are fields). |
| jcc | Set of decision kinds. A condition and its negation are one kind (block layout can invert them). `cmov`, `setcc`, `neg;sbb` and `cmp;sbb` count as decisions. `js/jns` right after `test r,r` count as `l/ge`. |
| ret | `ret N` values (calling convention: callee-pops vs caller-pops). |
| jtables | Number of jump-table dispatches. |
| hangs | Whether the function contains an assert-style spin loop (a branch back to itself or to a compare, with only compares, conditional jumps, register loads or stack stores in between). Catches hangs that cl deleted (`while (bad) ;`) and loops that re-call a function the original called once. |

Also normalised (each found by recovery work and re-qualified with the negative controls; reviewed function-size corrections live in `config/size_overrides.csv` with a reason each; the original range also stops at the function's own jump table when it sits inside the recorded size; absolute addresses outside the image (hardware registers) count as constants): high-byte register tests (`test ah,8` = bit 0x800); `js/jns` after `test r,r` or `cmp x,0` = `l/ge`; `call [obj+off]` records the slot offset; calls through a function-pointer table compare the table address; jumps through a table outside the function are indirect tail calls, not switches; conditional tail calls (`jcc` to another function) count as calls; a tail call and call+ret to the same target are equal (targets and order still compared); 0.0 float constants are ignored (built with xorps); 0xFF and 0xFFFF masks are ignored like 0/1 (`and 0xFF` equals a zero-extending load); `__fastcall` names undecorate; cl's `__ftol2_sse` float-to-int helper is the same CRT routine as the original's `_ftol2` (0x001C7D38) and is aliased to it in config/symbols.csv. `sub r32, -N` (N <= 128) compares as `add r32, N` (cl short-immediate encoding; added 2026-11-12, controls 14/14).

Register choice, instruction selection, ordering of independent instructions and counts of repeated accesses are deliberately not compared.

## Negative controls (`tests/negative_controls.py`, log `logs/negative_controls.log`)
Each control plants one bug in a copy of real recovered source and must FAIL: wrong constant, reversed condition, wrong call target, wrong tail-call target, wrong global, wrong float constant, wrong field, wrong struct offset, wrong array field, extra call (calling convention/stack), missing function. Also: a deleted assert hang (2026-11-11). Result on 2026-11-11: 14/14 behaved as expected.

## Known blind spots (also tested, expected to PASS)
- A pure negation (`<` vs `>=`) is invisible, because layout may invert a branch.
- Swapping two fields that are both used elsewhere in the same function is invisible (sets, not positions).
- Byte vs dword access width is not distinguished.
- The number and order of arguments passed to a call are not compared (call targets are; stack slots are not), so swapped or missing arguments can pass. Recovery helpers must read each callee's entry code; behaviour tests must cover argument order.
- A fixed slot of a known record array read directly on one side and through an index register on the other side compares as different data (array mapping applies only to indexed accesses). Such functions are left out, not waived.
These are why Structurally compared is below Semantic-tested: behaviour tests catch them.

## Waivers
A function may list exact `category:item` differences in the `waivers` column of `config/function_states.csv`, with the reason in `notes`. Only those items may differ; the run prints `PASS*` and the waiver count. Waivers are for compiler idioms that the 2005 compiler and cl 19.44 express differently (division by a power of two, bounds checks, 1/-1 selection), never for logic.

## Commands
```
tools\check_all.bat                  compile src/game/*.c and check every recorded function (log: logs/check_all.log)
py -3 tools\xcompare.py <obj> <name> <va> -d     one function, side-by-side disassembly
py -3 tests\negative_controls.py     re-qualify the checker after any change to it
```

## Register-argument functions (policy from 2026-11-09)
Much of the game was compiled with whole-program optimisation, which passes some arguments in registers (EAX, EDX, ESI, EDI, EBX...) instead of on the stack. Plain C cannot express that, and it does not need to: the recovered source is portable C in which callers and callees agree on normal C parameters. Such functions may be recovered when:
- every register input is mapped to a named C parameter, and the record's `notes` column states the mapping exactly, e.g. `regargs: p1=EAX p2=ESI` (inputs read before being written) and, for callers of such functions, which C argument goes in which register;
- the checker passes as usual (it compares calls, data, constants and decisions; it does not compare which register or stack slot an argument arrives in, which is why the mapping must be written down);
- the state stays "Structurally compared". The register mapping is only proven by a behaviour test in the recomp test bench (the swap adapter reads g_eax/g_edx/... per the note).

## Notes from recovery (2026-11-11)
- Functions that tail-call after rewriting their own argument slots were skipped by rule at first. Some of them (e.g. 0x113520, 0x113570, 0x1135C0, float pass-through) compile the same way with cl 19.44 and pass without waivers, so helpers should try them before skipping.
- A float result left on the x87 stack (st0) is the normal C `float` return; such functions are in scope. Only XMM-register float arguments/results are out of scope.
- Additional accepted waiver idioms (reviewed 2026-11-11): two bit tests on the same word merged into one masked compare (e.g. `(f & 2) && !(f & 0x20)` as `(f & 0x22) == 2`); fixed-count loops counted down to zero; loop indices offset by a constant (`i + 8` folded into the range). The "tail call after rewriting argument slots" pattern is no longer a skip reason: 106 of 121 such functions compiled identically.
- Caution (2026-11-11): some functions use an `(unsigned int)` float cast so that cl calls `_ftol2` like the original. That is only equivalent when the value is never negative (negative float to unsigned is undefined in C). Rows using it are behaviour-test priorities; if a negative value is possible, replace with `(unsigned int)(int)` or the RFL_FTOI-style macro.
- Accepted idiom: a sign test of a subtraction result done with cmovns (waived as jcc:s/ns) is the same decision as a branch on `x < 0`.
- Caution: a few functions (e.g. 0x3A0D0, 0x47240) reorder independent stores around a call so cl keeps calls separate; this is only valid if the callee does not read those globals (checked per function, noted in the row). Behaviour tests should cover them.
- Caution: float precision. Modern cl sometimes does a function's float math on the x87 stack (80-bit) where the original used SSE single precision (e.g. 0x196E70). A native build can round slightly differently there; such functions are behaviour-test priorities. Waivers of a data address are only accepted when both sides address the same record (pointer bias within one table, e.g. 0x1995A0), never a different global.
- Accepted idiom (2026-11-11): unsigned division by a non-power-of-two constant done with `div` in the original and a reciprocal multiply (e.g. 0xCCCCCCCD then shift) by cl; waive the multiplier/shift constants and record the divisor in notes.
- Accepted idiom (2026-11-11): multiply by a constant stride (e.g. `imul reg, 0x44`) in the original, built by cl as shl/add/lea; waive `imm:<stride>` only, and the stride must still appear as the element size in the C (array of a struct of that size).
- Security-cookie (/GS) functions (2026-11-11): source files whose name contains `_gs` are compiled with /GS (tools/clto_gs.bat, build_all.py). `___security_cookie` maps to 0x00379D8C and `__security_check_cookie` to 0x001C7D27 (config/symbols_m1.csv). No waiver needed.
- Checker rule (2026-11-12): `and r32, 0xFFFFxxxx` whose register only feeds a 16-bit store (`mov word ptr [..], r16`, optionally after or/and/xor with constants) compares as `0xxxxx`; only the low 16 bits reach memory. cl narrows the same mask (first case: 0x8E900).
- Checker rule (2026-11-12): a float argument pushed as its exact bit pattern (`push 0x3F800000`), or a float stored as one (`mov [mem], 0x3F800000`, added later the same day), equals the float literal the other side loads (exact value match only). `fld1` counts as the float constant 1.0. First case: 0x2E8C0.
- Accepted idiom: a constant pair chosen by a flag (e.g. 2 or 3) built with setcc+add by cl instead of two constants (waive the second constant), like the 1/-1 selection idiom.

## Loop-pointer bias (added 2026-11-12, controls 14/14)
A loop that walks a global record array with a pointer register may start that pointer at any field of the first record (`mov r, A` ... `[r+d]` ... `add r, stride` / `cmp r, B`). The 2005 compiler and cl 19 pick different fields, which shifts A, B and every d by the same amount without changing a single memory access. `pointer_bias()` in tools/xcompare.py canonicalises this by shifting so the smallest d is 0. It applies only when the register has exactly one `mov r, address`, optionally a `cmp r, address` bound (a separate counter may end the loop), and no other use besides `[r+d]` operands, `mov x, r` copies (as `lea x,[r]`), `push r` after the walk starts (its canonical offset is recorded), `add/sub r, imm`, prologue push and epilogue pop; tracking starts at the `mov r, address` (earlier uses of r are another value, if nothing branches back before it) and stops at a plain reload after the bound compare. Each function is compared plainly first and with this canonical form second, on both sides; a pass needs one comparison to match completely, so all other categories (calls, constants, decisions) are still checked in full.

## Struct-pointer offsets (added 2026-11-12, controls 14/14)
In the second comparison (with the loop-pointer bias form), `lea r,[b+K]`, `mov r,b` and `add/sub r,K` are tracked in straight-line code (an indexed `lea r,[b+i+K]` with K != 0 included), so `[r+d]` compares as the field offset K+d from the original base. Tracking resets at every branch target (except for a register written exactly once, epilogue pops aside, when every jump into the target comes after that write), and for EAX/ECX/EDX at every call. When a tracked register is read as a value, its offset is recorded as a constant, so arithmetic constants stay checked.

## Branch-free selects (added 2026-11-12, controls 14/14)
In the second comparison, `neg x; sbb r,r; and r,D [; add r,K]` (or `setcc; dec r; and r,D [; add r,K]`) records the two constants K and K+D, and `setcc r8; add r32,K` and `sbb r,r; neg r [; add r,K]` record K and K+1. These are the same two values an `if` loads with two `mov`s in the original; the decision itself is still counted from the neg/sbb or setcc.

## Merged zero stores (added 2026-11-12, controls 14/14)
In a third comparison (run only when the plain and second comparisons both fail, so it cannot change any earlier pass), a 4-byte store of zero (immediate 0, or a register cleared with `xor r,r` and not written since, reset at branch targets) to `[r+X]` also records the offset X+2. cl merges two adjacent 16-bit clears at X and X+2 into one dword store; the original keeps two word stores. Applied the same way to both sides; it is a separate pass because zero registers cannot always be tracked on both sides.
- Checker fix (2026-11-13): the pushed/stored float rule now matches on the printed (7-digit) value of the pushed bits instead of re-packing the printed value, which did not round-trip for 1/12 (0x3DAAAAAB). Still exact value match. First case: 0x1162E0.
- Checker rule widened (2026-11-13): the pushed/stored float rule also applies when both sides load the constant (one side keeps it in a register and stores the register, the other stores the bit pattern). The bit pattern must not be an immediate on the other side. Still exact value match. First case: 0x14B510.

## Thiscall and candidate triage (added 2026-11-18)
- thiscall functions with stack arguments are in scope: write them as `__fastcall f(T *self, int unusedEdx, ...)`. The callee side is identical (self in ECX, the rest on the stack, callee pops); the unused EDX parameter is never read. Callers of a thiscall function declare it the same way and pass 0 for EDX (one extra register load, not compared). Notes must say `thiscall p=ECX`. First cases: 0x1A3840, 0x1AA5D0-0x1AA690.
- Callers of register-argument callees are in scope under the 2026-11-09 policy (callee prototype in a header with its register comment, mapping in notes). Older NOTES "skip (callee takes esi/eax)" entries are therefore retry candidates, not blockers. First cases: 0x117AC0, 0x1183C0, 0x111A00.
- `tools/next_candidates.py` lists what is left, smallest first, with flags (REG, THIS, GS, CALLREG, NOPROTO) and hides hard blockers (EH, XMMARG, X87T, NOTED as hard). Its register and XMM detection is a heuristic over the entry code; it picks work, it does not verify.
- Accepted idiom (2026-11-18): where the original truncates an x87 float with a call to _ftol2 (0x1C7D38), `(int)(__int64)x` makes cl 19.44 call _ftol2 too, and it is valid for negative values (unlike the `(unsigned int)` cast). First case: 0x179240.
- Two more idioms (added 2026-11-18): (1) when cl merges two branches that call the same function with different constants, declare a second name for the callee (e.g. `sub_0001D470b`) mapped to the same address in config/symbols_m1.csv and use it in one branch; the behaviour is identical. (2) For an SSE `comiss x, C; jb` the intrinsic `_mm_comige_ss(x, _mm_set_ss(C))` keeps the operand order where plain C makes cl emit x87 or reversed compares.
- More volatile idioms (added 2026-11-18): when cl copies a shared final call into every branch, pass the selected value as `*(volatile int *)&m` at the single call; when cl drops a switch range check because the selector is a known loop index, switch on `*(volatile int *)&i`; when cl folds a base offset (`p + 0x300`) into a later field displacement that the original keeps separate, hold the pointer in a `T *volatile` local. Stack traffic from these is not compared.
- Unsigned `n > 0` that cl rewrites as `n != 0` (added 2026-11-18): compare against a volatile read, e.g. `uint32_t z = 0; if (n > *(volatile uint32_t *)&z)`, or for a loop guard `if (n > *(volatile uint32_t *)&i) do {...} while (++i < n);`.

## x87 float-to-int helper (added 2026-11-20)
- When the original converts float to int with `call __ftol` (0x001C7D38) but modern cl emits `cvttss2si`, write the cast as `(int32_t)(double)f`; with /arch:SSE the double path goes through x87 and calls the helper. Verified on 0x0012CF00.
- The reverse (original `cvttss2si`, ours `__ftol`): use `_mm_cvttss_si32(_mm_set_ss(x))`. Verified on 0x000ABBF0.
- Stack probe (added 2026-12-05): functions with frames over 4 KB call the CRT probe `_chkstk` (0x001C87F0, `test eax,eax / cmp eax,0x1000 / ... xchg esp,eax` in the XBE). cl emits the same routine as `__chkstk`; it is aliased to 0x1C87F0 in config/symbols.csv like `_ftol2`. First case: 0x000D97B0.

## Block placement by inverting the test (added 2026-11-20)
- When cl puts a short early-return branch first but the original puts it last, write `if (!cond) { main path; return; } short path;` instead of `if (cond) { short; return; } main;`. A goto to a label at the end did not move it; inverting did. Verified on 0x000E4DD0. Did not help 0x00079370 (retried); 0x00126890 untested.
