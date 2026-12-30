# Decisions, D100 onward

The record continues from docs/DECISIONS.md (D1 to D99), in the same form.

## D100. DeadArgumentElimination drops an unused argument at the calls of variadic functions only, at both stages: daevararg-01 (2026-12-05)

**Question.** The base keeps an unread argument of a non-variadic function at its callers (0xd68470's rdx, rcx, r8
at 125 of 125 sites; JsDevice::AllocateOnionMemory 0x1306470's rcx at 17 of 17 sites from 12 callers; 0xd10a20,
0xd10b60, 0x21e410, 0x2034c0, 0xe5b880), while a variadic function's unread argument is unset at every caller, near
or far (0xc831d0's rdi at 378 of 380, 0xd706c0, 0xef9ba0's rdi, 0xd95b60, 0xef9ab0, 0xed8740, 0xeeadf0). Stock 3.7.1
drops both at every call that sees the definition: at the unit stage within a unit, at the link everywhere. Which
rule of the developers' compiler keeps the one and drops the other (rounds 771S, 775S, 784S, 792S)?

**Evidence (scratch s771/, s775/, s784/, s792/ under .claude/handoff/scratch-archive/).** Census of the base's bytes
(s771/census.txt; s784/census2m.txt, the same census over main's module with row symbols mapped to addresses) and
two probes. Round 784S's probe is a scratch opt from the installed source (the 3.7.1 tarball, cfe and the 21
installed patches, stamp hashes checked, s775/llvm) with the rule behind a default-off option
(-tlg-dae-callers-vararg-only) and candidate (a) behind another (-tlg-link-no-dae). Round 784S on main 7340e015
(tree s, m0 = the gate's module.o, 8789 matched module rows, 1389 draft functions scored over every file with a
NONMATCHING note, c408/drafts.py):
- Link: the gate's stage-2 command (game_module.py:594) over the gate's own linked module, the installed code
  generation, every function of the object against m0 (s784/run.sh).
- Unit: stage 1 of all 7112 units again by the probe's `opt -O2` (a464's s1.sh method; s784/s1.sh, s1one.sh), the
  module built by the tree's game_module.build with those units (s784/py/mod.py).
- Controls, options off: stage 2 over m0's module, 0 functions differ; stage 1 of all units and the module, 0
  functions differ.

  | variant | functions changed | matched rows changed | drafts equal |
  |---|---|---|---|
  | (b) at the link only | 72 | 0 | 2 |
  | (b) at the unit stage only | 0 (3 units' IR differ, no bytes) | 0 | 0 |
  | (b) at both stages (the patch) | 72, every one identical to link only | 0 | 2 |
  | (a) no DAE at the link | 132 | 29 lost | 2 |
  | no DAE at the unit stage, (b) at the link (round 792S) | 72, every one identical to the patch | 0 | 2 |

  Drafts equal under (b): Object016aad50's constructor (_ZN14Object016aad50C1ERK4Name, 0x5073e0,
  src/game/unknown/func_005073e0.cpp, 0.033 to 1.0) and Object016aeed0's (_ZN14Object016aeed0C1ERK4Name, 0x844410,
  src/game/unknown/leaf_00844590.cpp, 0.127 to 1.0), each `equal` under match_check. Closer: the 64 creation
  functions 0x1b5a90 to 0x1bb910 and 0x5344a0 (0.193 to 0.216: the call of 0xd68470 now the base's, the stack slots
  of the two saved arguments swapped into the base's order; the one residual left is D88's `pushfq; pop rax; push
  rax; popfq`, which their notes already name alone), 0x2188b0 (0.151 to 0.163), Object016af2d8's constructor
  0x87fe50 (0.045 to 0.070, other residuals), JsDevice::CreateQuery 0x130a930 (the base's `mov ecx, 6` at 0x130ab59
  now emitted, 97/195 to 97/196: its own residual, the device pointer's reload, is unchanged). Lower: none.
  (a) loses the far callers of the variadic loggers (FUN_00afa590, FUN_00d96ff0, the 0xda0ee0 to 0xdb37f0 group and
  21 more, s784/res/la.rows.m.best).
- The rule built by the tree's script (round 792S, s792/STATE.txt): `TLG_CC_DIR=s792/dry JOBS=2 nice -n 15
  tools/build_llvm.sh 3.7.1` with the patch in the glob (applied third, after cvtzero-01, before fieldalign-01, every
  patch clean), 182 minutes; the stamp lists it (sha256 d347ad4a...). Its clang over the tree's unoptimised bitcode
  of all 7112 units (compile_cpp.sh --ir's stage-1 command, s792/s1one.sh): 7109 units byte-identical to the
  installed compiler's build/base/game/unit/, 3 differ, the pass-through thunks of round 784S (leaf_00b3f5a0,
  leaf_0139af80, leaf_0139b070). The whole module with the dry llvm-link, opt and clang (s792/py/moddry.py, the
  tree's game_module.build): 72 functions differ from m0, the same 72 as 784S's both-stage object, and 0 functions
  differ from that object; 0 of 8789 matched rows changed; the two drafts `equal` under match_check, targets
  checked (s792/res/drafts_match.txt); the drafts' moves identical to 784S's (s792/res/dry.dmove).

**Mechanism.** DeadArgumentElimination.cpp:327-381 (RemoveDeadArgumentsFromCallers, runOnModule's last loop,
:1127-1129) replaces every use_empty argument of a strong definition (:340) by undef at every direct call; only a
LOCAL function is tested for isVarArg (:345). The pass runs at the unit stage (PassManagerBuilder.cpp:209,
populateModulePassManager under !DisableUnitAtATime, after IPSCCP and GlobalOpt, before the unit's inliner) and
once at the link (PassManagerBuilder.cpp:450, addLTOOptimizationPasses, before InstCombine :456 and the inliner
:462). An undef left by the unit stage stays undef at the link. Nothing else in 3.7.1 leaves an argument register
unset: the variadic call lowering only adds `mov al` (X86ISelLowering.cpp:3052-3071); IPSCCP replaces arguments of
local functions only (SCCP.cpp:1716-1721, 1912). So the far variadic drops are a link-stage DAE, the far
non-variadic keeps are that pass not acting on non-variadic callees, and a near non-variadic keep in the same unit
is the unit stage's DAE not acting on them either.

**Why both stages.** The base's units are visible in its assert strings (s784/py/asserts.py, the report's file
and function names): JsDevice.cpp's own members are 0x1305420 (~JsDevice), 0x1305e90 (AllocateGarlicMemory),
0x1306250 (DeallocatePrivateData) and 0x1306470 (AllocateOnionMemory, line 697); the units run in alphabetical
order through the region (JsBuffer.cpp 0x12ff2f0, JsComputeContext.cpp 0x12ffc30 to 0x1303e20,
JsDepthStencilView.cpp 0x1304dd0, JsDevice.cpp from 0x1305420, JsDeviceContext.cpp 0x130c660). The JsDevice::Create*
members 0x1306590, 0x1307080, 0x1309e50 and 0x130a930 follow AllocateOnionMemory and come before
JsDeviceContext.cpp; their own bodies carry no assert, only inlined ones (mutex.h, JsTexture*.cpp). 0x1307080 and
0x130a930 call 0x1306470 with `mov ecx, 6`. Stock stage 1 over the two tree files as ONE unit (s784/site/
jsdevice_join.cpp) passes `i32 undef` and no later stage restores it: the link-only rule leaves the call without
`mov ecx, 6`; the rule at both stages gives it (s784/site/j.ctl.o, j.b.o). So with CreateQuery in JsDevice.cpp,
only the both-stage rule fits; with it in a unit of its own, both fit, and the both-stage rule costs nothing in
the gate (table).

**Against no DAE at the unit stage (round 792S).** The other way to keep a near non-variadic argument is no
DeadArgumentElimination at the unit stage at all. Measured with the dry build's opt given a default-off probe
option that makes runOnModule return at once (s792/probe_dae_off.diff, built in the scratch tree only and reverted;
the reverted opt hashes as the dry install's): stage 1 of all 7112 units by `opt -O2` (784S's method; with the option
off, 7112 of 7112 units byte-identical to the dry clang's stage 1), then the module with the dry link stage. Six
units' IR differ from the patch's (s792/res/s1o_off_vs_ctl.txt): the variadic calls of 0xedffb0 (local 0xee00b0),
0xeeac70 (0xeeadf0), 0xed7980 (0xed8740) and 0x4a6d50 keep their constants at stage 1, and 0xdef690 and 0x88b4e0
differ in a local function's attributes and value names; the module differs from the patch's in 0 functions
(s792/res/off_vs_dry.changed). The two are not separated by any written function, and the base's bytes cannot
separate them at a call: the variadic arguments the unit stage would keep are dropped by the link's DAE either way,
and a local function's dead arguments are removed by the link's loops 1 to 3 either way. A separating site would be
a second-order one: a stage-1 decision (the unit's inliner, at a cost within the removed arguments' instructions of
its threshold) that differs because the unit stage removed a local function's dead arguments or a variadic call's
argument before it. None is known; the patch is kept as the narrower change (it leaves the pass where stock 3.7.1
runs it, and changes one test in it).

**Held out.** Link stage (round 775S, chosen from the base's bytes before the probe): 0xafa590 and 0xd96ff0
(variadic callees, far: unchanged as predicted; (a) loses both), 0xbd1fc0 (local, address taken: unchanged). Unit
stage (round 784S, s784/STATE.txt, predictions written before the run): FUN_00b3f650 (a thunk, same unit as
non-variadic 0xb3f5a0 with its third argument unread; the base passes edx through untouched): predicted equal,
equal; FUN_00eeac70 (external variadic 0xeeadf0 in its own file, rsi unset in the base): predicted equal, equal;
FUN_00edffb0 (LOCAL variadic 0xee00b0, rdi and rsi unset): predicted equal, equal. The whole-module prediction
(only the three thunk units' IR differ, no bytes) held, and held again under the dry build (above).

**Sites for and against.** For: every proven census row (s775/rules.md table); 0x1306470's 17 kept sites, two of
them (0x1307080, 0x130a930) in JsDevice.cpp's run of the text; the two drafts made equal and the 66 moved toward the
base. Against: none among the 8789 matched rows at either stage. Refuted from the bytes as counter-examples: 0xdd30b0
(the census's "non-variadic, dropped near"): a one-parameter function (it loads [rdi+0x10] and computes rsi from
that object's top in its own body, the shape of a Lua 5.1 luaL_addvalue), so rsi is not an argument and its rcx
"positional" read is an uninitialised local; 0x1a6f10's MIXED rdx and 0x12fd360's rdx are not positional (an
`xor edx, edx` for a `div`, s771/census.txt).

**What is excluded.**
- (a) No DAE at the link (PassManagerBuilder.cpp:450 skipped): 29 matched rows lost on main (132 functions
  changed), and the far variadic drops then have no mechanism: refuted from the base's bytes before any probe
  (0xc831d0 rdi, 102 callers across the text; 0xd706c0 rsi; 0xef9ba0 rdi) and by the gate.
- (c1) Stock DAE in module order (a use alive at the callee's turn): refuted from the bytes, 0xd68470 passes its
  arguments on to 0xcb6310, before it, and 0xd10a20, 0xd10b60, 0x21e410, 0x2034c0, 0xe5b880 pass nothing on and keep
  theirs (s775/rules.md).
- (c2) The callee not a strong definition (a linkonce_odr left non-local): refuted for 0xd68470 (an out-of-line
  strong C2) and gives no reason for variadic far drops to differ from non-variadic far keeps.
- The rule at the link only (keyed to addLTOOptimizationPasses): not refuted by the gate (identical module), but it
  needs CreateQuery and CreateTexture2D outside JsDevice.cpp, against the text order above; it is also the larger
  change (a flag carried from PassManagerBuilder into the pass).
- No DAE at the unit stage with the rule at the link: not refuted (identical module, above); the larger change.

**Source forms the bytes exclude.** A use of the argument in the callee (0xd68470 and 0x1306470 are matched without
one); a statement that keeps a use (COOKBOOK 13401); an inline callee (stage-1 inlining, c756).

**No public state (round 792S, s792/rel/).** RemoveDeadArgumentsFromCallers tests isVarArg for a local function only
in the sources of 3.6.2 (:334), 3.7.1 (:345) and 4.0.0 (:259), and 3.3 skips every local function (:347) with no
test of an external one. The prebuilt opt of every release under tools/cc from 3.3 to 9.0.0 (3.3, 3.4, 3.4.2, 3.5.2,
3.6.2, 3.7.1, 3.8.1, 3.9.1, 4.0.0, 5.0.2, 6.0.1, 7.0.1, 8.0.0, 9.0.0), and the installed 3.7.1-src, run with
`-deadargelim` over one module (s792/rel/t_old.ll, t_new.ll; dae_releases.txt), each give `call @f(i32 1, i32
undef)` for an external non-variadic definition with an unread second argument, the same as for the variadic one.
No release from 3.3 to 9.0.0 keeps it: the rule is a local rule like D92 to D98, and Sony's authorship of it is not
shown.

**The rule.** `tools/patches/llvm-3.7.1-daevararg-01-callers-vararg-only.patch` (until the install it waits under
tools/patches/proposed/, which the glob does not read; sha256 d347ad4af7766fc23ad7d4e9a21d4e1782af2050056e2fe527ed25f3d5410aed),
the third of the game line's twenty-one in the glob's order (after cvtzero-01, before fieldalign-01): in
RemoveDeadArgumentsFromCallers, after :345, `if (!Fn.getFunctionType()->isVarArg()) return false;`. Unconditional;
it holds wherever the pass runs, the unit stage's clang and the link's opt alike. Unchanged: loops 1 to 3 (a local
function's dead arguments removed from its signature); dead return values; a variadic callee's unused arguments,
dropped at every direct call; every other pass; the library line (3.3).

**What would refute it.** A base site where a non-variadic callee's unread argument is unset at a caller (a far one
refutes the link half, a proven same-unit one the unit half); a variadic callee's unread argument kept at a caller
that sees its definition; or a matched row lost on the rebuild. Any of them removes or narrows the rule, with the gate
rerun.

**What remains unexplained.**
- The unit half is decided by the base's text order, not by a proven unit: no Create* body carries its own file
  name, so CreateQuery's unit is inferred. A held-out site with a proven same-unit caller of a non-variadic callee
  with an unread argument (a caller whose own assert names the callee's file) is still to be found.
- No DAE at the unit stage is not separated from the patch (above).
- The six unwritten constructors equal to 0x5073e0's form but for the three moves are not measured (not written).
- Object016af2d8's constructor (0x87fe50) and CreateQuery (0x130a930) keep residuals of their own.

**The decision and its bar.** Accepted by the supervisor after round 784S, the tooling made and the dry run measured
in round 792S, UNDER THE CONDITION that the whole gate passes with every existing row equal after the shared install
is rebuilt with it. Until then main builds with today's install: the patch sits under tools/patches/proposed/, so
tools/build_llvm.sh's stamp check still finds today's install current (moved into tools/patches/ before the rebuild,
the stamp no longer matches the patch set and `tools/build_llvm.sh 3.7.1`, or tools/setup.sh, rebuilds the install).

**Install steps (supervisor, no worker and no landing running; s792/INSTALL.md).**
1. `s792/after_install.sh prep <main>`: moves the patch into tools/patches/ (git mv) and applies s792/after_install.diff
   (tools/build_llvm.sh's header and config/flags.base.txt's comment list it).
2. Keep the three current binaries (clang-3.7 2a0d0c6d..., opt c99bf6a4..., llvm-link ccfb736f...) in a backup, then
   `JOBS=2 nice -n 15 tools/build_llvm.sh 3.7.1` (about three hours on 2 jobs with the host loaded): the pristine
   sources, the host patch and the twenty-one, clang, opt and llvm-link, both stamps.
3. `s792/after_install.sh rows <main>`: refuses unless both stamps list the patch with its hash; adds the two rows
   (0x5073e0, 0x844410) and removes their NONMATCHING notes; prints the quick_diff commands and the three hashes.
4. `tools/build.sh gate-all`: every existing row equal and the two new rows equal (the dry run: 72 functions of the
   module change, none of them a row). The 0x1b5a90 family's and 0x5344a0's notes already name D88's flags copy as
   their only residual and need no change.

INSTALLED: no. **Measured 2026-12-24 and refused.** The patch was built into LLVM 3.7.1 in a measuring tree
(clang-3.7 sha256 818650ad4af49a98, opt 310740b151bf9ca7) and the whole gate run against it over the tree of
commit ea10789af: 16,051 of 16,052 rows equal and the image differs. The row that stops matching is FUN_001a44b0
(`src/sce/unknown/leaf_001a4350.cpp`, 16 bytes in the base): with the patch its tail call of 0x1a4350 passes a
zeroed first argument (`xor edi, edi`, 21 bytes), an argument the base's build has removed from the callee. So
the base's DeadArgumentElimination does drop that unused argument at a function that is not variadic, and
"variadic callers only" is too narrow a statement of the base's rule. The installed compiler is unchanged. The
patch stays in `tools/patches/proposed/` as a refuted form; a narrower rule has to keep FUN_001a44b0 equal.

## D101. A variable the base holds no bytes of may be a row of the local data: `<symbol> folded <unit>` (2026-12-06)

**The question.** The sound library's trace function (0xef9ba0) is called at 48 sites in 32 functions. Every caller
passes a mask in esi (`mov esi, 0x1000` at 0xed7280's call) and leaves rdi unset; the function's body reads neither.
D100 established that the link's DeadArgumentElimination sets an argument of a variadic callee to undef at every call
when the callee has no use of it. rdi is unset, so the first parameter had no use at that pass. esi is still passed,
so the mask HAD a use at that pass, and the use was gone before code generation.

**The mechanism (round 1174B, two compiles, both as predicted; rounds 1180B to 1190B, nineteen functions).** The pass
order of the 3.7.1 link (lib/Transforms/IPO/PassManagerBuilder.cpp, addLTOOptimizationPasses): IPSCCP, GlobalOpt,
ConstantMerge, DeadArgumentElimination, InstCombine, the inliner. A mask ANDed with an element of an aggregate
variable that is never written and is LOCAL at the link: IPSCCP does not track an aggregate's elements; the first
GlobalOpt replaces the load with the initial value 0; DeadArgumentElimination still sees `and mask, 0` using the
mask; the InstCombine after it folds the AND away. With such a variable the callers come out as the base has them
(0xed7280 equal, 327 bytes). The variable itself leaves no byte: it is folded out of the base, so it has no address
and tools/module_boundary.py's proofs (reads and stores of a D_<hex> label) cannot apply to it.

**Source forms excluded (from the pass order above; none of these five was compiled, and each is a prediction
until it is: round 1168B reasoned three of them, the rest are the supervisor's reading).** A global with external linkage that stays external at the link: the load is not folded
and the function reads esi (not the base). A scalar variable: IPSCCP folds it before DeadArgumentElimination and the
callers leave esi unset (not the base). A file-static in the trace function's unit: the unit's own pipeline folds the
AND before the link, with the same result. A template's static member or an inline function's static array: they
reproduce the bytes (compiled, round 1174B) only because the module tool makes used inline definitions local; refused
as declarations chosen for their linkage. An argument kept by an attribute or a volatile read: banned, and the body would read esi.

**The decision.** A plain variable of the sound library, declared in a header and defined in the trace function's
unit, zero-initialised, `/* derived name */`, with the evidence on its definition: what the bytes fix (a use of the
mask that survives the link's DeadArgumentElimination and folds after it; the element's width from the AND) and
what they do not (the aggregate's length and the index, which are the writer's choice and say so). It is made local
by a row `<symbol> folded <unit>` in config/local_data.base.txt. tools/game_module.py refuses the row unless that
unit alone defines the variable (zero, external linkage), no unit's unoptimised IR stores it, and the base has no
address for the name; if the variable survives into the module, the gate's layout refuses it (no address in the
base). This follows D74 (a variable local to the optimiser when the base was built) for a variable whose proof is in
its reader's callers, not in its own accesses.

**The bar.** One row kind, no flag and no compiler change. A folded row is accepted only with (a) a count of call
sites in the base that still pass the argument the reader does not read, (b) the other source forms excluded, each
marked as compiled or as reasoned from the pass order, and (c) the whole gate passing with every existing row equal. A variable invented to change a loop's shape or
an inlining decision, with no caller-side trace, is not a folded row (round 1190B's loop bound: refused).

**Compiled since (round 1199B, one compile each, both as predicted).** The table with external linkage and no folded
row: FUN_00ef9ba0 reads esi (`mov [rbp-0x204], esi`, 3,063 bytes), which the base does not. A scalar `u32` in place
of the array, made local: FUN_00ed7280's callers' form is lost (72/90, 322 bytes for 327, no `mov esi, 0x1000`): the
callers leave esi unset, which the base does not. The file-static form and the kept-argument forms remain predictions.

**Whole-binary measure.** The tool change and the first folded row (`sndxTraceMasks`, with twenty functions of the
sound library that call the trace) are in one commit: its gate has every existing row equal and the twenty equal. A
run of the same gate with the tool change and NO folded row (the commit's first attempt, which failed on one unrelated
new row, FUN_007951c0, since pruned) had every existing row equal.


## D102. A pointer the optimiser held local, address never taken: a row of local data, `<symbol> untaken` (2026-12-07)

**The question.** The renderer's instance pointer D_5835fb0 is read in 111 functions. In eight of them
the base keeps a value loaded from it across stores made through pointers read out of the object, and
reads the global again only after a call: FUN_00e5ab20 loads it at 0xe5ab2a, stores `mov qword
[rbx+0x46f0], rcx` at 0xe5ab47 (rbx from `[rax+0x2d8]`), uses rax again at 0xe5ab67 (`mov rcx,
[rax+0x2d8]`) and reads the global again only at 0xe5ac26, after the Release call at 0xe5ac08. Every
draft written with the variable external re-reads it after each such store (FUN_00e5ab20 414 bytes
for 386, `mov rax, [rip]` at +0x47; FUN_00bc4740 582 for 552, at +0x52; FUN_00bafc90 536 for 515).
How does the gate's module give the base's loads?

**The mechanism (llvm-3.7.1, read).** The link pipeline runs GlobalsModRef before LICM and GVN
(lib/Transforms/IPO/PassManagerBuilder.cpp, addLTOOptimizationPasses). GlobalsModRef tracks only a
variable with LOCAL linkage none of whose uses takes its address (lib/Analysis/IPA/GlobalsModRef.cpp
AnalyzeGlobals :208-243, AnalyzeUsesOfPointer :252-293). For such a variable alias() answers NoAlias
against every location whose underlying object is not the variable (:493-515), so GVN keeps a loaded
value across any store through another pointer; a direct call is answered from what the callee and
everything it reaches store, and anything that reaches a declaration other than an intrinsic knows
nothing (getModRefInfo :551-562, AnalyzeCallGraph :380-410), so the value is read again after the
calls these functions make (each reaches an import or an indirect call). With the variable external
none of this applies, and clang's types give every pointer one type: a pointer store may be the
variable, and GVN reads it again.

**Evidence (round 1495E's census, re-measured by the proof in round 1499B).** 0x5835fb0: 311
instructions name its eight bytes, all whole-width at +0: 309 loads, 2 stores (0xb8e5c9 in the
constructor FUN_00b8c400, `mov qword [g], r14` with r14 the constructor's `this`; 0xb8fd00 in the
complete destructor FUN_00b8e610, a store of 0), no `lea`, no relocation names it. Eight functions keep
a loaded value across a store through a pointer read from it and read the global again after a call
later in their text: FUN_00b9ced0, 00bafc90, 00bc4740, 00c2ec20, 00df3670, 00e58a70, 00e59f80,
00e5ab20 (scratch b1499/loads8.txt lists every load of each and the calls between). Over every game
data word loaded whole by game code (2,409), 1,193 have their address never taken; the kept-and-read-
again-after-a-call form holds for five of them and for none of the 1,216 others (b1499/allwords.txt):
0x5835fb0 (eight functions), 0x5938c40 (FUN_001bd010), 0x5a8e0e0 (FUN_00ef4890), 0x5ace488
(FUN_00f16b10), 0x5a8e010 (FUN_00eddac0).

**What the measure shows (round 1499B, tree b, the single-unit module).** With the row, FUN_00e5ab20
is equal (386 bytes), FUN_00bc4740 goes from 20/118 to 89/115 (561 for 552), FUN_00bafc90 (tree c's
draft) from 536 to 515, equal; no matched row of the 33 units that read the variable changes a byte
(sha256 of every function compared before and after), and the whole game module with and without the
row gives the same: 52 rows equal and identical, only the two drafts move.

**Source forms the bytes exclude.**
- The variable external (the gate's form before this row): the drafts above, compiled, re-read it
  after each store; the base does not.
- One local copy of the pointer for the whole function (`Renderer *r = D_5835fb0;` and `r->` after):
  in all eight functions the base reads the GLOBAL again after a call later in the function; a copy
  would outlive the call (in a register the call saves, or on the stack) and the global would not be
  read again. Compiled for FUN_00e5ab20 (round 1081S): the copy stays in r12 (`push r12`, 384 bytes).
  This form is real elsewhere: the matched FUN_00f02010 (0x5a8e0e0) keeps its value across a store
  with the variable external through such a copy (`Settings05a8e0e0 *settings`), and reads it nowhere
  after a call; that is why the proof requires the read again after a call (a function like it does
  not count).
- A file-static: the variable is read from 27 units of this tree and 111 functions of the base, one
  address; the source declares it for every file.
- An attribute or qualifier on the declaration (`__restrict`, a pragma): banned (no bytes of their
  own), and none gives GlobalsModRef's answer for a global.

**Not excluded, said plainly.** A copy whose life ends before the function's first call: a block-scoped
local, or the parameter of an inlined helper given the pointer (`bind(D_5835fb0)`), gives the kept
segment with the variable external, and the global read after the call is the source's own read. The
bytes cannot exclude it in any of the eight. What weighs against it is that it would have to be
written the same way in every one of the eight renderer functions (and in the sound library's
functions for the other words), while the drafts written as plain `D_5835fb0->` reads come out
equal with the row.

**The decision.** A row `<symbol> untaken` in config/local_data.base.txt, for a pointer-width variable
that was local to the optimiser when the base was built and whose address is never taken.
tools/module_boundary.py untaken_proof accepts a row only when the base shows, over the WHOLE
executable's code and relocations: (1) every access of the eight bytes (read by width, so an
overlapping neighbour counts) a whole-width load or store at +0, no exchange or locked access, no `lea`,
no relocation, at least one load; (2) in some function a register loaded from it read again after a
qword register store or a byte store through a pointer read out of [register + offset], with no call,
`ret`, `jmp`, fence or access of the variable between (text order, 40 instructions), in a function
that reads the variable again after a call later in its text; (3) no contradiction: no load of it read
again in the same block (no jump, jump target, store of any kind or locked instruction between) after
only direct calls whose whole reach is known game code that never writes it (no indirect call, import
other than memcpy, memmove, memset and the stack guard's failure call, or library callee). A local
variable cannot give (3) and an external one does. A re-read after a STORE is not a contradiction: a
volatile or ordered store clobbers every load whatever alias analysis answers
(lib/Analysis/MemoryDependenceAnalysis.cpp:544-565), and on x86 it is a plain `mov` (FUN_00f00fd0
re-reads 0x5a8e0e0 after `mov byte [rax+0xf0], 1`, beside a `lock cmpxchg`). A re-read with nothing
between is not one either: no linkage gives it. A thread-local is refused.
tools/game_module.py gives the row's variable internal linkage in step 3a with the other kinds
(`opt -internalize`, symbol table compared), refuses the module unless every use of the variable in
its units' unoptimised IR is a load from it or a store of another value to it, and gives its stand-in a
writer, `__standin_writer_<symbol>(T *value)`, storing its argument: with no store a local variable is
constant at its null initialiser and GlobalOpt folds every load (ProcessInternalGlobal,
InitializerStored); a constant stored once has the loads' trapping uses rewritten to it
(OptimizeOnceStoredGlobal, OptimizeAwayTrappingUsesOfLoads); the result of an allocation stored once
is GlobalOpt's TryToOptimizeStoreOfMallocToGlobal and GlobalsModRef's indirect global
(AnalyzeIndirectGlobalMemory); an argument is none of these, and is what the base's constructor
stores (`this`). The writer goes when a file defines the variable, and the module is then refused
unless some unit stores into it a value that is not a constant.

**The proof's answer on the base.** D_5835fb0, 0x5938c40, 0x5a8e0e0, 0x5ace488 and 0x5a8e010 are
accepted; the contradiction is decidable at no site of the base: 530 loads are read again in the same
block after direct calls alone, and every one of those callees reaches an import or an indirect call
(b1499/rereaddbg.py, whyclean.py). It refuses, in the self-test: a thread-local (D_16dc088), and
made-up functions with the address taken, a narrower access, an overlapping offset, an atomic
exchange, a value kept only in a function that never reads it after a call, no value kept, and a
re-read after a call that never stores it; it accepts a re-read after a byte store and after a call of
an import.

**What it does not explain.** FUN_00e5af60: it reads D_5835fb0 at 0xe5afd0, uses it once before the
vcall at 0xe5b079, reads it again at 0xe5b07f into r14 and keeps r14 ACROSS the Release call at
0xe5b0b8 (`mov r14, [r14+0xbd8]` at 0xe5b0d7). GlobalsModRef answers mod/ref only for a direct call
(getModRefInfo needs getCalledFunction, :555), so no linkage keeps the variable's value across an
indirect call: there the source holds a copy (a local or an argument). Its draft must write one; the
row does not give it.

**What the proof can still miss.** An address formed otherwise than RIP-relative or by a relocation;
property 2 read in text order and through one level of pointer read out of the object; a store the
type would separate from a pointer (a 64-bit integer, a bool rather than a char), which the bytes do
not show and the drafts' builds measure; the contradiction only where every callee's reach is known.

**Excluded as gate forms.** Internalising every variable of the module (D50: the base keeps what no
caller reads); widening the one-bit or once-stored proofs (their conditions are about other
transforms); a flag or compiler change (none is involved: this is the link's own pass on a local
variable).

**Trigger to revisit.** A matched row that changes when a row is added (measured: none for
D_5835fb0); a unit taking the variable's address (the module refuses it); a contradiction site in a
function written later (the proof reads the base, so only a change of the proof can add one).

**Measured (round 1529S, 2026-12-07).** The proof is necessary, not sufficient. Of the five
pointers it accepts, four were each added alone and the whole game module compared before
and after, function by function: D_5ace488, D_5a8e010 and D_5938c40 leave every matched row
unchanged (all 9,877 game rows for D_5938c40) and are rows; with D_5938c40 the drafts
FUN_008ebf40 and FUN_008e6520 become equal. D_5a8e0e0 is NOT a row: with it the matched
FUN_00f02560 falls from 57/57 to 15/57, because the base reads the global again at 0xf025ca
after plain stores (0xf0259f to 0xf025c1) with no call between, which a local, untaken
variable would not need. So a row of this kind also needs the module-wide measurement; the
proof alone does not license it.

**Further (2026-12-30, round 2894E): the store may be through the loaded value itself, and a direct jump is followed.**
The proof read only a store through a register other than the one holding the loaded value, and stopped at
any `jmp`. Neither limit follows from the mechanism: with the variable external, the value loaded from it is
a pointer the optimiser knows nothing of (BasicAliasAnalysis tells a loaded pointer from an alloca or a fresh
allocation, not from a global), so a store through it may be the variable and the next read of the variable
is a load; and a path through a direct jump inside the function is a path the code takes. `_untaken_kept`
(tools/module_boundary.py) now reads both; the self-test gained an accepted shape (the value kept over two
byte stores through itself, the variable read again after a call) and a refused one (one byte store through
it, then the variable read again). Evidence in the base for `D_5a8df90` (the sound library's one record
pointer; 39 sites, 37 loads, 2 stores, address never taken, no relocation): FUN_00ebf860 loads it at
0xebfb56, jumps to 0xebfb71, stores four bytes through it (0xebfb71, 0xebfb78) and reads it and the field
loaded before the stores (`rcx`, 0xebfb7f; `[rax]`, 0xebfb84) with no load between, and reads the variable
again after the calls at 0xebfb93 and 0xebfba8 (0xebfba1, 0xebfbad); the same in FUN_00ebff80 and
FUN_00efe640 (kept=9 in 3 functions, read again after a call in each, reloaded=0). The six earlier rows
prove as before. Measured before the rule was read (tree e, mini r330a): with the name local our
0xebfb20 to 0xebfbc4 is the base's stretch (205 of 233 instructions aligned for 198), with it external ours
loads the variable again after each byte store. The row `D_5a8df90 untaken` is added
(config/local_data.base.txt) and stands with the gate.


## D103. The loop unroller counts an atomic read-modify-write as an expensive operation: unrollcost-01 (2026-12-07)

**The question.** Over the constant loops of the game line no single threshold on 3.7.1's loop sizes
separates the loops the base unrolls from those it keeps. Matched rows unroll at 149 (FUN_01367430,
FUN_0136a950, no atomics), 126 (FUN_00bd5850) and 122 (FUN_0048f8f0), while the base keeps rolled the
10- and 11-element array-destroy helpers (132, 145: one atomic per element, the name's reference count),
NamedValueList<10>'s destructor (132), the five-member destroys (132, 147) and FUN_00ccd350's two-pass loop
(140, ten atomics) (round 1586D, scratch d1586 and x1631/unroll.md, reading 1). D58's interval (119, 132]
would roll FUN_01367430 and FUN_00bd5850, which are matched. What does the base's unroller count?

**The mechanism (llvm-3.7.1, read).** Both unroll passes of the unit pipeline (SimpleLoopUnroll,
PassManagerBuilder.cpp:260, and the late LoopUnroll, :385) size a loop with ApproximateLoopSize
(LoopUnrollPass.cpp:545-570): CodeMetrics::analyzeBasicBlock's NumInsts (CodeMetrics.cpp:166), one
TTI.getUserCost per instruction (TargetTransformInfoImpl.h:403-436), whose default, getOperationCost
(:47-49), gives an atomicrmw or a cmpxchg TCC_Basic, 1; neither BasicTTIImpl nor the X86 target overrides
it. A loop is unrolled fully when (LoopSize-2)*TripCount+2 (:795) is at most the threshold, 150 (:41).
The dynamic-cost analysis is off (`unroll-max-iteration-count-to-analyze` 0, :477-480); partial and
runtime unrolling are off on btver2 (no LoopMicroOpBufferSize, BasicTTIImpl.h:245-249); the link stage
runs no unroll pass (addLTOOptimizationPasses). So the unit stage decides, by that one sum. No upstream
release from 3.8.1 to 9.0.0 gives an atomic a cost of its own (the patch header).

**The evidence.**
- Round 1586D (x1631/unroll.md): 319 constant loops measured by bisecting `-unroll-threshold` per unit
  (209 unrolled in the base, 110 rolled; 293 in matched rows). With size + k per atomic, one threshold
  fits for k = 2 (T in [149, 151]) and k = 3 (T in [150, 151]); k = 0, 1 and 4 do not. The bounds:
  the 10-element helpers (132 + 10k > 150, k >= 2), FUN_00bd5850 (126 + 8k <= 150, k <= 3), the
  nine-element rows (119 + 9k <= 150), FUN_010ff0d0 (152, no atomics, rolled, T <= 151). A per-call
  surcharge fails at FUN_0048f8f0 (20 calls unrolled force k <= 1).
- Round 1591D (d1591/notes.md, Round 1591D; d1591/dump.tsv, x1631/dump.tsv): a scratch opt printing the
  unroller's own LoopSize, trip and atomics for every constant loop of the stage 1 of all 6,902 matched
  game units: 1,561 loop lines, 519 in matched functions. fit2.py: k = 3 gives T in [150, 151] (below:
  FUN_0136a950 149, FUN_00bd5850 150; above: FUN_004066c0 and FUN_00daf420 152, no atomic) with one
  matched row set aside, FUN_01380010. k = 4 fails (FUN_00bd5850 158, the nine-element rows 155,
  FUN_014990c0 154). The stock 150 is inside the k = 3 interval, so the threshold is the build's own.
- The scratch candidate (d1591, single-file modules, both stages): the twelve held array-destroy helpers
  and the drafts FUN_0138fd60 and FUN_01350320 come out equal; every row at risk that was equal stays
  equal (FUN_00bd5850, FUN_004622a0, FUN_00477650, FUN_008aae30, FUN_00a663f0, FUN_00abe270,
  FUN_00abe490, FUN_0134c7d0, FUN_01367430, FUN_0136a950, FUN_010ff0d0); k = 2 and k = 3 agree on all.
- The whole module under the candidate (tree x at f287021e, the supervisor's run of rows.py over every game row: scratch landing/tmp/x/rows_all.txt): `rows 9959 bad 1`. The one row:
  FUN_013b8f60 (leaf_013b8f60.cpp), Object016ba510's complete destructor, five references at +0x240:
  trip 5, size 31, 2 atomics, 147 stock, 177 under the rule; the base unrolls them (804 bytes), the
  rule rolls them (336). The base keeps the very same loop rolled in FUN_0138fd60 and FUN_00a43ff0
  (x1620/four.md, first table): no rule on these numbers alone can split the four, so the split is in
  what each unit's stage 1 was given.
- Round 1620X's compiles (x1620/four.md, second table): (1) Ref00503fb0's destructor out of line with an
  extern template declaration: FUN_013b8f60 equal, but its deleting destructor FUN_013b9290 then inlines
  the complete one (one block of seven calls, InlineCost.cpp:1075-1080), where the base calls it
  (0x13b9299): refuted. (2) The five as AtomicRef0045c470<Object016b9108>, the reference class whose
  destructor the base keeps one out-of-line copy of (0x1346b00, handed to atexit by 14 units, called
  by none), its destructor defined outside the class and declared `extern template` beside the class,
  the reference at +0x288 left of the inline class: FUN_013b8f60 202/202, FUN_013b9290 11/11, 0x1346b00
  equal. (3) The same form on leaf_0137ffe0.cpp as an array: FUN_01380010 unrolled. Whole module:
  FUN_013b8f60, FUN_013b9290, FUN_01380010 (235/235, as an array), FUN_0138fd60 (rolled) and
  FUN_00a43ff0 (rolled) all equal: `rows 9959 bad 0` (x1620/rows_all.txt).
- This round (x1631): with the eleven helpers and seven drafts as rows, the module rebuilt,
  `rows 9977 bad 0` (x1631/rows_final.txt) and presize 0/0 (x1631/presize_final.txt). Where the
  declaration stands is what the IR's other loops of the type allow: x1631/extern.md.

**The decision.** The game line's compiler takes one more patch,
tools/patches/llvm-3.7.1-unrollcost-01-atomic-loop-size.patch: in ApproximateLoopSize, after
CodeMetrics' count, each atomicrmw and cmpxchg of the loop adds TCC_Expensive - TCC_Basic (3), so it
counts 4, as an expensive operation (FDiv, SDiv) does in getOperationCost (TargetTransformInfoImpl.h:
63-69). The source form that goes with it: a run of counted references the base unrolls although its
release is in line elsewhere is a run of AtomicRef0045c470<T> whose destructor is defined outside the
class template (tlg_game_node.h) and declared `extern template` beside the class that holds the run
(tlg_game_object016ba510.h, leaf_0137ffe0.cpp), instantiated once (leaf_01346b00.cpp, the base's
0x1346b00): the unit stage unrolls five calls and the link inlines them.
NOT changed: the threshold (150) and the unrolled size's form; CodeMetrics and getUserCost, so
LoopRotate's header size (LoopRotation.cpp:365-371), LoopUnswitch's loop size (LoopUnswitch.cpp:
264-270), the inliner (InlineCost.cpp tests getUserCost only against TCC_Free: :444, :475, :492, :916),
SimplifyCFG's (:228-232) and CodeGenPrepare's (:3862) speculation costs; fences and atomic loads and
stores. The same count made in getUserCost would also move LoopRotate and LoopUnswitch: the patch is
the narrower form and gives the same unroll decisions.

**What it does not explain.**
- FUN_00edc860 (74) and FUN_00ede120 (114), the eight crossfaders: rolled in the base at sizes no rule
  of the pass rolls; their count is external at the unit stage (cookbook 13540; the notes in
  leaf_00edd500.cpp).
- FUN_00ed7b50 (34), four resources: rolled, and the bytes show no field the count comes from.
- FUN_0069af80 (74): the base's stage-1 body is larger because a callee in another file used the
  results (its note).
- The helper FUN_00a96710 (func_00a95bd0.cpp, `__cxx_global_array_dtor.22`): equal by content
  (`__cxx_global_array_dtor.22.3810`), but the gate cannot name it: its array D_58299a0 is external
  (read from FUN_004315b0 at 0x437f32 and FUN_003fd0a0 at 0x3fde14, x1631/xref.py), so its IR body
  reaches none of the unit's own named objects (match_check.compiler_local_aliases). It stays a draft.

**Trigger to revisit.** A matched row with an atomic in a constant loop whose unrolled size (3.7.1's
own count) lies in (150 - 3n, 150] for n atomics over the unrolled passes, and which the base unrolls:
the rule rolls such a loop, so k = 3 would be too large there and the fit is reopened.

## D104. The spill weight of a split interval follows the split's copies: remat-01, a forward port from 3.8 (2026-12-09)

**The question.** FUN_00c9e480 and FUN_00c9e680 keep a mutex's result in r12d across the code that
follows (`mov r12d, eax; test r12d, r12d`); the build spilled the result and kept in r12 the
COPY-defined remainder of a frame address that greedy had split (round 1657E, scratch e1657: the
allocator's dump). The same link bitcode through 4.0.0's code generator alone gives the base's
registers at that point. What does the base's allocator weigh differently?

**The mechanism (llvm-3.7.1 and llvm-4.0.0, read).** The weight of a live interval is halved when
every value of it can be rematerialised (CalcSpillWeights.cpp, `totalWeight *= 0.5F`). 3.7.1's
isRematerializable (CalcSpillWeights.cpp:75-93) asks the instruction that DEFINES each value; after a
live-range split that instruction is the split's COPY, so the remainder of a rematerialisable value
(a frame `lea`, a constant) keeps its whole weight and is not evicted for a value that cannot be
remade. 4.0.0's (CalcSpillWeights.cpp:76-126) follows the copy to the value it copies while both
registers come from one original register (VirtRegMap::getOriginal), "the inline spiller can
rematerialize through these copies, so the spill weight must reflect this". The release 3.8.1 already
has the VirtRegMap in VirtRegAuxInfo (tools/cc/llvm-3.8.1/include/llvm/CodeGen/CalcSpillWeights.h:23,
55, 63, 75); 3.7.1's and 3.6.2's headers do not: the change is upstream's, made between 3.7 and 3.8.

**The evidence (scratch landing/tmp/xremat; tree x at ea191160, the compiler of the tree plus this one
patch).**
- Every game row: `rows 10066 bad 0` (rows.py over every row of the game module: rows_all.txt).
- The census of every function of the module that has no row, against the same tree's census under
  the installed compiler (landing/tmp/a1685.txt): 28 functions equal that were not, none lost (27 are rows: FUN_00b4b3d0 waits on its static's address)
  (new.txt): FUN_004d1d80, FUN_004eadf0, FUN_004fde80, FUN_008448f0, FUN_008d6160, FUN_008d6df0,
  FUN_00ad0a80, FUN_00b4b3d0, FUN_00c9e480, FUN_00c9e680, FUN_00d48920, FUN_00d51e60, FUN_00d85980,
  FUN_00d96630, FUN_00d97520, FUN_00d9cfb0, FUN_00db9340, FUN_00dbc620, FUN_00dc75e0, FUN_00dc7750,
  FUN_00dc7cd0, FUN_00dc7e50, FUN_00dd41f0, FUN_00e5d580, FUN_00e5f730, FUN_00e6f330, FUN_0102fae0,
  FUN_012adc80: ten of the script VM, the rest across the game. No source was changed for any of them.

**The decision.** The game line's compiler takes one more patch,
tools/patches/llvm-3.7.1-remat-01-spill-weight-traces-split-copies.patch: 4.0.0's isRematerializable
and the VirtRegMap handed to it by the three allocators' callers and LiveRangeEdit, nothing else of
4.0.0's file (the register-mask test on zero-length intervals is not taken). It is a forward port of
an upstream change, the seventh of the line; it is narrower than any source form (no source form
moves a split remainder's weight) and it is region-wide: one rule, 28 functions, no row lost.

**What it does not explain.** The post-RA scheduler ties (lockinc-01's class), the anti-dependency
breaker's rename of a `mov ecx, -1` (round 1674E), and the allocation question of round 1681E (a stack
address remade before each call) are other mechanisms and stay open.

**Trigger to revisit.** A matched row that needs a split remainder kept at its whole weight.

## D105. Demanded vector elements pass through a bitcast: bcdemand-01, a forward port from 3.8 (2026-12-11)

**The question.** Three floats loaded as a vector with a zero fourth lane (x and y as one double, z by
`vmovss`, `vunpcklpd`, then `vblendps 8` with a zero register) appear at 145 sites of the game region, 144 of
them in 0xe99000 to 0xeb3fff (round 380D's census, scratch d380/census2.py). Under 3.7.1 the build keeps an
`insertelement <2 x double> %v, double 0.0, i32 1` under the bitcast to four floats, an extra zero of the
double's upper lane the base does not have; the drafts FUN_00eaaf80 and FUN_00eb28a0 differed by it alone.

**The mechanism (read; the patch header has the lines).** 3.7.1's SimplifyDemandedVectorElts stops at a bitcast
between vectors whose element counts differ ("Untested so far. break;", InstCombineSimplifyDemanded.cpp:1093
and 1105). Upstream r248784 (2015-09-29, D12935, "[InstCombine] Improve Vector Demanded Bits Through Bitcasts",
first released in 3.8.0) looks through it. Bracketed with the prebuilt releases on a draft's bitcode
(`opt -instcombine`): 3.7.1 keeps the insert; 3.8.1, 3.9.1 and 4.0.0 drop it (round 380D).

**The evidence.**
- Round 387D (docs/NOTES.md): five functions measured both ways: one equal only with it, none against; held
  then at "ten for and none against", because two functions did not pay for a reinstall.
- This round (scratch landing/tmp/xbcd; tree x at d3d767e1, the compiler of the tree plus this one patch): the
  whole game module: `rows 10141 bad 0`; the census of every function with no row: four equal that were not
  (FUN_00ea08e0, FUN_00ea0b80, FUN_00eaaf80, FUN_00eb28a0), none lost. Every function the tree has written
  that holds the shape is for it; the other 39 of the 43 functions that hold it are unwritten.

**The decision.** The game line's compiler takes tools/patches/llvm-3.7.1-bcdemand-01-vector-bitcast-demanded-
elts.patch: the whole code change of upstream r248784 and nothing else. The bar of round 387D was a cost bar
for a reinstall on two functions; the measurement it lacked was the whole module, which is now clean in both
directions. It is a forward port of an upstream change of the same weeks as D104's, narrower than any source
form (no source spelling removes the insert under 3.7.1: round 380D's forms), and region-wide: 145 sites.

**Trigger to revisit.** A function that holds the double load and matches only with the insert kept.

## D106. The developers marked a class of functions never-inline: one `NOINLINE` macro on their definitions (2026-12-12)

**The question.** 125 callees of the game region are called out of line at every site in the base although this
build inlines them (class K). Round 1794F classed each by cause from the base's bytes
(`.claude/handoff/scratch-archive/f1794/classk.md`, `classk_cause.tsv`): 71 have no cause but a property of their
own definition.

**The evidence.** For those 71: (1) their bodies are rows, byte-equal to the base's, and cost 0 to 175 against an
inline threshold of 262 or 393 (`InlineCost.cpp`, LLVM 3.7.1), so a larger original body is excluded; (2) callers
and callees are in one object (the game's seven CIEs are byte-identical: a separately built library is refuted);
(3) none is recursive, address-taken or followed by `ud2`; (4) a marked constructor's complete-object form is a bare
`jmp` to its base-object form (FUN_0020c3b0 to FUN_0020d740, FUN_00206950 to FUN_00206a90), which this compiler
emits only when the base-object constructor cannot be inlined; without the mark neither form is emitted at all.
In stock 3.7.1 only `NoInline` (or interposable linkage, excluded by (2)) refuses inlining at every site
(`InlineCost.cpp:1384`). The functions are the vector and quaternion helpers, some constructors and thunks: what an
engine team marks.

**The decision.** One macro, `NOINLINE`, defined once in `src/include/tlg_types.h` and written on the definition of
a function only where the base shows all of: every call site a call (xref), no inlined body twin in any caller
(twin search), and this build inlining it though under the threshold. The definition line is the one exception in
`tools/dev_native_allow.txt`; the checker still refuses the attribute anywhere else. This supersedes the earlier
working rule "never write noinline" for functions with this evidence, by the maintainer's yardstick (what the
developers wrote).

**The measurement.** Round 1796F (taken back) and round 1824F (kept): 68 marks; 186 rowed units that define or
reference a marked function hashed before and after: no rowed function's bytes moved. 25 functions become equal
only with the mark (the eighteen 329-byte joint copies and seven others); rounds 1826F and 1828F add six marks on
the same evidence (FUN_013f3530: 8 sites; FUN_013f3b50: 1; three constructor bodies; FUN_00fbd3b0: 88 sites in 58
functions) and their rows. 519 unwritten functions call only marked callees of the class; 282 have every other
callee ready.

**Added 2026-12-24 (round 2386D).** FUN_01063f20 (128 B, a row) takes the mark on the same evidence: its three
call sites (0x1057848, 0x1057867, 0x105788b, all in FUN_010532f0) are calls, no data word holds its address, the
caller holds no copy of its body (its constant 59.999996f is multiplied nowhere there), it calls nothing and is
not recursive; without the mark this build inlines it at the three sites (cost 80 of 175). Measured in a mini of
311 units: the same 1,004 of 1,009 rows equal before and after, FUN_01063f20 itself equal, the caller's part at
0x105573d from 131 to 169 of 267 aligned. Its twin FUN_0101e320 is not marked.

**Added 2026-12-26 (round 2666Q).** FUN_0113fa30 and FUN_0113f4e0 (both rows) take the mark on the same evidence:
all nine references to FUN_0113fa30 and all six to FUN_0113f4e0 in the base are calls, with no jump and no data
word; no caller holds a copy of either body (the two candidates at 0x1118f27 and 0x1119092 are another
computation); without the mark this build takes both in line at their nine sites in FUN_01114f30 (0x111da0d,
0x111eeb8, 0x111eefc, 0x111f15e, 0x111f1a2, 0x111f357, 0x111f39b; 0x111e489, 0x111f82c). Measured in a mini of 175
units: the same 762 of 819 rows equal before and after, both callees equal, the caller's frame from 0x880 to the
base's 0x800.

**Three more marks (2026-12-29).** FUN_0126ed30 (landing 2676), FUN_0128e1e0 and FUN_0128e2b0 (landing 2686)
carry the mark on the same three conditions, each shown on the base: every site a call (0x125fabc; 0x1282439,
0x1282499, 0x12824f6, 0x128da96; 0x128273b, 0x1283bbd, 0x128dacc, 0x1486b81), no copy of the body in a caller
(the first twelve instructions sought over the text segment), and this build inlining each without the mark
though under the threshold: costs 235 against 262, 165 against 225 and 255 against 393 (the compiler's own print).
235 and 255 lie above the 0 to 175 of the 71 functions this decision was written from; that range is the
evidence's, not a condition: FUN_01047230, marked before and of the same body as FUN_0128e2b0, costs 255 against
393 as well. With the marks FUN_0125f2c0 (5,293 B) and FUN_0128d040 (3,049 B) are rows; without them 313 for
303 B and 3,266 for 3,049 B. A mark is not written where the callers are equal without it (FUN_013e8590).

**Not covered.** The class's other causes stay as they were: recursion and noreturn sites (the compiler's own
refusal), callers in another object (D91), late devirtualisation, and costs at the threshold.

## D107. A member class whose empty constructor is defined out of line (2026-12-12)

**The question.** In some constructors the base places a merged zero fill (a `memset`-style wide store) earlier than
this build does, with later zero stores left apart. MemCpyOpt places a merged fill where its forward scan stops, and
the scan stops at any instruction that may touch memory (`MemCpyOptimizer.cpp:388-395`, LLVM 3.7.1). Nothing in the
base's bytes sits at the stopping point.

**The reading.** A call that exists when the unit is compiled and is gone after the link: the constructor of a member
object, defined in another source file with an empty body. At the unit stage the call stops the scan exactly at
that member's place in the initialisation order; the link inlines it to nothing. A member class with its
constructor in a `.cpp` is ordinary C++.

**The rule.** The form is used only where the base shows all of: the fill ends exactly at the member's offset; the
member's bytes are never stored by the constructor (nor read by the destructor); and no value the base forwards
across that point would be clobbered by a call (a `lock cmpxchg` with a known-null old value after it refutes the
form: FUN_004b4ea0, FUN_008e45b0). The class has a derived name; its unit is named by content
(`member<addr>.cpp`); the note cites the fill's address.

**The measurement.** FUN_00846c90 (WaterSampler's constructor): 249/308 to 308/308, fill order the base's
(member at +0xe8). FUN_010644d0: 140/143 to 143/143 (Part016c1128's +0x8, fill at 0x1064689). Two drafts' fills move
to the base's place (FUN_00e57ec0, FUN_00e56c10). Refuted by the bytes at FUN_004b4ea0, FUN_008e45b0, FUN_00ca74d0.

## D108. The try-lock ends with a compiler barrier: D88 is reversed for it (2026-12-13)

**The question.** The base saves and restores the flags (`pushfq; pop r .. push r; popfq`) between a
`lock cmpxchg` and the branch on its result at 6,415 sites in 1,947 functions of the game region
(`.claude/handoff/scratch-archive/s1794/pushfq.md`, `pushfq_census.tsv`). No row held one; D88 had removed an
unevidenced barrier from `compareAndSwap` and returned 473 rows to drafts.

**The mechanism (LLVM 3.7.1, read).** The exchange's flags are an EFLAGS copy glued to the exchange
(`X86ISelLowering.cpp:18017-18029`). When a node that defines EFLAGS must be scheduled while those flags are live,
the bottom-up scheduler inserts cross-class copies (`ScheduleDAGRRList.cpp:1267`, `:1445-1490`), which
`copyPhysReg` emits as `pushfq; pop` and `push; popfq` (`X86InstrInfo.cpp:3903-3923`). The one clobber that leaves
no bytes of its own is an empty inline-asm statement: clang adds `~{flags}` to every x86 asm
(`cfe-3.7.1 Targets.cpp:2280`). Fences lower to MEMBARRIER, which defines no EFLAGS; a seq_cst fence would emit
`mfence`, which the base does not have; a barrier before the exchange leaves no copy (probes, round 1794S).

**Where it is (the census of round 1820D, `d1820/cas.tsv`).** Every 32-bit `lock cmpxchg` of the game region,
by expected value: a constant 0 (the try-lock): 6,414 sites show the copy; a value loaded just before (the read
lock's count, in rows at 0xb45334, 0xce1674, 0xe87b44): none; the sound runtime's 136 zero-expected sites
(0xeae9a0 to 0xf1a0e2, its own helper): none. A compiler change would reach every exchange; the copy follows one
source helper. So the source has two helpers: `compareAndSwap` as it was, and
`tryLock(volatile int *)`: exchange 0 for 1, the barrier, return the value found.

**The decision.** `COMPILER_BARRIER()` is defined once in `src/include/tlg_types.h` (an empty asm statement, a
derived name) and used once, in `tryLock` (`tlg_game_node.h`). With or without a "memory" clobber the two forms
cannot be told apart at these sites (a volatile asm is never readnone, `CGStmt.cpp:2070-2084`); the plain form is
taken. The definition line is an entry of `tools/dev_native_allow.txt`; the checker refuses inline asm anywhere
else. D88's ruling is reversed for this helper only, by the maintainer's yardstick (what the developers wrote).

**The measurement.** 2,503 rowed includers of the header hashed before and after: no rowed function moved. 442
of D88's 467 measurable former rows are equal again, with the 8 drafts that differed only by the copy; with the
callee checks 437 are rows (round 1820D). Rounds 1822D and 1824D add 54 and 86 rows from drafts and from the pool
the copy had closed: 1,222 unwritten functions hold only this shape, 668 with every callee ready.

## D110. The task's debug registration: the constructor hands on the arguments it does not read (2026-12-13)

**The question.** `Object016c81c0`'s constructor (0xd68470) takes a name, a colour, a group and an id and reads only
the name. Built as one module, this compiler's dead-argument elimination replaces the three at every caller with
undef; the base keeps `mov edx / ecx / r8d` at each (0x1b73a4: 0xff00ff00, 16, 0x132; 0xc3a4b4: 0xfffaafbe, 4,
0x3a5; 0x8e2044: 0xff00ced1, 7, 0xcce). 110 new rows failed the module proof at 341 bytes against 357 for that
one reason (`.claude/handoff/scratch-archive/d1824/prove_land1823.out`, round 1826D's read of the linked module).

**The decision.** By the yardstick of what the developers wrote: values computed by 110 callers for a callee that
ignores them are the trace of a debug interface compiled empty in retail, as `src/game/debug_draw.cpp` already
is. The constructor ends with `debugRegisterTask(name, colour, group, id)` (derived name; arguments by const
reference, declared in `tlg_game_debug_task.h`, defined empty in `src/game/debug_task.cpp`). The values are used
when the dead-argument pass runs and the call is inlined to nothing after it. The form is allowed only with this
trace: arguments the base computes and the callee discards.

**The measurement.** Round 1828D's wide mini (the constructor's unit, the debug unit, three callers): before,
the callers are 341 bytes (61 of 88 instructions) and the constructor equal; after, FUN_001b7290, FUN_00c3a3a0
and FUN_008e1f30 are equal at 357 bytes and the constructor is equal at 868 bytes with no call left
(`d1828/log/wide28_after.out`). The module proof of this landing is the whole measurement.

**Addendum (the landing's module proof).** With `class Name;` forward-declared in `tlg_game_debug_task.h`, two
established rows moved in the module (FUN_00607090 256 bytes for 261, FUN_00331ba0 509 for 521) though neither
unit includes the header: `src/game/debug_task.cpp` is the second unit linked, so the module's first sight of
`Name` was an incomplete type. Five module builds bisected it (the round alone; without the call; without the
new creators; with the header including `tlg_game_name.h`: both rows equal again). The header includes the class.

**Addendum (2026-12-17): the barrier clobbers memory.** D108 said the empty asm and the one with a memory clobber
could not be told apart at these sites. That holds for the IR and not for the machine code. In FUN_00c573b0 (0xc5740c)
and its sibling FUN_00c575d0 (0xc5765c) the base stores the spill of `this` before it forms the lock's address
(`lea r12, [r15+0x30]`), and nowhere else in the game text does a try-lock have a spill between the exchange's
`pop`/`push` pair (scratch-archive/s1942/r142/pf.py). The post-RA list scheduler bounds that region at the two stack
instructions (TargetInstrInfo::isSchedulingBoundary); the `lea` has height 1 (its register is live out,
ScheduleDAGInstrs::addSchedBarrierDeps) and the store has height 0 while the asm clobbers only flags, so the `lea`
is always taken first (debug llc -debug-only=post-RA-sched, s1942/r142/pr.txt lines 286 to 332). With `~{memory}` on
the asm the store gains a memory dependence of latency 1 on it, the heights tie, and the store goes first: the base's
order; the function is then equal, 141 of 141 instructions (hand IR, s1942/r142 h2). `COMPILER_BARRIER()` is
`__asm__ __volatile__("" ::: "memory")`, the ordinary spelling of a compiler barrier, and the allow-list line of
tools/dev_native_allow.txt follows it. Measured in the whole module before landing: every established game row equal
(land1878).

**Addendum (2026-12-22): the bucket lock ends with the barrier too.** `lockBucket` (`tlg_game_namebuckets.h`) takes
the name table's bucket by a compare-exchange in a loop, as `tryLock` takes a lock; it has two users in the game,
FUN_013baad0 and FUN_00d66e30. FUN_013baad0 stood at 153 of 159 instructions at the base's 690 bytes: the base forms
the bucket's address (`lea`) and spills it (`mov [rbp-0x90], r15`) after the first exchange (0x13bab42), ours before.
Traced (scratch-archive/e2248/r2248/open_13baad0/model.md, log/ms2.txt): the IR and the list scheduler leave the `lea`
first in either form; in the machine scheduler an instruction behind the exchange with a latency and no byte holds the
exchange pending, the `lea` is then the only ready node and goes below it, and its spill follows. Every other
instruction of the block is in the base's bytes, so the base had such an instruction there. Source forms without it
were excluded by compiles: the address taken in the lock's own expression (h1: nothing moves). With
`COMPILER_BARRIER()` behind the exchange (h2) FUN_013baad0 is equal, 159 of 159, and FUN_00d66e30 stays equal: of the
helper's two sites one needs it and none refuses it. The reason is D108's own: the engine's lock-taking exchange
carries the barrier; the releases (`unlockBucket`, the 1-to-0 exchange) do not, and the compiler study's module
screens say the same from the other side (statement behind every 1-to-0 exchange: 14 rows lost; behind the count's
drop: 4 lost; behind `compareAndSwap` at other values: 0 lost, FUN_013baad0 newly equal; x1972 STATE.txt). D108's
census could not see this site: it counted the `pushfq` copy, which does not appear where `cmove; cmp` makes the flags
again. The same day the statement was measured in the two reference raises and REFUSED there (each loses an
established row by an inline decision, FUN_001b0a40 refuses it, and the copy and the assignment share a source line
yet differ: x1974/item2_raises_note.md): the barrier is a property of the lock-taking helpers, not of the atomics.
The module proof is the landing's gate: every established row equal with it (land2004).

## D109. The machine combiner prices a new root by every reader of its result: combuse-01, a local rule (2026-12-13)

**Withdrawn by D152 (2026-12-23):** the patch is removed; the debug value of a named sum is the reader that decides, in the released compiler. The text below is kept as the record of what was measured then.

**The question.** A three-term float sum (P+Q)+R whose first reader is a load-folded compare or add in its block
and whose other readers are in later blocks (the rsqrt and the multiply of a normalisation) is reassociated by this
build and kept as a chain by the base: FUN_002d6fc0 (chain 0x2d70b7 / 0x2d70bf, folded vaddss 0x2d70c3, vrsqrtss of
the sum 0x2d70d5 after the jbe), FUN_013939a0 (chain 0x1393a60 / 0x1393a6f), the seven copies of the FUN_0102ff00
body (0x102ff45, 0x1030081, 0x103012c in the first), FUN_00f530e0 (0xf53148, 0xf5318d), FUN_014312a0 (0x14313cf)
(rounds 1803X, 1807X, 1836X; scratch x1807/measure.md, x1836/measure.md). The same family's next sum (0x102ff7a,
folded compare 0x102ff7e, vrsqrtss 0x102ffcf) is rewritten in the base. What does the base's combiner price?

**The mechanism (llvm-3.7.1, read).** The X86 reassociation patterns (X86InstrInfo.cpp:6441, only under
UnsafeFPMath, :6443: the `src/game/` prefix's `-ffast-math`; `src/game/sndx/` has none, so the rule does not reach
it, config/flags.base.txt:209-210) are decided by
MachineCombiner's improvesCriticalPathLen: taken when ND + NL < RD + RL + RS (MachineCombiner.cpp:256-261, the
default path; 2-for-2 is not "fewer instructions"). NL, the new root's latency, is getLatency's (:181-210), which
takes the FIRST-MADE use only: reg_begin, one step (:196-198), and the operand list holds the def first and the uses
in the order they were added (MachineRegisterInfo.cpp:194-205). For a use in the trace NL is the operand latency; a
load-folded reader gets ReadAdvance<ReadAfterLd, 3> (X86ScheduleBtVer2.td:70), so NL is 0. At a depth tie (ND = RD,
slack 0) stock accepts 0 < 3 and rewrites the sum, although its later readers in other blocks wait the full latency.

**The bracket.** Both ends take the first use: 3.7.1 (:195-206) and 4.0.0 (tools/cc/src/llvm-4.0.0.src/lib/CodeGen/
MachineCombiner.cpp:198-201). No upstream revision of the file from June to December 2015 changes the choice of use
(e79b43a, e0fa8f2/r242277, 17caf32/r244020, 74ca312, 766589e/r252616; the rest NFC; round 1807X). This is not a port:
it is a reconstruction of the base's rule from its decisions, the line's next local rule with no upstream state.

**The evidence.**
- Round 1807X (x1807/measure.md, x1807/sites.tsv; a traced private relink observing the stock decisions, control
  byte-identical): over 2,043 evaluations, only a use-set rule separates: every accepted rewrite in a row kept (46 add,
  132 multiply, among them 58 multiply ties with one load-folded use, which need stock's slack and operand latency),
  no rejected evaluation in a row flipped, the three of FUN_002d6fc0 and FUN_013939a0 refused. r252616's ND < RD, no
  slack, the instruction latency for the new root and a symmetric latency each fail on the multiply ties or the add
  tie with slack 20 (FUN_00b0bbf0). "Every use" and "last-made use" agree on every pattern evaluated.
- Round 1836X (x1836/measure.md; tree x at 780e4f16, the tree's twenty-three patches plus this one): 311 paired
  three-product sums (118 in rows, 193 in drafts): stock right at 272, this rule at 301, 29 fixed (thirteen functions,
  about seven bodies), 0 broken. Every game row: 10,292 of 10,292 equal, 0 moved (log/prove_u.txt). Census: 25 drafts
  nearer, none further; FUN_002d6fc0 136 to 152/152 and FUN_013939a0 69 to 76/76 equal with their present source.
  On the trace the rule flips 61 of 2,117 first-order decisions (all VADDSSrr roots, stock accepts, this refuses) in
  34 functions, none a row symbol.
- The alternative, an input difference (the rsqrt made in the block before the compare, so the first-made reader is
  a register reader): it keeps the chain under stock (FUN_012144a0's draft) but is not what the base's bytes show (the
  rsqrt follows the branch at 0x102ff94, 0xf531ab, 0x2d70d5), does not reach equality (FUN_012144a0 134/155
  single-unit) and as an address-order rule is wrong at 67 of the 311 sums (39 kept chains with a folded compare
  first, 28 rewrites with another first use).

**The decision.** The game line's compiler takes tools/patches/llvm-3.7.1-combuse-01-latency-over-every-use.patch:
in getLatency, for each register the new root defines, the maximum over every non-debug use
(MRI->use_nodbg_instructions) of the operand latency for a use in the trace and the instruction latency otherwise.
NOT changed: the depth and slack of the old root, the comparison and its strictness, the patterns, the trace, the
scheduling model (a folded reader keeps its ReadAdvance). It is narrower than any source form (it moves only a
rewrite whose first-made reader is cheaper than a later one) and region-wide: one rule, 29 sums, no row moved.

**The rule it leaves alone.** The folded-compare-only class: a three-term sum whose ONLY use is a load-folded
vucomiss, base chain, build rewritten (0x908018, 0xff5e2d, 0x12624fd). The same traced features (tie, slack 0, one
use, NL 0, three VMULSSrr leaves) give a rewrite at 0x45cc94 in the base, so no rule over these features separates
them (base region: 52 kept, 91 rewritten, x1836 seconduse2.py). It is a classified note for workers, not a compiler
question; no source lever is known. Also not explained: 0x616fe5 (the draft's leaves are not the base's), 0x50321c
(base rewritten, build keeps), and five sums not traced (0x56bc80, 0x9784b3, 0x10d51d1, 0x10d5295, 0x10d52c9).

**The risk.** The measurement is the whole game module of 780e4f16; rows landed after it are measured by the gate
with the patch installed, and drafts written after it by the census. The rule raises NL only where a later reader
is slower than the first, so it can only refuse rewrites stock takes, never add one: a row that needs such a rewrite
(a tie or one-cycle win whose first reader is folded and a later reader is outside the trace) would be lost. None of
the 10,292 is.

**Trigger to revisit.** A matched row whose three-term sum the base reassociates at a tie with a load-folded first
reader and a reader outside the trace.

## D111. A store of a free value to the frame waits one cycle for the try-lock's exchange: frmstore-01, a local rule (2026-12-13)

**The question.** Before `mov rN, 1; xor eax, eax; lock cmpxchg` the base puts a store to the function's own frame
ahead of the two constants at 2,418 free sites and after them at 30 (round 1850X, `scratch-archive/x1850/classes.tsv`):
the registrations' `mov qword [rbp-0xac], 0` (0x6e0be1, 0xccef21, 0xccf6a1, 0xa06721; 831 sites), the list-add's
spill (0xd62b5a, 0xd62cfa, 0xd62e9d, 0x13b0df7), 0xc14bfe, 0xb73a1d. This build puts every one of them after the
constants. The rowed FUN_00f00e10 has its two spills after them in the base (0xf00e56, 0xf00e5d before the exchange at
0xf00e64). What does the base's scheduler see?

**The mechanism (llvm-3.7.1, read).** The post-RA list scheduler (btver2 has no itinerary: every ready node issues in
cycle 0 in latency order, `PostRASchedulerList.cpp:504-600`, `LatencyPriorityQueue.cpp:35-68`) orders by height. The
store's edge into the exchange is the barrier-chain edge of a store, latency 0 (`ScheduleDAGInstrs.cpp:937`); the
constants' data edges are 1 (WriteALU, WriteZero). So the store is one below the constants and goes after them,
whatever the input order (traces: x1850 `log/dump_all.txt`, f1860 `pra/*.trace`). With latency 1 the heights tie and
the lower NodeNum, the store, goes first: r259673's latency for a store before a barrier that may load (3.9.1 /
4.0.0 `ScheduleDAG.h:402-408`, addPredBarrier).

**What the base separates on.** Not the barrier alone: at FUN_00f00e10 the base pins the edge at 0 (with 1, the lea
feeding the rbx spill would rise above the volatile `state` store and precede 0xf00e43; f1860 `family_sites.md` section
2). The volatile store does not end the region (one region n0..n6 in the trace). What differs is the stored value:
f1860's scan of the base (`lockfree3.py`), free stack stores before a lock cmpxchg, before / after the constants:
an immediate 1,973 / 27; a register the store kills 129 / 2; a register still read after it 73 / 44 (the exchange's own
address register 20 / 35). FUN_00f00e10's spills are of registers not killed (rdi is the exchange's address, rbx is
live out).

**Candidates (round 1852X, `scratch-archive/x1852/measure.md`; tree x at 8a1dac12, private relinks, the module's code
generation, s1589/prove.py over the 10,295 game rows).**

| | rule | rows moved |
|---|---|---|
| k1 | x1848's p plus barrier to stack-slot store at TrueMemOrderLatency | 19 |
| t1 | store into an LCMPXCHG barrier at latency 1 | 2 (FUN_00f00e10, FUN_013d93b0) |
| t2 | t1, frame stores only | 1 (FUN_00f00e10) |
| t3 | t2, a stack slot below a barrier that may store keeps 0 (deferred) | 0 |
| t4 | after allocation, any barrier that may load, a store off the frame or stack pointer whose other registers it kills | 4 (FUN_00ce1560, FUN_00ce1bf0, FUN_00e99330: vldmxcsr; Object05945a38's D1: a volatile non-locked inc) |
| t4c | t4, the barrier a locked compare-exchange | 0 |

t3 and t4c give the same order at every family site measured (seven functions, byte-identical); t3's exception rests
on one site and reads it through its context, t4c's condition is a property of the store.

**Source forms excluded.** Tree f's IR edits (the name stores swapped, one i64 store, lifetime.start removed, the
cmpxchg non-volatile, a block split before the exchange) change nothing (round 1850F / 1858F); no source form reorders
a free store against the constants (rounds 1842C, 1850F). A frame store is not in the source's control: the 831
registration sites are a merged pair of `store i32 0`, the list-add's is an allocator spill.

**The decision.** The game line's compiler takes `tools/patches/llvm-3.7.1-frmstore-01-free-frame-store-before-cmpxchg.patch`:
after register allocation (`IsPostRA`), the barrier edge a store gets at `ScheduleDAGInstrs.cpp:937` takes
TrueMemOrderLatency (1) when the barrier is an x86 LCMPXCHG (named as lockdec-02 names LOCK_DEC), the store does not
load, its address is off the frame or the stack pointer, and every other register it reads is killed by it (an
immediate store reads none). NOT changed: the pre-RA scheduler's DAG, every other edge and barrier (xadd, dec, inc,
vldmxcsr, volatile loads and stores, calls), heap and global stores, a store of a value still live, the heights' rule
and the priority queue (with lockdec-02). No public release has it (3.7.1 :937 is 0 always; 3.9.1 / 4.0.0 look only at
mayStore / mayLoad): a local rule like lockdec-02 (D97), the latency r259673's, the condition read from the base's
split.

**The measurement.** Round 1852X (tree x at 8a1dac12; `scratch-archive/x1852/measure.md`): every game row's
bytes unchanged (0 of 10,295 row symbols change; 8 functions change, all drafts: FUN_00a06650, FUN_00c14bc0,
FUN_00d62af0, FUN_00d62c90, FUN_00d62e30, FUN_00b739c0, FUN_007f3430, FUN_00a92c30); the site order of the first six
becomes the base's; the seven family drafts measured in wide minis (five registrations of tree f, two list-adds of
tree d) take the base's store order, byte-identical to t3. Together with combuse-01 in one private build: 43
functions change, 0 row symbols, D109's two drafts equal. Census: 6 drafts nearer, none further, none newly equal (the same as t3).

**What it leaves.** The registration and list-add drafts are not equal by this alone: each keeps one register pair
chosen by the greedy allocator's queue (FUN_007b1760 0x7b19ce: the id and the table address queued by size 176 against
160, the first inflated by the index gaps of coalesced copies, `RegAllocGreedy.cpp:522-576`, `SlotIndexes.h:610-621`;
the list-add's r13 / r14), the same through 3.8.1, 3.9.1 and 4.0.0's code generators: a question of its own.

## D112. The narrow copy of the old Name index is made after the lock: extuse-01, a local rule (2026-12-13)

**The question.** A Name assignment takes the new index, then releases the old one: `shl id, 5; lea tab, [rip];
lock inc [id + tab + 0x10]`, then `test old, old; je`, then `mov rcx, old; mov edx, -1; shl rcx, 5; lock xadd`. In
the registrations the base holds the id in rcx and the table in rax (FUN_007b1760 0x7b19df..0x7b19ea: `shl rcx, 5;
lea rax, [rip + ...]; lock inc dword ptr [rcx + rax + 0x10]`, then `test edi, edi` at 0x7b19ef). This build gives the
id rax and the table rcx. After D109 and D111 the pair is the whole remaining difference in five registration drafts
of tree f (FUN_00ccf5d0, FUN_00ccee50, FUN_006e0b10, FUN_007b1760, FUN_00b85570; x1852/measure.md). Why does the
allocator take them the other way round?

**The census (round 1856X, `scratch-archive/x1856/win.py`, `window.tsv`; game region, 0x1a3e00 on).** The window
(`lock inc [id + tab + 0x10]` with `shl id, 5` and `lea tab, [rip]` among the 8 instructions before it, a `lock xadd`
on the same table within 12 after it) occurs at 18,686 sites in 725 functions, 18,680 on the table 0x17ac870. The
registration's tail, with the old index held in a register (`lock inc; test r, r; je; mov rcx, r; mov edx, -1; shl
rcx, 5; lock xadd`), occurs at 845 sites. 836 of them have the id in rcx and the table in rax. Examples: 0x7b19ea
(FUN_007b1760), 0x1bd651 (FUN_001bd010: `shl rcx, 5` 0x1bd64d, `lock inc [rcx + rax + 0x10]` 0x1bd651, `test edi,
edi` 0x1bd656) and 0xca54b8 (FUN_00ca4420, the same sequence 0xca54ad..0xca54cd); all three were re-read from the base in
round 1858X. None of the 845 is in a rowed function. Of the 228 rowed sites, 223 reload the old index from the object
after the lock inc, and their test is in the reload's block (FUN_00458fe0 0x45906f, FUN_008028b0 0x802b3a). The
rowed FUN_00c24300 tests a register-held old index straight after the lock inc (0xc243e1, 0xc2450f), and the rule
leaves its bytes unchanged (below).

**The mechanism (llvm-3.7.1, read; pristine line numbers, +1 in the patched tree).** The old index is loaded
before the atomic. GVN forwards it across the atomicrmw because the field is an uncaptured local (atomic-02,
`AliasAnalysis.cpp:364-382` of the patched tree), and the base has no reload either (0x7b19ef `test edi, edi`).
CodeGenPrepare's MoveExtToFormExtLoad (`CodeGenPrepare.cpp:3722`) puts the index's zext next to its load.
OptimizeExtUses (`:3783-3852`) then rewrites the i32 uses in other blocks as a `trunc` of the zext, inserted at the
user block's first insertion point (`:3840-3841`). The test's block begins with the shl, lea and lock inc, so the
trunc (`%vreg93 = COPY %vreg10:sub_32bit`, slot 3312, x1856 `log/7b1760_2addr.txt`) lands in front of them. That
lengthens the id's live interval by 16 slots. In the registration, the id spans [3200r,3376r) = 176 and the lea
[3360r,3520r) = 160, so the greedy queue takes the id first and gives it rax (`RegAllocGreedy.cpp:522-576`). The
rowed twins have no cross-block narrow use: id 160, lea 192, the lea first, so the lea gets rax (x1856 `log/458fe0_mir.txt`,
`log/8028b0_mir.txt`). An IR edit of the registration's mini puts the trunc after the atomicrmw, before the icmp
(x1856 `wm/e1`, a diagnostic). It gives id 160, lea 176, the lea first, and **332/332 equal**. Every public
release read inserts at the first insertion point: 3.3 (`lib/Transforms/Scalar/CodeGenPrepare.cpp:1790`), 3.6.2
(`:3497`), 3.7.1 (`:3840`), 4.0.0 (`:4463`).

**Modes measured (round 1856X, private relinks; tree x at 8a1dac12, code generation of its module.lto.bc).**

| mode | rule | registrations | rows moved |
|---|---|---|---|
| stock | the first insertion point | 5 drafts keep the pair | 0 |
| 1 | before the block's first user of the source | 5 equal | **10** (FUN_0059ae50, FUN_00b37810, FUN_00b76090, FUN_00c19ab0 `inc ecx` for the base's `lea ecx, [rcx + 1]` at 0xc19aea, FUN_00c65ff0, FUN_00de2870, FUN_00de2b10, FUN_00b16a90, FUN_00beb3b0, FUN_0139e270; x1856 `log/prove_e1m1.txt`): refuted |
| 2 | the first insertion point, unless an ordered atomic (atomicrmw, cmpxchg, fence) lies before the block's first user: then just after the last such atomic | 5 equal | 0 (the module byte-identical to D109 + D111's) |

**Source forms excluded by the bytes (x1856/measure.md section 4).** A form escapes the rewrite only if a cross-block
user is a PHI, load or store (`:3821`), and the base rules each one out. With a `size_t` local, InstCombine narrows
`icmp (zext x), 0` back to i32 after GVN. Swapping the operands only lengthens the id's range. A stored old index is ruled out because the base stores 0
(0x7b1a0f) and then the new id, loaded at 0x7b1a19 and stored at 0x7b1a1f, not the old index. A reload after the atomic: the base has none
(0x7b19ef).

**The decision.** The game line's compiler takes
`tools/patches/llvm-3.7.1-extuse-01-narrow-use-after-atomic.patch`, mode 2 as an unconditional rule. In
OptimizeExtUses the trunc for a user block goes at the first insertion point, unless an ordered atomic operation lies
between that point and the block's first user of the source; then it goes just after the last such atomic. Not
changed: which uses are rewritten, the PHI / load / store exclusion, one trunc per block, every other insertion of
CodeGenPrepare, and every block with no atomic ahead of its first user. No public release has this rule. It is a local
rule like lockdec-02 (D97): carried by the base's sites, with no row moved.

**The measurement (round 1858X, `scratch-archive/x1858/`).** One private compiler, pr5: tree x's 3.7.1 build tree
relinked with MachineCombiner.cpp (combuse-01), ScheduleDAGInstrs.cpp (frmstore-01) and CodeGenPrepare.cpp
(extuse-01). Those three files are byte-identical to what the full glob produces from the pinned tarballs
(`apply_series.sh`, `log/apply_series.txt`).
- Control: the same relink with no patched file reproduces tree x's module.o byte for byte (267eb2a0).
- Tree x's module (8a1dac12) under pr5: 7db6b4aa, the same object as D109 + D111 alone. 43 functions change against
  the tree's object and **0 of the 10,295 game row symbols** do (`log/rowchk_pr5_vs_tree.txt`).
- Tree f's 78 registration units (f1864/family.tsv) in wide minis (`wm58.py`, `family_pr5.tsv`). Each mini holds
  the unit, the four family units of f1864/wm.sh, and every tree f unit that defines a function or a vtable's class the
  unit declares. Tree f's tree was only read. Under the project's compiler the minis reproduce tree f's own counts at
  77 of 78 (FUN_00dfe9a0: 493/504 here, 489/504 in family.tsv). Of the **64 FAMILY-only units, 53 are equal**
  under pr5. **9** (FUN_00c15920, FUN_00830fb0, FUN_002aa7b0, FUN_00d1ffc0, FUN_00ad9d20, FUN_00537dd0, FUN_00925b30,
  FUN_0077c7f0, FUN_00953d00) have every instruction equal and the size equal, but one relocation target is wrong.
  That target is the name-table static's destructor: the base refers to 0xcf5c20, the unit to
  `_ZN14Object016c73a8D2Ev` (0x134ae30). It is the same under the project's compiler (`log/badtargets.txt`). This is
  a model question for tree f, not a compiler one. **2** (FUN_009f4a10 483/486, FUN_009f5f50 547/553) keep a
  scheduling residual, described below. The 14 OTHER units (12 three-set reload, plus FUN_00dfe9a0 and FUN_00be1050)
  stay unequal. Compared with D109 + D111 alone, extuse-01 changes 13 units and worsens none: FUN_00ccf5d0, FUN_00ccee50,
  FUN_006e0b10, FUN_00cf9690 and FUN_00cfbc40 become equal; FUN_009f4a10 goes from 475 to 483; seven OTHER units
  gain 3 to 14 instructions.
- The list-adds (x1856's minis of tree d, code generation only): FUN_00d62af0 98/105 and FUN_013b0db0 84/92,
  unchanged from D109 + D111. The class S drafts: tree c's FUN_0052bd30 (mini with leaf_00a7b920, func_00c14bc0)
  424/463 under every compiler; tree c's FUN_00369370 138/143 to 139/143, gained by frmstore-01, not by this rule;
  tree d's FUN_00a840b0 89/91 unchanged (store-merge widths). `log/classs.txt`.

**What it leaves.**
- The list-adds' register pair (FUN_00d62af0 0xd62b4b `mov r14d, 1` against r13d here; FUN_013b0db0 0x13b0df9
  `lea r13` against r14). Neither has an atomic before a narrow use, so this rule does not reach them.
- A free `lea rax, [rip -> 0x17ac870]` and `mov edx, -1` that the base puts BEFORE a `lock inc dword ptr [rip]` on
  the empty name's slot 0x17ac880 (FUN_009f4a10 0x9f4e05..0x9f4e11; FUN_009f5f50 0x9f6396..0x9f63a2 and
  0x9f6627..0x9f6633). This build puts them after it. It looks like lockdec-02's post-RA question (D97) for a locked
  inc. The script `incrip.py` is written but has not been run: it would count this order over the region.
- Class S (tree c's spills before a lock: FUN_0052bd30, FUN_00369370): untouched.
- The registrations' static-destructor relocation (9 units above): tree f's model.

## D113. fpstore-01 is removed: the base turns a float constant store into an integer store before the merge, as 3.7.1 does (2026-12-13)

**Question.** fpstore-01 (D81 item 8) forward-ports r248168, r248169 and r248190 (3.8.0). They make
DAGCombiner::visitSTORE try MergeConsecutiveStores before it turns `store float C` into `store i32`. The patch was
adopted on three rows: 0x57fc10, 0xe903a0 and 0xacd590. Since then:
- five drafts store three floats where the base merges the HIGH pair and the line merges the low one: FUN_00cd2c70,
  FUN_00c2a730, FUN_00e643c0, FUN_004adaf0;
- FUN_00e8dd60 merges an int with a float.
Which order does the base have?

**Mechanism (llvm-3.7.1 DAGCombiner.cpp, pristine line numbers).**
- The worklist pops from the back in node order (:1221, :1234), so a run's last store is visited first.
- The candidate walk goes up the chain and stops at a store of another memory type (:10800).
- The consecutive scan starts at the lowest offset only (:10899).
- Pristine 3.7.1 converts a float constant store before the merge (:11230, ahead of the merge loop at :11434).

For a run of three 4-byte constant stores, low to high:
- Pristine: the low dword stays alone (highest pair merged) unless the lowest store is an integer, in which case the
  lowest pair merges.
- fpstore-01: three floats merge their LOWEST pair, and an int followed by two floats merges the floats.

A float VALUE that reaches the link as integers counts as an integer store. A copy of a float through memory with no
other use is canonicalised to an i32 load and store in the unit's own pipeline, and the link folds the load to an
i32 constant. The tree already relies on this for FLOAT4_X and FLOAT4_Z (tlg_math.h, float4_points.cpp).

**Evidence (rounds 1860X and 1862X, scratch-archive/x1860/measure.md, x1862/).**
- Bracket (x1860/log/bracket1.txt). Eight units' post-O2 IR (the three witnesses, five sites) were code-generated by
  the release llc 3.7.1, 3.8.1, 3.9.1, 4.0.0 and by the line with and without the patch. 3.8.1 and later agree with
  the patch at all eight. 3.7.1 agrees with the patch removed at all eight. Within one IR, no release gives both
  groups.
- Base census (x1860/runs.tsv, runs3.tsv). Clean three-slot runs: 239 lone-low, 600 lone-high. Three non-zero
  scalar floats: 10 lone-low, 0 lone-high (0x4adc4b, 0x70c87e, 0xa5266a, 0xa529aa, 0xc2a946, 0xc808bb, 0xd0b1bb,
  0xe5803f, 0xeb5090, 0x118d856). That is the pristine order. Five of those pairs are not 8-aligned, so they cannot
  be one 8-byte field.
- Typed witnesses against the patch:
  - The fade rigs' level at +0x10 is a float in the base: FUN_01212a70 at 0x1212c42 (`vmovss [r15+0x10], xmm0`),
    0x1212c73 (stores 1.0f) and 0x1212d16. The rigs' constructors store 0 alone at 0x13ce07c and the two 0.5f as one
    8-byte store at 0x13ce084. With the patch, that grouping needs the level declared int.
  - EmitterCollision's "flags" +0x24, "restitution" +0x28, "collidePercentage" +0x2c (registration at 0xcc3e47)
    merge the int with the first float (0xe8de88). The patch cannot give that with those types.
  - 0xacd590's +0x18 is an int in the base: slot 2 of its vtable (FUN_00acd550) compares it with 4 (0xacd562), and
    slot 6 (FUN_00acd5b0) switches on it (0xacd5df) and stores 1 to 4 (0xacd61a, 0xacd6d0, 0xacd6f3, 0xacd724). The
    tree declared it float to fit the patch.
  - 0x136a700's +0x520 is a float in the base: FUN_00742080 resets the object at +0x2020 of its owner (0x7421bf,
    call at 0x74234b), then stores a virtual call's float result at the owner's +0x2540 with `vmovss` (0x74f0f5).
- The whole module (round 1862X: main 86a776d7, tree x's module rebuilt, code generation by pr6 = the line minus
  fpstore-01 plus D109, D111, D112; x1862/log/prove_pr6.txt). With the five types above, 5 more rows moved than the
  13 that round 1860X found at 8a1dac12. They are all registration constructors whose types were chosen under the
  patch: FUN_005aa770, FUN_00b1fbe0, FUN_00e90cb0, FUN_00e91f20, FUN_00aeba50. Each returns (minis, then the module):
  - FUN_00aeba50: Object016b4220's +0x78 float. The zero beside 0.0f and 1.0f; +0x78 alone, +0x7c/+0x80 one
    8-byte store at 0xaebc66. Equal under pr6 only.
  - FUN_00b1fbe0: Object016cedb0's +0x7c float. 0 alone at 0xb1fd62, then 0.065104157f and 0.15f as one 8-byte store
    at 0xb1fd69. Equal under pr6 only.
  - FUN_00e90cb0 and FUN_00e91f20: the lanes at +0xc4/+0xc8/+0xcc copied from FLOAT4_X's x, y, z. 1.0f and 0 are one
    8-byte store at 0xe90e42 (0xe920b2), and 0 is alone at +0xcc. The values reach the link as integers, as the
    FLOAT4_X copy at +0xb4 just before them does (0xe90e3a). Equal under every candidate.
  - FUN_005aa770: the three floats at +0x54 copied from a constant FLOAT3_LIMITS_90 = {-90, 90, 90} (float4_points.cpp,
    the same form). -90 and 90 are one 8-byte store at 0x5aa8c8, and 90 is alone at 0x5aa8cc. Equal under every
    candidate. Scalar float stores of the same values give the low dword alone under pristine. This round's minis
    (x1862/wm/m5aa770) tried the other five store orders and the 16-byte neighbour as floats: none matched.
- The count with all the edits (x1862/type_edits.patch): **11,055 of 11,055 game rows equal** (log/prove_pr6_2.txt).
- Gains, equal in that module and unrowed (s1589/census.py, pr6 against the project compiler over the same
  module.lto.bc; each proved by tu_functions, log/prove_cand_pr6.txt). 16 functions:
  - Removing the patch gives 11 (log/prove_cand_pr5.txt: not equal under pr5): FUN_003e2b80, FUN_005a81d0,
    FUN_008794f0, FUN_00a29d80, FUN_00b4c8b0, FUN_00c09230, FUN_00cd2c70, FUN_00e643c0, FUN_00e8dd60, FUN_00f58fd0,
    FUN_014362f0.
  - D109, D111 and D112 give 5: FUN_002d6fc0, FUN_013939a0, FUN_00c14bc0, FUN_00c896c0, FUN_0147e540.

**Decision.** tools/patches/llvm-3.7.1-fpstore-01-fp-constant-store-after-merge.patch is removed. DAGCombiner.cpp
returns to the 3.7.1 tarball's bytes. In the same landing (type_edits.patch):
- tlg_game_fade013d2490.h: Object016d7b30::unknown10 becomes float. That is the base's own type (0x1212c42,
  0x1212c73, 0x1212d16).
- leaf_00acd590.cpp: unknown18 int (0xacd562, 0xacd5df).
- tlg_game_object0136a700.h: unknown520 float (0x74f0f5).
- leaf_00e903a0.cpp: unknown30 float. The record has no traced reader: no caller of its slot was found
  (call [reg+0x68] sites with a record argument, x1862/log/slot68_*.txt).
- leaf_0057fc10.cpp: the 12-byte slot as three ints. The slot has no traced reader. The base stores it 8 then 4
  (0x57fc33, 0x57fc3a), which is 3.7.1's order when the first member is an integer.
- tlg_game_object016b4220.h +0x78 float, tlg_game_object016cedb0.h +0x7c float.
- tlg_game_object016d31d8.h and tlg_game_object016d3210.h: +0xc4/+0xc8/+0xcc copied from FLOAT4_X's lanes.
- tlg_math.h, float4_points.cpp: FLOAT3_LIMITS_90 (Float3Data), copied by Object016ab9d8's constructor.

**Against.**
- Two types rest on the stores alone: 0xe903a0 +0x30 and 0x57fc10's slot.
- The two constant-copy forms are inferred from the store pattern. FLOAT3_LIMITS_90 is a new constant with a
  derived name and no base address (the link folded every copy), as FLOAT4_X has none. The +0xc4 lanes copy
  FLOAT4_X's x, y, z into a vector that the registration calls perpAxis1 (0xc0, kind 7, 0xe91d77). The tree's split
  of +0xa0..+0xcf is still the patch-era layout, not the registration's.
- FUN_00c2a730's mini was not run (its unit is held outside a tree).

**Lesson recorded.** A patch adopted on witnesses whose types were "not traced" was really adopted on those types.
Every constructor drafted under it with an untraced zero beside floats chose its types to fit the patch. Five of
them had become rows since the measurement at 8a1dac12, and they are found only by a whole-module count.

**Trigger to revisit.** A run of three scalar float constant stores of base-read float type, not copied from a
constant, that merges its lowest pair with nothing else in the chain.

**D107, a second use (2026-12-13).** `Member01499f30` (`tlg_game_object01499f30.h`, destructor in
`src/game/unknown/member01499f30.cpp`) is the same kind seen from the destructor's side: the base keeps the
vptr store in `Object01499f30`'s implicit destructor (0x1499f30, 15 bytes against a 5-byte jump here). clang 3.7.1
drops that store only when the destructor body is empty and every own field's destructor body is visible and empty
(`CGClass.cpp:1356-1368`, `:1293-1352`; bases are not checked), so a member whose destructor is defined in another
unit keeps it. The member sits at +0x30, four bytes no code in the executable writes or reads (the creator
0x130a930; the slots 0x131f240..0x131f330).

**D108, addendum (2026-12-14): the try-lock takes the value it stores.** The base exchanges 0 for 0x10000 at 53
zero-expected sites, each with the flags copy (0xc55095, 0x139fb9a; 0x90cfe7 stores 2), so `tryLock(volatile int
*word, int value)` carries the value; the lock's own callers pass 1. 2,503 units hashed before and after: none
moved. The read lock's writer side (`lockWrite`, `unlockWrite`) is built on it.

## D114. The entity component is one class, and its constructor is not seen by its users (2026-12-14)

**One model.** `Component00503fb0` (no virtuals, `tlg_game_node.h`) and `Object01343880` (the registered
EntityExt, with slots 5 to 8) were two models of the entity's component. The entity's own functions call those
slots on its components (0xc573ef and the removal at 0xc575d0), so the component is the class with the virtuals:
`Component00503fb0` is gone, `Object01343880` is defined in `tlg_game_node.h`, its +0x28 is the owning node
(`Object016b85e0 *node`), and slot 5 takes the node. 412 units that mention either name were hashed before and
after (round 1852B): no rowed function moved; 17 row symbols follow the rename.

**The constructor.** It is declared in the class and defined in one unit (`leaf_00c5a000.cpp`); the link inlines
it. The base's creators show it: FUN_00d15640 stores +0x30 alone and +0x34..+0x43 as one vector, which the
unit-stage vectoriser only leaves when the base's fields are not in view. Over the whole module (round 1868X): 7
functions change, no row moves, two functions become equal (FUN_00d15640; `Object016ab4e8`'s constructor at
0x5322e0, a row of this landing).

## D115. At equal height the post-RA list scheduler takes a locked increment after every other available node: lockinc-01, a local rule (2026-12-16)

**The question.** Before a `lock inc` the base takes the free `lea rax, [rip+table]` and `mov edx, -1` that feed a
following `lock xadd`, and 3.7.1 takes the inc first: the Name registrations 0x9f4e05..0x9f4e11 (FUN_009f4a10) and
FUN_009f5f50's twin, the script bindings 0xe7934f..0xe79369 (FUN_00e79280) and 0xe77881..0xe7789b (FUN_00e77790), and
FUN_00e66e40 / FUN_00e67070 / FUN_00e678b0 (the same shape: `mov rcx, rdi; lea rax; mov edx, -1; lock inc [rip+D+16];
shl rcx, 5; lock xadd [rcx+rax+0x10], edx; cmp edx, 1`). Every other instruction of these seven functions is the
base's. What does the scheduler see?

**The mechanism (llvm-3.7.1 as patched, read and traced).** Round 1868X, x1868/measure.md section 3; trace
x1868/log/dump_e7.txt (FUN_00e79280 BB#2, FUN_00e77790 BB#9), the installed compiler's libraries with a dump of the
post-RA DAG.
- The inc is a barrier (an ordered memory reference); its edge to the following `lock xadd` is a Barrier edge of
  latency 0 (ScheduleDAGInstrs.cpp:920 as patched), and the alias-chain step adds TrueMemOrderLatency 1 because the
  xadd may load and the inc stores (:900, :936, through addChainDependency); SUnit::addPred merges the two Barrier
  edges and keeps the larger latency. The EFLAGS output edge to the cmp gives the inc a successor, so it gets no
  live-out edge (:884).
- Heights: the inc 1 + 4 = 5; the lea 5, `mov edx, -1` 5, `shl` 5, `mov rcx` 6.
- latency_sort (LatencyPriorityQueue.cpp:53-55 height, :61-63 nodes solely blocked, :67 NodeNum, installed source)
  ties the inc with the lea and the mov on height and blocked count and takes the lower NodeNum: the inc, first in
  the input order. The base takes the lea and the mov first, then the inc, then the shl.
- lockdec-02 (D97) ranks LOCK_DEC ahead of the height. Its record already excluded "every locked instruction last"
  (12 rows lost) and "dead results and 4 bytes or less" (FUN_00cb5f90 and FUN_010f17f0 move away from the base,
  which has the `lock inc` first there).

**Candidates (round 1868X, private relinks of the installed compiler's libraries; never installed).**

| | rule | rows moved | drafts further |
|---|---|---|---|
| lkA | after allocation, the alias-chain edge from a LOCK_INC to a following locked instruction at latency 0 | 0 | 2 (FUN_001b0a40 168 to 167, FUN_0088b2b0 74 to 73) |
| lkB | at equal height a LOCK_INC sorts below every other node (after the height, before the blocked count and NodeNum) | 0 | 0 |
| lkS | frmstore-01's latency-1 edge extended to a free frame store above a LOCK_INC | 0 | 0 (3 nearer, none equal) |
| lkW | any frame store above a LOCK_INC, one cycle | 0 | 1 (FUN_001b0a40) |

lkB is the rule: lkA gives the same seven but moves two drafts away; lkS is a separate small gain, not needed for
the seven, and not proposed here.

**The measurement (round 1870X, tree x; scratch-archive/x1870/).**
- Whole game module at main e5d9b1eb (modeval.sh: the module built by the installed compiler, its link-stage bitcode
  code-generated by the installed clang-3.7 (control: byte-identical to the module, 0 symbols), by lkB and by
  lkC = lkB + lkS): lkB changes 19 function symbols, 0 of them a row symbol (x1868/objdiff.py over every line of
  config/matched.base.txt); lkC 24, 0 rows. Census (s1589/census.py on each object): lkB 7 drafts newly EQUAL
  (FUN_009f4a10 483 to 486/486, FUN_009f5f50 547 to 553/553, FUN_00e66e40 and FUN_00e67070 119 to 125/125,
  FUN_00e678b0 131 to 137/137, FUN_00e77790 81 to 84/84, FUN_00e79280 69 to 72/72), 5 nearer (FUN_00b5d170 190 to
  195/332, FUN_00be1050 367 to 370/494, FUN_00ceb0b0 681 to 684/721, FUN_00dfe9a0 496 to 499/504, FUN_00e793a0 175 to
  178/185), 0 further. lkC: the same plus lkS's three nearer (FUN_002e24a0, FUN_008e1680, FUN_00a04750), 0 further.
- The same at main 09e836b9 (2026-12-16, tree x rebuilt; control object 6bd272aa equal to the module, 0 symbols):
  lkB (c6582e08) 19 symbols, 0 rows; lkC (a9f886f9) 24, 0 rows; the census identical to e5d9b1eb's (7 newly equal,
  5 nearer, 0 further; lkC 7 / 8 / 0). Over the module object (x1870/lockcen.py, every FUN_ and row symbol): free
  lea after a lock inc 39 to 17, `mov r, imm` 23 to 1, the rows' own unchanged.
- The reach over the drafts whose notes name the post-RA order or a locked inc (reach.tsv: tree e's 83 of
  e1862/draft_classes.tsv "post-RA-scheduler/instruction-order" and "handle-end-scheduler", tree s's and tree c's
  still_compiler.tsv, tree f's two registrations), each in its note's own mode (single unit or the mini the note or
  e1868/remeasure.tsv names) and in the module: of 102 measures, newly equal under lkB in the note's mode 4
  (FUN_00e79280, FUN_00e77790 in the mini with leaf_00c91760; FUN_009f4a10, FUN_009f5f50 in tree f's closure minis),
  nearer 2 (the same two of tree f in the narrower wide mini), further 0; in the module the seven above. Re-measured
  at main 09e836b9: the same 102 results, and FUN_00e66e40 / FUN_00e67070 / FUN_00e678b0 EQUAL under lkB in a mini
  with their callees' units (leaf_00c91760, leaf_00cb7e20, leaf_00d66e30, + leaf_00db6f40), 119/125, 119/125,
  131/137 under the installed compiler. Tree e's mini with leaf_00c91760 alone (564 bytes against 548) and the single
  unit are stand-in effects, the same under every compiler.
- Base census (x1868/lockcen.py over the written functions): free lea after a lock inc 15 to 6 (base 5), free
  `mov r, imm` 10 to 1 (base 0).

**Source forms excluded, by the bytes.** The `lock inc [rip+D+16]` is the new Name's raise (the empty name, index 0,
so its counter is a fixed address) and the `lock xadd [rcx+rax+0x10], -1` the old Name's release: the base has the
inc before the xadd at every site (0x9f4e11 / 0x9f4e1c, 0xe79352.. / 0xe79369), the assignment's raise-then-release,
so the source order of the two locked operations is the base's already; releasing first is another program (the
self-assignment hazard), not a form. What differs is the place of `lea rax, [table]` and `mov edx, -1`, which no
statement names: they are the release's address and operand, made by instruction selection. Before the post-RA pass
the order is `lock inc; lea; mov rcx` (round 600D, -post-RA-scheduler=false, leaf_00e66e40.cpp's note); the pass
re-sorts by height and NodeNum, so no IR order of the raise and the release changes it (round 1868X: the IR's order
reaches the pass unchanged). A volatile or a barrier would add bytes or edges the base does not have.

**The risk read against the base (item 2 of round 1870X, risk.tsv, riskbase.tsv).** The base has 519 lock inc sites
with a free lea / mov / extension / vector move after the inc (x1868/lockcen.py). Read at the bytes (riskbase.py):
50 of the moves are FORCED (a register they read is written after the inc, by a load the barrier orders: e.g.
FUN_0088b4e0 0x890f35 `mov esi, r14d` after `mov r14d, [rip]` at 0x890f2a); 485 have their inputs before the inc. Of
those, 436 are `lea rN, [rax+rM+0x10]` = the address of the very counter the inc touched (0x1006994 after
0x100698e), kept for a later release: a value with no reader in the region, so its height is 0 (a lea is one cycle,
no live-out edge, ScheduleDAGInstrs.cpp:884 asks for a latency over 1), below the inc, whose chained successors
(the frame stores and loads after it) give it a height of at least 1: not a tie, so lkB leaves them. In main's
module (e5d9b1eb) only 11 written functions hold such sites (59 sites): 13 matched sites have the base's side under
both compilers, 7 have no free move after the inc under either (unchanged), 39 cannot be matched (38 in the far
draft FUN_0088b4e0: 286 lock incs against the base's 795; lkB changes nothing in it); 0 sites where lkB moves away.

**The decision.** The game line's compiler takes `tools/patches/llvm-3.7.1-lockinc-01-postra-locked-inc-loses-height-tie.patch`:
in latency_sort, after the height comparison and before the nodes-solely-blocked and NodeNum keys, a node whose
instruction is an x86 LOCK_INC (8 to 64 bits) sorts below one that is not. A higher node still goes first whatever it
is. NOT changed: the DAG, every latency and edge, region cuts, lockdec-02's LOCK_DEC rank (ahead of the height), every
other locked instruction (xadd, cmpxchg, dec), frame stores (lkS is not taken). No public release has it (3.7.1 to
4.0.0 latency_sort has no opcode key): a local rule like lockdec-02, narrower than D97's excluded forms.

**What it leaves.** The post-RA residuals that are not a tie with the inc: a copy feeding `shl; lock inc` lifted above
a store (FUN_004bbcf0 0x4bbe60, FUN_009f5c80 0x9f5d35: the copy is higher by the chain, unchanged under lkB), the
guard's GOT load (live-out edge and blocked count, x1868 section 2), the unlock's `mov eax, 1` against a global store
(0xbc3741), the reload of a spilled lock address against `xor eax, eax` (0xa4576f, 0x46df20), frame stores of live
registers before a `lock inc` (FUN_0052bd30, lkW's lead).

## D116. A pointer copied as an integer and tested against zero gets no branch prediction: fwdzero-01, a local rule whose mechanism is not known (2026-12-16)

**The question.** In FUN_0087afb0 (six type registrations, each opening with `ThreadHeapScope05943280` and an
`Array05943280` whose constructor reads `currentHeapIndex()`), the installed compiler differs from the base in the
register of the saved and the new heap (rounds 1874X to 1878X): the base keeps the saved heap in rbx and the new one
in r14 at every registration; 3.7.1 swaps them at four. FUN_007dfc40, FUN_00a54ad0 and FUN_00f1b330 have the same
swap (0x7e2707, 0xa54b02, 0xf22f27). The machine CFG is the base's at every registration (x1876 cfgcmp.py: same
blocks, edges and conditions). The swap follows the weight of one branch: the heap test of the inlined
`currentHeapIndex()` (`test r14, r14; je` at 0x87b039 / 0x87b044, `mov eax, [r14+0x18]` at 0x87b046). With `!prof`
16:16 on that test (BPI's default, no heuristic) the registers are the base's (x1876 h16i, x1878). What does the
base's compiler do at that branch?

**What the compiler sees (llvm-3.7.1 as patched, read and dumped).**
- The test reaches BranchProbabilityInfo as `icmp eq i64 %x, 0` where `%x = load i64` of `D_5943280[2]` (x1878
  log/n0087afb0.cgp.txt:70): InstCombine turned the pointer copy `D_16dc090 = D_5943280[2]` into an integer load and
  store in the unit (InstCombineLoadStoreAlloca.cpp:458-471, a load used only by stores); the link inlines
  `currentHeapIndex()` from leaf_0139e0d0.cpp, the link's GVN (PassManagerBuilder.cpp:497) forwards the stored i64 to
  its pointer load through an `inttoptr`, and the link's InstCombine (:524) folds `icmp eq (inttoptr %x), null` to
  `icmp eq i64 %x, 0` (InstCombineCompares.cpp:3149-3154).
- calcPointerHeuristics declines (the operand is not a pointer, BranchProbabilityInfo.cpp:301), calcZeroHeuristics
  takes it: 20 to the load, 12 to the null side (:379-456; dump lines 8306-8307). A pointer compare would get the same
  20:12 (PH_TAKEN_WEIGHT / PH_NONTAKEN_WEIGHT :89-90 equal ZH's :92-93). 3.6.2 and 4.0.0 have the same heuristics in
  the same order (4.0.0 BranchProbabilityInfo.cpp:413-481, :663-690).
- The window (round 1880X, x1880/win/scan1.txt, scan2.txt; `!prof` T:F on the function's forwarded tests, T the null
  side): the base's registers for T/(T+F) from 31/64 (0.484) to 24/32 (0.75), 16:16 and 20:12 reversed included;
  3.7.1's for 15/32 (0.469) and below; 31:1 moves the layout (119/4199). So the base predicts the null side at least
  as often as the load side: no heuristic of 3.3 to 4.0.0 says that of a test against zero.

**The mechanism in the base's compiler is not known.** What was excluded (round 1880X):
- A pass order. Every way the forwarding can reach the branch leaves a compare one of the two heuristics takes at
  20:12: the link's GVN then InstCombine (above: the zero heuristic); a forwarding with no InstCombine after it, by
  the GVN, by JumpThreading's partially redundant load (JumpThreading.cpp:876-888, PassManagerBuilder.cpp:527) or by
  InstCombine's own same-block forwarding (InstCombineLoadStoreAlloca.cpp:753-769), leaves an `inttoptr` instruction
  and `icmp eq Owner* %p, null`: the pointer heuristic (:289-318). A constant cast cannot arise (the operand is a
  load), and `ptrtoint (null)` folds to the ConstantInt 0. CodeGenPrepare forwards no load; it only sinks the
  `inttoptr` into the load's block (x1880/log/n87.precgp.txt). No BPI consumer runs in the 3.7.1 optimisation
  pipeline (LoopVectorize's block-frequency use is off by default, LoopVectorize.cpp:187-188, 1626).
- A condition BPI does not recognise (an `and`/`or` of the guard and the test made by SimplifyCFG's
  FoldBranchToCommonDest, split back by SelectionDAGBuilder::FindMergedConditions: for an `and` of unknown weights
  48:16 then 32:16, SelectionDAGBuilder.cpp:1499-1507; CodeGenPrepare's splitBranchCondition only under FastISel,
  CodeGenPrepare.cpp:4766). The base's two jumps go to different targets (0x87b026 `jne 0x87bac7`, 0x87b044
  `je 0x87b04a`) with the body's stores between, not the shape FindMergedConditions emits.
- A weight dropped at the machine level. In 3.7.1 the heap-test block keeps `BB#5(12) BB#4(20)` from instruction
  selection through every machine pass to the allocator and after (-print-machineinstrs, x1880/log/n87.bb17_weights.txt).
  No pass before greedy changes its successors: no custom inserter in it (EmitLoweredSelect's unweighted edges,
  X86ISelLowering.cpp:19935-19962, are not reached), the early tail duplication keeps weights
  (TailDuplication.cpp:749, 858), PHIElimination does not split the edge (a split keeps the weight,
  MachineBasicBlock.cpp:519-555), EarlyIfConversion does not convert it (a load). The base's bytes rule a split or a
  duplication out (`xor eax, eax` at 0x87b02c in the test's block, `mov eax, [r14+0x18]` alone in the next).
- A source form. The test is written once (`currentHeapIndex()`, leaf_0139e0d0.cpp); a change there reaches all 2060
  heap tests, and 16:16 on all of them moves 10 rows (x1876 h16). `(unsigned long)D_16dc090 > 0` is canonicalised to
  the same IR (x1878 F1). `__builtin_expect` is not a form the program has anywhere.
- Wider predicates (x1878, `!prof` on the module's link-stage bitcode): any i64 with an `inttoptr` user (350
  branches) moves 6 rows away (FUN_00efa740, FUN_00b1aad0, FUN_00dbc620, FUN_00dc75e0, FUN_00dc7cd0, FUN_00dc7e50);
  every i64 load (496) 10 rows; every heap test (2060) 10 rows.

**The rule.** Not a mechanism: the narrowest predicate measured that holds the base. In calcZeroHeuristics, a compare
`icmp eq|ne i64 %x, 0` whose `%x` is a 64-bit load with a store of its value and an `inttoptr` among its users gets
no weights (BPI's default 16:16). The pointer heuristic, every other zero test and every other heuristic are
unchanged.

**The measurement.** Compilers: tree x's assertions build of the installed source (tools/cc/src/dbg-3.7.1, every
tools/patches/llvm-3.7.1-*.patch), with BranchProbabilityInfo.cpp patched (x1880/cc/llc.fz; x1890/cc/llc.r1fz, the
same object with D117's link-stage change, which acts in opt only). The rule acts at code generation only; no
`!prof` anywhere.
- FUN_0087afb0's six heap tests lose their weights and nothing else (x1880/log/n87.fz.bp.txt: 548 `set edge` lines
  against 560, the twelve of the six tests' edges).
- Main 75d4d816, the whole game module (9347 units, build.ninja regenerated; x1890/obj/main.ctl.o, built by the
  installed compiler), its installed link's bitcode code-generated by llc.r1fz (x1892/alone.sh fz,
  x1892/objdiff_main_fzonly.txt, log2/main_fzonly.eval): 2 symbols changed, 0 rows: FUN_0087afb0 4079 to
  4158/4193, FUN_007dfc40 9114 to 9181/9274 (main's body form); every other symbol byte-identical.
- At 0beef8ab (x1880/log/modfz.out, census/{inst,fz}/census.tsv over 1602 unrowed functions): 2 symbols, 0 rows;
  0 newly equal, 2 nearer (FUN_0087afb0 4079 to 4158/4193, FUN_007dfc40 9114 to 9181/9274), 0 further.
- With D117 (lastcall-01) at main 75d4d816 (x1890 module M, modboth.sh: opt.r1fz link, llc.r1fz code generation;
  x1890/objdiff_main.txt, log/main.eval): 3 symbols changed and 1 removed (registerSpellSystemParameter, inlined),
  0 rows: FUN_007dfc40 9114 to 9181/9274, FUN_0087afb0 4079 to 4158/4193, FUN_00a54ad0 3891 to 3952/7360; every
  other symbol byte-identical.
- With D117 and the registrars' units in the helper form (x1890 module H2: main 75d4d816, leaf_007dfc40.cpp in the
  `inline` helper form, tree s's leaf_00f1b330.cpp; x1890/obj/h2.r1fz.o against h2.r1only.o, D117 alone):
  FUN_007dfc40 9195 to 9274/9274 EQUAL (44802 B), FUN_00f1b330 10467 to 10546/10546 EQUAL (50402 B). Against main
  under both rules (x1890/objdiff_h2.txt): 4 changed, 3 of them rows (FUN_00a65500, FUN_00a658f0, FUN_00a65a40)
  whose bytes are identical and whose only change is the link's numbering of `__cxx_global_array_dtor.25501..25503`
  to `.25632..25634` (FUN_00f1b330's unit adds three array destructors earlier in the link): compiler-local names the
  gate resolves by proof (tools/game_module.py docstring; match_check compiler_local_aliases). No row changes.

**The decision.** The game line's compiler takes
`tools/patches/llvm-3.7.1-fwdzero-01-integer-pointer-copy-not-predicted.patch` as a local rule whose mechanism is not
known, on the measurement alone: no row moves, nothing moves away from the base, two drafts move to it (three with
D117), and the predicate is narrower than every wider form measured against it. With D117 it brings FUN_007dfc40 and FUN_00f1b330;
alone it brings no row (the two need their helpers inlined, D117). No public release has it (3.3 to 4.0.0 give a
zero test 20:12). If a later round finds the mechanism, the rule is replaced by it.

**What it leaves.** FUN_0087afb0 (4158/4193) and FUN_00a54ad0 (3952/7360) stop at another class, the Name-assign
reload: at a field set the base compares the record's old name index in memory and reads it again after the
`lock inc` of the new one (`cmp dword ptr [rbp-0xac], ebx; je`, then `mov edi, [rbp-0xac]; test rdi, rdi`), where
this build loads it once before the compare (`test edi, edi`): FUN_0087afb0's four sites 0x87e175, 0x87e1c6,
0x87e2ed, 0x87e33e (16 bytes short, 20098 against 20114; 0x87dffb and 0x87e696 / 0x87e6a5 are displacement and
padding only), FUN_00a54ad0 from 0xa5941d / 0xa59431 on (35385 against 35417 bytes), as FUN_00e5fd10 and
FUN_008c25c0. With Record002033c0::set() defined out of line (the refused land1856, s1900/set_outofline.patch)
FUN_0087afb0 is equal and 15 rows move (snap/held.txt:1182): the class is open.

## D117. A local function whose one use is the call is always inlined: lastcall-01, a local rule whose mechanism is not known (2026-12-16)

**The question.** The base's large type registrars hold every registration in line: FUN_007dfc40 (seven, two of 22
fields), FUN_00a54ad0 (six, SystemParameter of 29 fields), FUN_00f1b330 (eighteen), FUN_01161ee0, FUN_01181360,
FUN_01149e80, FUN_012e84b0. Their frames show one inlined function per registration: the table temporaries are
distinct within a registration and shared across registrations (FUN_007dfc40: nine slots 0xc8..0x108 used 18, 18,
14, 14, 14, 14, 9, 6 and 3 times; FUN_01161ee0: fourteen slots used three times each; tree s, s1906/STATE.txt
ROUND 1904S and 1906S), the lifetime pattern InlineFunction gives the allocas of an inlined callee. Written that way
(one helper per registration, tree s's generator), 3.7.1 keeps the large helpers as calls (FUN_007dfc40 91/9274,
23122 bytes against 44802, x1888/STATE.txt). Why does the base's inliner take them?

**What the compiler sees (llvm-3.7.1 as patched, read and traced; rounds 1882X to 1888X).**
- Each helper is local (`static` at the unit stage; an `inline` function is made local by the game module's step 3a
  and decided at the link) and called once, so it gets the last-call bonus of -15000 (InlineCost.cpp:1112-1117,
  InlineCost.h:33). Its callees (Record002033c0::set, the Name assignments, the lock, the table fills) are inlined
  into it first, then the helper is costed against the registrar's call: threshold 325 (`inline`) or 225.
- Full costs after the bonus (x1886/q3/fullcosts.txt, the walk without its early exit): FUN_01161ee0's instance
  registration 875 (19 fields), FUN_007dfc40's DemoManager 1585 (22 fields) and DemoUseChara 1410 (22),
  FUN_00a54ad0's SystemParameter 3150 (29). The remarks print 845 / 820 / 830 because the walk stops at the first
  value over 812 (325 plus the speculative single-block and vector bonuses, InlineCost.cpp:1067-1080, :1267,
  :1282-1287). The excess per field is 29, 58, 50 and 98: not a fixed amount per set() call.
- One plain field costs 595 (x1886/q3/h1161.walk): calls 345 (FUN_013bad90, FUN_013baad0, three FUN_00d66e30, the
  guard's acquire and release, `__cxa_atexit`, the push) and 50 counted instructions, each with its machine
  instruction in the base's bytes (0x116239f..0x116251d) but three of the four descriptor stores, which SLP merges
  after the inliner.

**The mechanism in the base's compiler is not known.** What was excluded:
- Every cost-model route (x1886). One counted instruction fewer per set() site gives at most 15 per field: 285, 330
  and 435 against excesses of 555, 1265 and 2830. The inliner's deferral (Inliner.cpp shouldInline) fires in
  FUN_007dfc40 but the next Name destructor inlined into the helper crosses 325 again; it rescues a helper only
  when the window opens at its last field (x1886 probe n18: 875 to 280 with one field fewer, inlined).
- The threshold (x1886 item 5). A threshold able to take 880, 1590 or 3155 contradicts the base: hinted callees at
  375 are called in the base (inlinecall-01's header, round 275C's census).
- set() forms (x1882, s1900). set() static, in an unnamed namespace, a template member, or with an explicit
  `inline`: the same unit costs (115 at 225 per site) and the helpers still about 845. set() declared in the header
  and defined out of line (s1900/set_outofline.patch, the refused land1856): the helpers inline and the four large
  registrars are equal in a probe, but 15 rows move in the whole module (14 small registrations, 1890 bytes for
  1874, and FUN_0128a560 171/2232; snap/held.txt:1182, x1882/objdiff_B.txt): the base inlines set() in both.
- Body, fill-function and macro forms (tree s, s1898 to s1906). Every registration's statements in the registrar's
  body (genm.py BODY / FLAT): FUN_01161ee0 and the one-table registrars equal, but FUN_007dfc40 9073/9274 with frame
  0x1c8 against 0x128 and FUN_0087afb0 0x118 against 0xf8: clang 3.7.1 marks the lifetime of named locals only
  (CGDecl.cpp:978; sret temporaries CGCall.cpp:3149), so the fills' Name temporaries written in a body keep a slot
  each. A block scope or a do/while macro around each registration emits the same IR (s1904 probe: 9073/9274, frame
  0x1c8, as predicted). Each table's fill as its own function (genm.py FILL): the temporaries are shared within a
  registration (FUN_007dfc40 7527/9274, frame 0xe8; FUN_01161ee0, a row, 1968/2372). Only a function spanning a
  whole registration gives the base's slots.
- A force-inline attribute. `__attribute__((always_inline))` on each helper gives the same bytes as this rule
  (x1888 table: FUN_00a54ad0 3914/7360 in both, FUN_007dfc40 9182/9274, the four one-table registrars and
  FUN_012e84b0 equal; the listings are identical) because at -O2 always_inline goes through the normal inliner
  (BackendUtil.cpp:370-375), as Always (InlineCost.cpp:1364-1369) with no deferral (Inliner.cpp:376): no byte
  separates it from a cost-free inline. It is a per-function attribute that exists to steer the compiler (the
  project's crutch test, CLAUDE.md) and is NOT used.

**The census (round 1888X, main's module; x1888/lc2.tsv, lc1.tsv, kept_in.tsv, kept2.tsv).** At the link, 708
decisions on a local callee with one use: 706 inlined; the one kept for cost is registerSpellSystemParameter in
FUN_00a54ad0 (a draft; full cost 2950, 2222 instructions). At the unit stage (opt -O2 per unit), 17447 such
decisions, all inlined, the highest cost -1035. The final module keeps 6 local functions with one call: the
FUN_00a54ad0 helper, 3 varargs functions (not inline-viable in 3.7.1 either) and 2 callees with several uses at
decision time. No rowed function keeps such a callee (0 counter-examples); the only supporters are registration
helpers. Base scan (x1888/basesingle6000.txt): 290 functions of 6000 bytes or more from 0x1a3e00 have exactly one
direct call and no other reference, 53 of them with a rowed caller; our source defines none of these callees with
local linkage, so the rows do not test the rule.

**The rule.** In getInlineCost, after the checks that return Never (no callee, an optnone caller, a callee that may
be overridden, noinline), a callee with local linkage whose only use is this call and which isInlineViable accepts
(InlineCost.cpp:1405-1437, the test always_inline uses) is Always. Nothing else changes: the cost model, its
constants and the thresholds for every other callee.

**The measurement.** Compilers: tree x's assertions build of the installed source with InlineCost.cpp changed
(x1890/r1_real.patch; x1890/cc/opt.r1fz, the same build with D116's BranchProbabilityInfo.cpp, which acts in llc
only). Check: opt.r1fz over tree x's module.bc gives x1888's flag-driven result byte for byte (x1890/STATE.txt).
- Main 75d4d816, the whole game module (9347 units, build.ninja regenerated; x1890/obj/main.ctl.o built by the
  installed compiler), linked by opt.r1fz and code-generated by the installed clang-3.7 (x1892/alone.sh r1,
  x1892/objdiff_main_r1only.txt, log2/main_r1only.eval): 1 symbol changed and 1 removed
  (registerSpellSystemParameter, inlined), 0 rows: FUN_00a54ad0 3891 to 3914/7360 (its first difference then D116's
  register class at 0xa54b02; in x1888's mini 35385 bytes against 23433, the base 35417). Every other symbol byte-identical.
- Both rules at main 75d4d816 (x1890 module M): 3 symbols changed, 1 removed (registerSpellSystemParameter,
  inlined), 0 rows: FUN_007dfc40 9114 to 9181/9274, FUN_0087afb0 4079 to 4158/4193, FUN_00a54ad0 3891 to
  3952/7360; every other symbol byte-identical (census: 0 newly equal, 3 nearer, 0 further).
- The unit stage: x1888's census (above) has no cost-kept local one-use callee at the unit stage, so main's units
  compile the same under the rule; not rebuilt with it. Checked on one unit: FUN_007dfc40 with `static` helpers
  under tree x's own clang with the rule (rule at the unit stage) and with `inline` helpers under the installed
  clang and opt.r1fz (rule at the link) gives byte- and relocation-identical functions (x1890/obj/m3_7df_static.o,
  mm_7df_bi.o).
- With the registrars in the helper form (x1890 module H2: main 75d4d816, leaf_007dfc40.cpp with `inline`
  helpers, tree s's leaf_00f1b330.cpp): this rule alone FUN_007dfc40 9195/9274 (44802 bytes and frame 0x128, the
  base's; first difference 0x7e2707, D116's class) and FUN_00f1b330 10467/10546 (50402 bytes; first 0xf22f27,
  D116's class); with D116 both EQUAL (9274/9274, 10546/10546). Against main under both rules: no row changes
  (x1890/objdiff_h2.txt: three rows whose only change is the link's numbering of three compiler-local array
  destructors, D116).
- Body form and helper form are the same function under the rule (FUN_012e84b0, x1890 step 5: both EQUAL 2451/2451,
  byte-identical; relocations differ only in the numbering of 33 `.L.str.N` labels).

**The decision.** The game line's compiler takes
`tools/patches/llvm-3.7.1-lastcall-01-local-one-use-callee-always-inlined.patch` as a local rule whose mechanism is
not known, on the census and the measurement: no row moves, alone or with D116; nothing moves away from the base;
with D116 it brings FUN_007dfc40 and FUN_00f1b330, and the registrars' one form is tree s's generator form with
`inline` helpers. No public release has it: 3.3 to 4.0.0 return Always only for an always_inline call site (3.7.1
InlineCost.cpp:1364-1369, 4.0.0 InlineCost.cpp:1467-1472) and treat a local one-use callee by the cost bonus alone
(3.3 :959, 3.6.2 :1047, 3.7.1 :1117, 4.0.0 :1263). If a later round finds the base's mechanism (an unbounded bonus,
the bonus applied before the walk's early exit, or another), the rule is replaced by it.

**What it leaves.** FUN_0087afb0 (4158/4193) and FUN_00a54ad0 (3952/7360) stop at the Name-assign reload (D116's
last paragraph): not helper inlining, since every FUN_0087afb0 helper is already inlined under the installed
compiler (this rule alone leaves it unchanged, x1890 minis) and FUN_00a54ad0's SystemParameter helper is now in line
(35385 bytes against the base's 35417).

## D118. An inline function the module names once stays external while the base's other callers of it are not written (2026-12-17)

**What the tool assumed.** tools/game_module.py step 3a makes every linkonce_odr or weak_odr definition that another
definition of the module names local before the link's pipeline (D83, form step 3): once every unit is linked, nothing
outside the module can name one. That holds for the finished executable. In the unfinished module an instance the base
calls from several functions, of which one is written, is local with ONE use; the link's inliner takes a local callee
whose one use is the call always (D117, lastcall-01; stock 3.7.1 by the -15000 last-call bonus, InlineCost.cpp:1112-1117)
and deletes it, where the base calls it. Three functions equal outside the module were held for this (tree s, round 1928S,
s1928/candidates.txt): FUN_00642070, FUN_01349280, and the setByHash instance at 0x4acf60.

**What the base shows (round 1910X, scratch-archive/x1910/).**
- The base's call sites (rel32 `call`/`jmp` scan of the text, c1904/callers4.py; x1910/STATE.txt "BASE SITES"):
  0x642070 from FUN_006364e0 (0x6371e5), FUN_0063b710 (0x63bba1), FUN_0063ce90 (0x63d074); 0x1349280 from FUN_00295d50
  (0x295e7b) and FUN_00aaba60 (0xaabd99); 0x4acf60 from seven sites in FUN_002256f0, FUN_0047e690 (2), FUN_00481170 (2),
  FUN_004ac3d0 and Dispatcher00c644d0::setHandler (0xc63e76). No data slot holds any of the three addresses (qref.py). In
  the module each had ONE written caller and one use (x1910/c3R2/module.standins.log HELD lines; refsto.py). FUN_00295700,
  counted as a second caller of 0x1349280 in round 1928S, is not one: its source calls another table's insert
  (leaf_00295700.cpp:64), and the base has no call from it to 0x1349280. So 0x1349280 was D117's case, not a cost decision.
- The same instances' local marks. Held external whenever an unwritten base caller exists (the rule as first designed,
  "R1"), 52 instances of main's module (798dde1d) stay external and 7 rows move (x1910/cand/, prove.py), each by a mark
  that needs local linkage before the link's inliner: FUN_00d0da20 (Array<Triple>::add, the return no caller reads dropped
  by DeadArgumentElimination; kept: `mov eax, r14d`), FUN_002db3e0 (Array<Name>::removeSwap, its bool return dropped),
  FUN_0108d540 (Array<VectorSet>::resize, the constant 5 folded in by IPSCCP) and its three rowed callers FUN_013fb410,
  FUN_01467d60, FUN_01446550 (`mov esi, 5` at the call), FUN_0135b0f0 (its call of the variadic TextBuffer member
  FUN_00d706c0 keeps an argument DeadArgumentElimination drops when the callee is local). The base's instance of each was
  local while called from functions not written yet: the finished module is local, as the tool assumed. Of the 52, 51 are
  defined in the gate's module anyway (x1910/cand/held_table.tsv): holding them changed nothing but those marks. Every
  one of the 7 has two uses or more in the linked module, or is variadic.
- The difference is the use count: a local callee with two uses or more keeps its own cost decision at each call (175,
  D85), so the last-call deletion is a risk only when the module names the instance once.

**The rule.** In step 3a, a used odr FUNCTION is held external (left as it is, like one nothing names) when all hold: the
base has it at an address (its row in config/matched.<slug>.txt by symbol, or its name in config/functions.<slug>.txt,
or the FUN_ placeholder of its mangled name as the gate resolves it); some function the base calls it from (a 5-byte
`call`/`jmp` rel32 to that address inside a function of the table, over the whole text) is not defined by a unit of the
module (by the same lookup of every unit's definitions: a row or a draft); the linked module names it exactly once; it
is not variadic (never inline-viable in 3.7.1, and DeadArgumentElimination needs it local). Everything else in step 3a
is unchanged: an instance without an address and an odr definition that is not a function are made local as before. The
standins log carries a `HELD` line per instance (base sites, callers written, uses, the callers not written) and an `ODR`
summary line. When the last base caller is written the instance goes local and the link decides as the base's did.

**The measurement (tree x at 798dde1d, the gate's module built by ninja as control).**
- Main's module: 3602 used odr definitions: 1879 not functions, 1115 functions without an address (unchanged
  behaviour), 608 with one; of those, 439 have no base call site, 2 are held: the setByHash instance (0x4acf60; one written
  caller of five) and Object016c9f40's deleting destructor (0xeb0180, 0 of 1 caller written, its one use the vtable).
  Object: 1 symbol changed (setHandler) and 1 added (setByHash), 0 rows touched (x1910/candR2/). setHandler (a draft at
  0xc63e20): 4/74 (608 bytes) to EQUAL 74/74 (270 bytes); setByHash defined, 16/114 with main's allocate() form.
- The held units (tree s's tlg_game_nametable.h and leaf_00642070.cpp, leaf_01349280.cpp, func_004acae0.cpp,
  leaf_004acf60.cpp, three temporary rows; x1910/c3R2/): 4 held; FUN_00642070 EQUAL 168/168 (606 bytes), FUN_01349280
  EQUAL 90/90 (341 bytes), 0x4acf60 EQUAL 114/114 (433 bytes), in the whole module; the only rows touched are the three
  new ones. R1 over the same units: the three equal and the same 7 rows lost (x1910/c3R1/).
- The scan: 0.3 s over 177,977 direct call sites (x1910/scantime.py).

**Excluded, by the bytes.** Holding every instance with an unwritten base caller (R1 above: 7 rows, each a DAE or IPSCCP
mark the base's local instance carries). A stand-in caller per unwritten base caller (keeps the use count with the
instance local): its argument would block IPSCCP's constant (FUN_0108d540's 5), and an address taken blocks both passes;
not compiled. Changing the inliner: the base's own decisions are D117's.

**What it leaves.** An instance that the module names once and whose body needs local linkage (a constant argument or
a dropped return) while a base caller is unwritten would be held and lose the mark: none in main's module or tree s's
units (0 rows moved); the first one bounds the rule. The FUN_00951e70 case is not this rule's: see the answer of round
1910X (two calls in the one base caller, made by the creator's stage 1).

## D119. A spill to the frame of a value that lives through the region waits one cycle for the try-lock's exchange: frmstore-02, a local rule beside frmstore-01 (2026-12-17)

**The question.** D111 left open the frame stores of a register still read after them. Before `mov rN, 1; xor eax,
eax; lock cmpxchg` the base stores the exchange's own address register to the frame ahead of the two constants at 20
sites, after them at 35, between them at 1 (round 2010C, `scratch-archive/c2010/r2010/addrspill2.py`,
`t/addrspill2.txt`). Split by where the stored register gets its value: live into the block with the run at the block's
start, 17 before and 5 after (0x7ee144, 0xd5feb8, 0xd60397, 0x1347698, 0x13ac5e8); defined in the block, 1 before
(0xeabde4) and 24 after. This build put every one after the constants. Tree c's draft FUN_00b0da90 differs from the base
by this order alone (324/327; 0xb0de2a..0xb0de39).

**The mechanism (llvm-3.7.1 with main's patches, read and traced).** The post-RA list scheduler orders by height, then
(lockinc-01) a locked inc last, then the nodes solely blocked, then the lower NodeNum, which is the input order
(`LatencyPriorityQueue.cpp` latency_sort). The constants feed the exchange at latency 1; a store reaches it by the
barrier-chain edge (`ScheduleDAGInstrs.cpp:937`), latency 0 unless frmstore-01 applies (a free value: the store kills
its register). At 0 the store is one below the constants and goes after them whatever the input order; at 1 it ties and
the allocator's order decides. Traces (round 1912X, the debug build, `-debug-only=post-RA-sched`):
- FUN_00b0da90 (c2010 `t/pra.txt` 5150-5230): the region is the spill of RBX, the two constants and LCMPXCHG32 [RBX+588];
  RBX is live into the region and read after it (the LEA after the flags copy); the spill is first in the input.
- FUN_00f00e10 (rowed, AFTER in the base at 0xf00e56): one region of seven nodes (`x1912/t/f00e10.pra.txt`): the
  volatile `state` store, the spill of RDI (live in; the exchange KILLS it: `LCMPXCHG32 %RDI<kill>`), `lea rbx, [rdi+24]`,
  the spill of RBX (defined in the region), the constants, the exchange. With the RDI spill at 1 the latency queue takes
  the lea (it solely blocks the RBX spill) and then the RDI spill by NodeNum before the constants: not the base. With
  the RBX spill at 1 the lea rises above the `state` store (D111). The base keeps both at 0.

**What the base separates on.** The value's life in the region. A spill whose register comes into the region and goes
out of it (no definition above the store, no kill or redefinition below it) takes 1; a spill of a value the region
computes (defined above it) or one the region ends (killed below it, f00e10's address at its exchange) keeps 0. Over
the module the post-RA DAG holds 401 frame stores of one register the store does not kill above an LCMPXCHG barrier
(`x1912/log/frm2_trace.txt`): 5 live through the region, 386 are redefined below (a spill of RAX before `xor eax, eax`,
the registrations), 9 defined above, 1 killed at the exchange (f00e10). All 401 are spill slots (FixedStack): the
slot's kind does not separate them.

**Candidates (round 1912X; debug build, the module's code generation of ef46cc9a's `module.lto.bc`, x1868 objdiff
against the gate's module object).**

| | rule (frame store of one register the store does not kill, above LCMPXCHG, post-RA) | changed | rows moved |
|---|---|---|---|
| v1 | always (D111's t2) | 6 | 1 (FUN_00f00e10 114/114 to 109/114) |
| v2 | not defined above in the region | 5 | 1 (FUN_00f00e10 to 111/114) |
| v3 | not defined above, not killed or redefined below (lives through) | 3 | 0 |
| v4 | the exchange does not kill it | (f00e10 extracted: 112/114) | at least 1 |
| v5 | v2 and v4 | 4 | 0 |

v5 adds FUN_007f3430 (a draft at 20/424) where a reload of rsi spilled back before `xor eax, eax` moves above a heap store;
no base site reads that shape. v3 is the narrowest and is taken.

**The written sites of the class.** Of the 56 sites, 5 functions are written in main (FUN_00f00e10 row; drafts
FUN_0046e5a0, FUN_00a45680, FUN_00404620, FUN_0052bd30 as Object016ab238::slot15) and one in tree c (FUN_00b0da90). Under
the rule: 0x46e6af (live in, BEFORE in the base) and 0x52c38f (live in, BEFORE) take the base's order; 0xf00e64 and
0xa456bf (AFTER) are unchanged; FUN_00404620's draft has no exchange; FUN_00b0da90 EQUAL. One store outside the 56 of the
same kind, FUN_013403e0's rsi spill before an unlock exchange (`xor ecx, ecx; mov eax, 1`), takes the base's order
(0x13409de).

**Source forms excluded.** None reaches the edge: every store of the class is the allocator's spill (a FixedStack
operand), and the region holds nothing of the source's but the constants and the exchange (round 2010C for
FUN_00b0da90; D111's rounds for the free stores).

**The decision.** The game line's compiler takes `tools/patches/llvm-3.7.1-frmstore-02-live-through-frame-store-
before-cmpxchg.patch`: after allocation, the barrier edge of a store into an x86 LCMPXCHG takes TrueMemOrderLatency (1)
also when the store does not load, is addressed off the frame or stack pointer, stores one register it does not kill,
and that register is neither defined by an instruction of the region above the store nor killed or redefined by one
below it. NOT changed: frmstore-01's condition, every other edge and barrier, heap and global stores, a spill of a value
the region defines or kills, the heights' rule and the queue. No public release has it (3.7.1 :937 is 0; 3.9.1 / 4.0.0
take 1 for every store before a barrier that may load, D111's t1, which moves two rows): a local rule like frmstore-01,
the latency r259673's, the condition read from the base's split.

**The measurement.** Round 1912X (tree x at ef46cc9a; `scratch-archive/x1912/STATE.txt`): the candidate compiler built
from main's patches and this one: 3 functions change, 0 of the game rows' symbols (bytes and relocations compared per
symbol with the gate's module): FUN_0046e5a0 (39/234, the site in the base's order), FUN_013403e0 (44/500, the same),
FUN_0052bd30 (424/463 to 427/463). Tree c's FUN_00b0da90 in its mini (c2008 STATE 1430's units, drafts_b0da90 and the
overlay's array header): 324/327 to EQUAL 327/327 (1455 bytes). Newly equal in main's module: none. Round 1918X (origin/main 5298c8cb, the rule alone, `x1918/objdiff_f3.txt`): the
same 3 functions, 0 rows; tree c's FUN_00b0da90 again 327/327 in its mini under the full build
(`x1918/obj/mb3_x1918.o`). The rule brings no row of main by itself: its row is FUN_00b0da90, when tree c's draft
lands.

**What it leaves.** The 5 live-in block-start AFTER sites (all unwritten) are under the rule a tie decided by the
allocator's order. The base's own blocks support that: at 0x7ee12e..0x7ee144 one region has the r15 spill before the
constants and the r12 spill (the exchange's address) after them, which only the input order separates; in FUN_013475a0
(AFTER) `this` is in r13 from the entry to the end, unsplit, where its BEFORE sibling FUN_013ac000 keeps it in rdi and
copies it around the loop's call (split intervals, the join block's interval starting at the block's start). The first of
the five that is written tests this: if its allocator puts the spill first, the rule is wrong for it. The 1 BETWEEN
(0x404810) and the defined-in-block BEFORE (0xeabde4, no `mov rN, 1` in its run) are not read.

**The check (round 1918X, `scratch-archive/x1918/STATE.txt`).** The three install texts (frmstore-02, lockinput-01,
lockload-01) apply clean in build_llvm.sh's glob order over the pinned tarballs and the 29 installed patches (8th, 18th,
19th; no offset, no fuzz), and the two files they change are byte-identical to the sources the rounds measured. A full
build from that source (Release, as build_llvm.sh configures it) rebuilt both stages of tree x's game module at
origin/main 5298c8cb (9,386 units: every unit's bitcode and the link stage's `module.lto.bc` byte-identical to the
installed compiler's) and the 85 src/sce objects (byte-identical); with it in place the gate (`tools/check_elf.py
--gate`) passes: 14,577 rows equal, the text, relro and data segments identical to the base. Against the installed
compiler 28 functions change, none a row's symbol: 3 by frmstore-02, 13 by lockload-01, 12 by lockinput-01 (each rule
alone, disjoint). 16 functions become equal and are rowed with the rules (rows.patch); the libraries (LLVM 3.3,
config/flags.base.txt:208) are another compiler and do not take the patches.

## D120. After allocation a locked increment or exchange-and-add waits one cycle for the loads before it: lockload-01, a local rule (2026-12-17)

**The question.** Before a `lock xadd` whose operand is a constant the base takes a free load first and the constant
after it: FUN_00e76ae0 0xe76b96 `mov rdi, [rdx+0x18]; mov r8d, 1; mov esi, 1; mov r9d, 1; lock xadd [rip+D], r8d`
(the script binding's serial, the draft at 60/62 with the constant first), the same at FUN_002186c0 0x2187bc. D115
("What it leaves") and the draft's note (leaf_00e778e0.cpp:107) name it. What does the scheduler see?

**The mechanism (llvm-3.7.1 with main's patches and frmstore-02; debug build, `-debug-only=post-RA-sched`, round 1914X,
`scratch-archive/x1914/t/oe76.pra.txt` from line 700).** One region of seven nodes: SU0 the load of rdi (a call
argument: its live-out edge gives it height 5; its edge to the xadd is the barrier edge of a load, latency 0,
ScheduleDAGInstrs.cpp:1147 of main + frmstore-02), SU1 `mov r8d, 1` (height 6: 1 + the xadd's 5, which is its edge of 4 to
`inc r8d` + 1), SU2 the LXADD32, SU5/SU6 the other constants (height 1). The latency queue takes SU1 first by height
(6 against 5). Not a tie: the edge decides.

**What the base separates on.** Round 1914X's census of the base (`x1914/cen602.py`, `cen602b_base.tsv`: every narrow
locked inc / xadd of the game region, each free load of its block segment against each register-only input of the
lock, the load's registers ready from the segment's start): before an xadd with a constant input the load is first at
83 pairs and second at 10 (all ten one site, 0x84947f, whose constant 0x8493b1 sits above a long run of loads); before a
`lock inc` with a `lea` input, 495 against 89. The base takes the loads chained before the lock first.

**Candidates (debug build; the module's code generation of 6593e928's `module.lto.bc` with frmstore-02, x1868 objdiff
against the gate's module; `x1914/modeval.sh`).**

| | rule (post-RA, order edges into a LOCK_INC or LXADD from an access that is not locked: +1 cycle) | changed (vs frmstore-02) | rows moved |
|---|---|---|---|
| lkx1 | every access (loads and stores) | 59 | 3 (FUN_013bb3f0, FUN_0131f450, FUN_0131e5d0: an xadd's inputs above the stack guard's frame store, 0x13bb407..0x13bb416) |
| lkx4 | loads only | 13 | 0 |

lkx4 is taken.

**The written sites.** `x1914/sites_lkx4.txt` (every change hunk looked up in the base's function): 36 hunks in the
base's order, 9 undecided by the text search (FUN_00b5d6e0 and FUN_013493e0 among them, both now equal), 1 the other way
in FUN_008ac030 (16/148: it reloads [rbp-0x58] where the base keeps r12; not comparable). FUN_002186c0's score falls
51 to 50/131 by alignment (487 bytes against 493); its site takes the base's order (0x2187bc..0x2187c0).

**Source forms excluded.** The load and the constant come from one call's arguments
(`FUN_00cb8d50(source->type, 1, source, target, __sync_add_and_fetch(&D_5945a14, 1), ...)`); C++ leaves the order of
argument evaluation open and clang emits them in the IR's order, which reaches the post-RA pass as the base's (round
599C, the note). No statement order moves the constant below the load; a volatile or a barrier adds bytes.

**The decision.** The game line's compiler takes `tools/patches/llvm-3.7.1-lockload-01-locked-inc-xadd-waits-for-loads.patch`:
after allocation, every order edge (barrier or chain, not artificial) into an x86 LOCK_INC or LXADD from a load that
does not store, is not a call and is not locked takes one cycle more. NOT changed: stores (lkx1 moves three rows), every
other locked instruction (LCMPXCHG keeps frmstore-01/02, LOCK_DEC lockdec-02), data edges, the queue. No public release
has it (3.9.1 / 4.0.0 `addPredBarrier` gives a load before a barrier 0): a local rule.

**The measurement.** Round 1914X (tree x at 6593e928): 13 functions change against main + frmstore-02, 0 of the game
rows' symbols. Newly equal: FUN_00e76ae0, FUN_00b5d6e0, FUN_013493e0, FUN_008b1090, FUN_008b1d60, FUN_008b2020 (the
last three: FUN_0088b4e0's lambdas $_8, $_10, $_11; round 1914X's census keyed $_12 and $_13 to the addresses of $_10 and
$_11); nearer FUN_008ac270 42 to 43/138, FUN_008ad0f0 216 to 220/222. Round 1918X (origin/main 5298c8cb, the rule alone,
`x1918/objdiff_lkx4.txt`): 13 functions, 0 rows; proved equal (`x1918/prove_new_cand.txt`) FUN_00e76ae0, FUN_00b5d6e0,
FUN_013493e0 and five lambdas' `_Call`: FUN_008b1090 ($_8), FUN_008b1d60 ($_10), FUN_008b2020 ($_11), FUN_008b2280
($_12), FUN_008b2540 ($_13) (each `_Call` follows its lambda's rowed `_Move`: 0x8b1d10, 0x8b1fd0, 0x8b2230, 0x8b24f0):
8 rows.

**What it leaves.** The base's 233 pairs where a constant input of an xadd is above the frame reload of the xadd's own
address (0x1b0b98 `mov eax, -1; mov rdx, [rbp-0x48]; lock xadd [rdx], eax`) against 95 the other way: the reload is a
data predecessor of the lock, 5 cycles high, first in every build of ours; not a chain question.

**The check (round 1918X, `scratch-archive/x1918/STATE.txt`).** The three install texts (frmstore-02, lockinput-01,
lockload-01) apply clean in build_llvm.sh's glob order over the pinned tarballs and the 29 installed patches (8th, 18th,
19th; no offset, no fuzz), and the two files they change are byte-identical to the sources the rounds measured. A full
build from that source (Release, as build_llvm.sh configures it) rebuilt both stages of tree x's game module at
origin/main 5298c8cb (9,386 units: every unit's bitcode and the link stage's `module.lto.bc` byte-identical to the
installed compiler's) and the 85 src/sce objects (byte-identical); with it in place the gate (`tools/check_elf.py
--gate`) passes: 14,577 rows equal, the text, relro and data segments identical to the base. Against the installed
compiler 28 functions change, none a row's symbol: 3 by frmstore-02, 13 by lockload-01, 12 by lockinput-01 (each rule
alone, disjoint). 16 functions become equal and are rowed with the rules (rows.patch); the libraries (LLVM 3.3,
config/flags.base.txt:208) are another compiler and do not take the patches.

## D121. At the post-RA list scheduler a lock input waits for the node that holds the register another lock input will redefine: lockinput-01, a local rule (2026-12-17)

**The question.** Before a Name's raise (`mov esi, r15d; lea rdi, [table]; shl rsi, 5; lock inc [rsi+rdi+0x10]`) the
base stores the command's vptr from rdi first and copies the index after it: FUN_009f5c80 0x9f5d35..0x9f5d39,
FUN_007aa0a0 0x7aa13d..0x7aa141, FUN_00a13d70 0xa13e8d..0xa13e91 (and 0x7abb80, 0x7ac330, the same body); this build the
copy first (each draft two instructions off). D115 ("What it leaves") names 0x9f5d35. Round 602C proposed a priority
test for it (tools/patches/proposed/llvm-3.7.1-lockinc-01-postra-lock-inputs-after-chained-access.patch, part (1)),
never decided.

**The mechanism (llvm-3.7.1 with main's patches and frmstore-02; round 1914X, `x1914/t/o9f5.pra.txt` 570-830).** The
region 0x9f5d18..0x9f5d5c: SU2 the +8 store of rsi, SU4 the vptr store of rdi (chain edge into the lock at latency 1: no
underlying object, the alias chain's TrueMemOrderLatency because the lock loads), SU5 the copy (`%ESI = MOV32rr %R15D,
%RSI<imp-def>`), SU6 `shl`, SU7 `lea rdi, [D_17ac870]`, SU8 LOCK_INC32m (height 3, its exit edge). Heights SU4 4, SU5 5
(1 + 1 + 3), SU7 4. The anti-dependence breaker renamed the vptr's RSI to RDI before this DAG ("Breaking
anti-dependence edge on RSI with 3 references using RDI!", line 562); in the DAG before it the store read RSI and the
copy was ordered after it. After SU2 the queue takes SU5 over SU4 by height: the edge decides, not a tie. SU4 has one
property SU5 and the other stores lack: an anti edge into SU7, a lock input (it reads rdi, which the lea redefines).

**What the base separates on.** FUN_002d8930 (draft 41/83) shows the boundary: 0x2d89f9..0x2d8a0e `mov [rdx+rax], rdi (vptr);
mov esi, r15d; mov [rdx+rax+0x10], r13; mov qword [rdx+rax+0x18], 1; lea rdi, [table]; shl rsi, 5; lock inc`: the copy
after the store whose register the lea redefines, before the two stores that hold nothing a lock input writes. The same
at 0x1262f94 (`mov [rbx+0x28], eax` before `mov r13d, r14d`, eax redefined by `lea rax, [table]`; `mov [rbx+0x2c], 0`
after it) and the other way at 0x13f1972 (`mov esi, r15d` before `mov [rbx+0x28], eax`, the lea writes r8). Census of
the base (`x1914/cen602b_base.tsv`, every narrow locked inc / xadd, each access of its block segment ready from the
segment's start against each register-only input): an access that reads a register a lock input below it redefines is
first at 259 pairs (252 stores, 7 loads) and second at 3 (0x8b7cda, where the load writes the copy's source: a register
order the census's free test misses; 0xf5d1b3 and 0xf9f6a0, at joins whose stored eax is a phi); an access without that
property: no rule, the heights decide (stores first 1341 / second 178, loads 1578 / 399).

**Candidates (debug build; module code generation of 6593e928 with frmstore-02).**

| | rule | changed | rows moved | the twins | 2d8930's site |
|---|---|---|---|---|---|
| lk602 | 602C part (1): a lock input below every access chained to a narrow lock, ahead of the height | 32 | 0 | equal | copy after all three stores (not the base) |
| lkanti=2 | anti edges into a lock input at latency 1 | 45 (vs the module) | 13 | equal | copy after all three stores |
| lkstale | the breaker's old anti edges kept | (5 functions) | | 74/78 (two other sites move away) | |
| lkpri | a lock input below a node that is not one and has an anti edge into one, ahead of the height | 12 | 0 | equal | the base's order |

lk602 changes 32 functions with 0 rows and 8 newly equal, but its hunks include two the base has the other way
(`x1914/sites_lk602.txt`: FUN_002d8930 above, FUN_002b0d10's `add qword [rbx+0x48], -0x20` lifted above
`mov rax, r14`): its property is wider than the base's. lkanti delays the lea a cycle and moves 13 rows
(`objdiff_a2.txt`). lkpri is taken.

**Source forms excluded.** The store and the copy are one `push<T>(name)`'s inline body (the command's vptr and the
Name's copy-construct, tlg_game_object01388080.h); the order of the two in the IR is the base's up to the post-RA pass
(round 599C, leaf_009f5c80.cpp's note), and the anti-dependence breaker's renaming (RSI to RDI) is what frees the copy.
No statement order reaches the post-RA queue; a volatile or a barrier adds bytes.

**The decision.** The game line's compiler takes
`tools/patches/llvm-3.7.1-lockinput-01-lock-input-after-holder-of-its-register.patch`: in latency_sort, after
lockdec-02's test and before the height, a LOCK INPUT (a node with no memory access whose data successors, through such
nodes at most four deep, all end at an x86 LOCK_INC or LXADD of 4 bytes or less) sorts below a node that is not a lock
input and has an anti edge into one. NOT changed: the DAG, every latency and edge, the breaker, lockinc-01's tie, every
pair without such an anti edge (602C's wider test is not taken), every other locked instruction. No public release has
it: a local rule.

**The measurement.** Round 1914X (tree x at 6593e928, with frmstore-02; `x1914/STATE.txt`): 12 functions change, 0 of
the game rows' symbols. Newly equal: FUN_007aa0a0, FUN_007abb80, FUN_007ac330, FUN_009f5c80, FUN_00a13d70, and the three
FadeModel constructors FUN_00ff6830 (Object016c06c8), FUN_00ff8740 (Object016c0710), FUN_00ffde40 (Object016c0758);
further 0; round 1918X (origin/main 5298c8cb, the rule alone, `x1918/objdiff_lkpri.txt`): the same 12 functions, 0
rows, the 8 proved equal (`x1918/prove_new_cand.txt`; FUN_00ffde40's header static VECTOR_W at 0x5acf760 is the one 15
rowed functions of func_01000ba0.cpp reference); FUN_002d8930's site takes the base's order (the draft stays 41/83 for its other residuals).
`x1914/sites_pri.txt`: 18 hunks the base's order, 0 the other way, 6 not decidable by text (FUN_00802f10,
FUN_00b5d170, FUN_0088b4e0: the base's registers differ there).

**What it leaves.** The three base exceptions of the census (0x8b7cda, 0xf5d1b3, 0xf9f6a0), not in written functions.
FUN_004bbcf0 0x4bbe60 (draft 124/126, D115's other named site): the base takes `shl rsi, 4` (the store's offset) before
`mov rdi, rcx` (the copy); no anti edge into a lock input there; the rule does not touch it (not among the 12).

**The check (round 1918X, `scratch-archive/x1918/STATE.txt`).** The three install texts (frmstore-02, lockinput-01,
lockload-01) apply clean in build_llvm.sh's glob order over the pinned tarballs and the 29 installed patches (8th, 18th,
19th; no offset, no fuzz), and the two files they change are byte-identical to the sources the rounds measured. A full
build from that source (Release, as build_llvm.sh configures it) rebuilt both stages of tree x's game module at
origin/main 5298c8cb (9,386 units: every unit's bitcode and the link stage's `module.lto.bc` byte-identical to the
installed compiler's) and the 85 src/sce objects (byte-identical); with it in place the gate (`tools/check_elf.py
--gate`) passes: 14,577 rows equal, the text, relro and data segments identical to the base. Against the installed
compiler 28 functions change, none a row's symbol: 3 by frmstore-02, 13 by lockload-01, 12 by lockinput-01 (each rule
alone, disjoint). 16 functions become equal and are rowed with the rules (rows.patch); the libraries (LLVM 3.3,
config/flags.base.txt:208) are another compiler and do not take the patches.

## D122. After allocation a lock's reload of its spilled operand is taken at its use, after the lock's other inputs: lockreload-01, a local rule (2026-12-18)

**The question.** D120 ("What it leaves") named the base's pairs where a constant input of a locked exchange is above
the frame reload of the exchange's own address (0x1b0b98 `mov eax, -1; mov rdx, [rbp-0x48]; lock xadd [rdx], eax`).
This build always reloads first. Four drafts of tree s differ from the base by this order alone: FUN_00ce50e0 at
0xce5200 (168/177), FUN_0133fcb0 at 0x13400b0 (269/272), FUN_003695e0 and FUN_003697d0 at 0x36977b and the same
place of the twin (121/125 each). Tree s read it as the allocator's split point (a reload at the block's top against
one at the use; `s2004/STATE.txt` 2837, 2900, 2939).

**Where the reload is made (llvm-3.7.1 with main's patches; round 1920X, the debug build, tree s's single-unit
`lto.bc` of the three units, `scratch-archive/x1920/t/`).** At every one of the four sites the allocator puts the
reload where the base has it. FUN_003695e0 (`369_ra.txt` 1538-1590): the region split of the lock's address spills on
entry to BB#7 (`leaveIntvAtTop`, SplitKit.cpp:581); the rest of the interval goes to the inline spiller, whose
spillAroundUses inserts `reload: 1528r MOV64rm <fi#5>` directly before the LCMPXCHG at 1536r
(InlineSpiller.cpp:1183-1195, 1298-1299), after the constants at 1504r and 1520r. FUN_00ce50e0 (`ce5_ra.txt` 2911:
reload 2380r, constants 2368r/2376r, use 2384r) and FUN_0133fcb0 (`fcb_ra.txt` 3476: 5800r before 5808r) the same.
The post-RA list scheduler then lifts the reload: its data edge into the lock is the load's write latency, 5, so its
height is the lock's plus 5 against the constants' lock plus 1 (`369_pra.txt` 1560-1620: reload 8, `xor ecx, ecx`
4, `mov eax, 1` 4, the stack guard's GOT load 4; `ce5_pra.txt`: 9 against 5; `fcb_pra.txt`: 15 against 11), and the
queue takes the highest first (LatencyPriorityQueue.cpp latency_sort). With the post-RA pass off
(`-post-RA-scheduler=false`, `obj/nopra.o`) this build's order at the paired written sites is the base's: 18 of 18
constant-above sites, the 1 reload-first site too (`pair20.py cen_base.tsv cen_nopra.tsv`). Tree s's reading is
refuted: the split is the base's; the scheduler moves the reload.

**What the base separates on.** The load's kind, at a locked instruction only. Census of the base (`x1920/cen20.py`,
`cen_base.tsv`: every locked xadd, cmpxchg, inc, dec of the game region whose address register a `mov r64, qword ptr
[rbp - X]` writes in the same block): every constant input above the reload 862 (631 cmpxchg, 231 xadd), and in all
862 the reload is directly before the lock; the reload above every constant 16, each the first instruction of its
block or of a region after a call or another lock (0x3b18de, 0x8a791c, 0xe65ad7, 0x131ee04, ...); mixed 14 (an
unlock's ecx reused: the reload has later readers). Reloads off rsp the same (`cen20b.py`: 62 against 5). A heap load
of the lock's address is the other way: first 217, after the constants 20 (`cenb_base.tsv`). In the written functions
the two reload-first sites that pair with ours (0xed7a17, 0xed7f0b) load a named local (`LD8[%instance]`,
`t/ed79_pra.txt`), not a spill slot. And the base lifts spill reloads everywhere else: the same edge at 0 into every
user moves 1,476 rows (r3 below). So the rule is a spill slot's reload into a locked instruction.

The edge must be 0, not 1. At 1 the reload ties the constants and, once they are taken, it is the lock's one
unscheduled predecessor (NumSolelyBlocked 1) and goes before the stack guard's GOT load; the base has that load
above the reload (0x369782). At 0 the reload's height is the lock's, below every input and below the GOT load.

**Candidates (round 1920X; the debug build's `-rldlk=<n>` over `x1918/mod2/module.lto.bc`, origin/main 7797a0ba;
control = the debug build with main's three rule switches, objdiff 0 changed against main's compiler's object
`x1918/obj/cand2.o`).**

| | the data edge from a spill slot's reload | changed | rows moved |
|---|---|---|---|
| r1 | into a locked instruction (LOCK_*, LXADD, LCMPXCHG, XCHG with memory): 0 | 25 | 0 |
| r5 | r1, the lock's address operand only | r1 byte for byte | 0 |
| r2 | into a locked instruction: 1 | 24 | 0 |
| r3 | into any instruction: 0 | 2,103 | 1,476 |

(r1's objdiff names FUN_001af750 by its FUN_ part only: the module's `Object016aa5d8::FUN_001af750` is another
function; the row is src/sce `_ZN14Record001af730D1Ev`, and the 85 src/sce objects compile byte-identical under r1,
`x1920/sce.sh`.) r2 leaves FUN_0046de30 at 166/168 and FUN_003695e0 at 123/125. r1 is taken.

**The written sites.** Under r1 (`delta_r1.txt`, `sites_r1.txt`): FUN_0046de30 163/168 to EQUAL, FUN_00a45680
185/189 to EQUAL; tree s's FUN_0133fcb0 272/272, FUN_003695e0 and FUN_003697d0 125/125 (EQUAL), FUN_00ce50e0
168/177 to 172/177 (left: its second unlock 0xce5361 keeps the GOT load of r13 above the constants and reloads into
rsi where the base uses rdx: other classes). Nearer FUN_001b0a40 168 to 178/191, FUN_00cb5f90 208 to 210/217,
FUN_0075de10, FUN_0138b610. One site keeps a difference: 0xa930ed (FUN_00a92c30, 20/314) now reloads after the
constants as the base does, but our allocation copies the stack guard's GOT value to r15 after it (`mov r15, rbx`, the
GOT load's height 6 = the reload's), where the base keeps rbx: the GOT load stays below the reload. Five far drafts
lose one instruction each (FUN_00586470, FUN_00587d10, FUN_007f3430, FUN_0088b2b0, FUN_00e6c620; the anti-dependence
breaker renames along the new critical path).

**Source forms excluded.** None reaches the edge: the load is the spiller's (a FixedStack spill slot), made where the
allocator runs out of registers for the lock's address. Tree s's c3 for FUN_003695e0 (the array named through `tail->`
at each use, no reference local) compiles identical (`s2004/STATE.txt` 2901).

**The decision.** The game line's compiler takes `tools/patches/llvm-3.7.1-lockreload-01-spill-reload-into-lock-at-
use.patch`: after allocation, every data edge into an x86 locked instruction from a reload of a spill slot (a load
that does not store, one memory operand, a FixedStack object the frame marks as a spill slot) takes latency 0. NOT
changed: every other load, a reload into any other instruction, order, anti and output edges, the heights' rule, the
queue. No public release has it (3.9.1 / 4.0.0 compute the edge from the load's write latency): a local rule.

**The measurement.** Round 1920X (`scratch-archive/x1920/STATE.txt`). A full build of main's source with this patch
(`x1920/cc/src34`: the pinned tarballs, the host patch and main's 31 in build_llvm.sh's glob order, this one 20th
after lockload-01, dry-run clean, no offset or fuzz; Release as build_llvm.sh configures it; `cc/build34`) code-generated
tree x's game module at origin/main d0d2cbf9 (the installed compiler's `module.lto.bc`, `x1920/mod/`): against the
installed compiler's `module.o` 28 functions change, none a row's symbol (objdiff's one hit, FUN_001af750, is a name
match: the row is the src/sce object `_ZN14Record001af730D1Ev`); the debug build's `-rldlk=1` gives the same object
(objdiff 0). The 85 src/sce units compile byte-identical under the installed and the candidate compiler. The libraries
(LLVM 3.3, config/flags.base.txt:208) do not take the patch. Newly equal in main's module: FUN_0046de30 (168/168),
FUN_00a45680 (189/189), FUN_0133fcb0 (272/272); in tree s's units FUN_003695e0 and FUN_003697d0 (125/125 each).
Nearer: FUN_001b0a40 168 to 178/191, FUN_002a7a00 321 to 326/329, FUN_00cfebd0 167 to 173/182, FUN_00cb5f90 208 to
210/217, FUN_01338b20 116 to 118/168 (its lock-retry reload, the same class), FUN_0138b610 75 to 76/255, FUN_00ce50e0
(tree s) 168 to 172/177. Further by one to four, all far drafts: FUN_00586470 47 to 43/818, FUN_00587d10, FUN_0075de10,
FUN_007f3430, FUN_0083ea20, FUN_0088b2b0, FUN_00e6c620. The gate itself was not run with the candidate in place (the
objdiff covers every row symbol of the module; the IR stages do not use this file).

**What it leaves.** The 16 base reload-first sites are block or region tops whose load is not known to be a spill
(in the written functions both are named locals). The GOT-load order at 0xa930ed and 0xce5361 (allocation).

## D126. The break of a failed check is an assembly statement, `int 0x41`, not the builtin: `DEBUG_BREAK()` (2026-12-22)

**The question.** At 55 traps in 11 functions the base has a register copy ahead of `int 0x41` where this build has it
after (round 2150F, tree f: CreateResoruce FUN_01323610, 741/774 at the base's size, 14 such places). The tree writes
the trap as `__builtin_debugtrap()`. Tree f's lead was the register splitter's last split point.

**It is not the splitter.** Census of every `int 0x41` of the game region (round 1932X, `x1932/q1/cen41.py`,
`t/cen41.txt`): what stands ahead of the trap is not only split copies. 0x149a185 `mov rdi, r14` is a call's argument,
0x130e3aa `xor eax, eax` a constant; the `shr` that reads the copy of 0x149a182 stays below the trap. Where a load or
a store follows the trap in its block the trap goes first and an independent copy after it (0x13165e7, 0x130811b).
That is the post-allocation list scheduler with the trap at height 0.

**The mechanism (LLVM 3.7.1, read).** The builtin selects `INT` (X86InstrSystem.td:73). Its pattern makes it load and
store, its class WriteSystem has latency 100 on btver2 (X86ScheduleBtVer2.td:339), and a loading instruction with no
register successor and a latency above 1 gets an artificial edge of latency - 1 to the region's exit
(ScheduleDAGInstrs.cpp, buildSchedGraph). So it has height 99 and is always first. An assembly statement without
operands does not load and has no scheduling class: height 0.

**The source form reaches it.** `__asm__ __volatile__("int $0x41")`:

| | builtin | assembly | assembly with a "memory" clobber |
|---|---|---|---|
| FUN_0149a140 (IR swap, code generation) | 74/84 | 84/84 | 74/84 |

**What separates it from a compiler rule.** A rule that lowers the builtin's latency would give the same order. It
would not keep two equal traps apart: BranchFolding ends a common tail at an assembly statement
(BranchFolding.cpp:360) and merges two `INT`. FUN_01303570's note (round 1106S) had recorded that the base keeps both
of its last traps where this build merges them; with the assembly it has the base's five traps and the base's size
(66/186 at 821 B to 180/186 at 828 B). One form gives both facts, so no rule is proposed.

**The decision.** `src/include/tlg_debug_break.h` defines `DEBUG_BREAK()` (derived name) as the statement; the game's
three check headers (tlg_game_assert.h, tlg_game_gnm.h, tlg_game_jsbuffer.h) and three units use it. It emits the
instruction it names, as the ruled `rdtsc` statements do (D34), so it steers nothing. `tools/dev_native_allow.txt`
needs its line. The library's `HK_BREAKPOINT` (`int3`, D19) is not touched.

**The measurement.** Tree x at origin/main 2e695072, the installed compiler, the units recompiled from source and the
module relinked (`x1932/q1/mod.sh`, `t/objdiff_q1.txt`): 6 functions change, 0 rows. Equal in the module: FUN_0149a140
(84/84), FUN_0131cc50 (87/87), JsVolatileMemory::AllocateInArc 0x1305ce0 (110/110), FUN_01305e90 (208/208). In a mini,
tree f's FUN_01323610: 774/774 (3,946 B). Nearer: FUN_01303570. FUN_00df4890 is a far draft (17/164 before and after).
Instruction equality is by match_check's compare; the gate was not run.

**What it leaves.** Whether Sony's header spells its break this way is not shown by a source; the bytes are the
evidence. `int 0x41` no longer dates the game's compiler: D2's item 3 and the `int 0x41 / int3` line of
`tools/fingerprint.py` read it as the builtin's lowering in 3.7 or later, and an assembly statement gives it under any
release.



## D133. The pre-commit gate may run on a faster build host, on a tree proven identical (2026-12-22)

**The question.** The gate is the project's one proof, and on the four-core machine the matching trees share it
takes over an hour a landing (measured 2026-12-22: 65 minutes for the row comparison of 11,893 game rows on one
contended core, 3 minutes for the compile). A second machine (20 threads) compiles the whole game module from nothing
in 243 s. May the hook's gate run there?

**The decision.** Yes, through `tools/gate_remote.sh`, called by the pre-commit hook (`tools/install_hooks.sh`),
under three conditions that keep the proof what it was. (1) The host gates this tree: the script sends the changed
files and then compares a sha256 manifest of every path the gate reads (`src`, `config`, `tools`, `docs`,
`build.ninja`, `build.sh`, `README.md`, `.clang-format`) and of the compiler binaries on both sides; any difference and
the gate runs here. The base files are verified by the gate itself against `config/sha256sums.base.txt`, there as here.
(2) A gate that ran there and failed is a failure (exit 1), never a reason to run it here. (3) When the host cannot be
used (unreachable, not identical, the run cut off, this tree changed while it ran), the script exits 75 and the hook
refuses the commit: the gate is not run on the development machine (the owner's ruling, 2026-12-22, the day this
record landed; the first form of the hook ran `tools/build.sh gate-all` here in that case). Nothing but the gate's exit status is taken from the host; the
progress files it refreshes are generated by the same tools from the same tree.

**Not changed.** The gate's tools, its rows and its cache key. D123 to D132 are numbers of study records not yet
landed.

## D134. The gate's two phases run on every core, with the serial gate's answer (2026-12-22)

**The question.** The gate takes about 50 minutes on a 20-thread machine because its two phases run on one thread: the
row comparison (`check_elf.check_all`, 15 to 20 minutes even with every row in the cache) and the layout
(`layout_link.build_image`, 1,929 s). May they use every core without the proof changing?

**The measurement.** 150 random rows (146 units), every row in the cache, one process, sampled
(`g1932/prof-check2.txt`, `prof-image.txt`): the comparison is not where the time goes. 51% of the row phase was
`with_split_statics`, which matched a pattern against every relocation of the whole module (384,911) once per game
unit, about 140 ms each, for an answer that is the same for every unit; there are 8,470 game units and both phases
ask, so that one scan is about 20 minutes of each. Resolving the relocations (`apply_relocs`) was 3% of the layout's
sample. After a module rebuild the module's object is parsed three times, and attributing a section-relative
relocation to its named local walked the section's whole table (43 s to 13 s for the functions, 34 s to 8 s for the
data, once the table is searched by address).

**The decision.** Two changes, both off when `TLG_GATE_WORKERS=1`, which runs the serial code.

1. The repeated scans keep their answer: the split statics' resolution per object state (only when every split static
   has a unit that defines it, the one case in which the asking unit is not read), a section's named locals searched by
   address (only when no two overlap), an object's symbols by name, the base's dynamic relocations by slot.
2. `tools/gate_pool.py` computes the units in forked processes (`TLG_GATE_WORKERS`, default every core), and the parent
   enters each unit's answer in the serial order: results, report, claims, jump tables, bytes, cache entries, and what
   the unit printed. The row phase and the layout run the same function over one unit in a worker as the serial gate
   runs over all of them.

**What is incremental.** The row cache was already keyed by the function and not by the module: its key is the
function's own bytes and relocations, the base's bytes at its address, and what the base answers for every symbol the
relocations name. A landing that changes 440 units re-compares the rows whose bytes, relocations or resolutions
changed; the 50 minutes were the scans above, paid with every row a hit. One input was missing: a reference to a
destructor is resolved with the address its own field encodes, and that answer rests on the class's vtable row and
the table's functions. The key now holds the answer at each such site, so removing a vtable row makes a miss. The
layout keeps no cache: with the scans gone it costs 5 ms a row (about 80 s of one core for every row), and a complete
key would have to hold other functions' code, the literals and the rows' order as well. It is computed in full every
run, and so is the comparison of every segment with the base. `--full` ignores every cache; it used to read the
constructor walks other tools keep in `vptr-walk.pickle`, and no longer does. The constructor walks (1,387 in the
cache) are computed once each before the units, the longest first, when a change under `tools/` empties the cache.

**How identity is kept.** A unit can read three things an earlier unit wrote: the address of a row by its module
symbol, a guard's address, and the vtable of a library instantiation placed on demand. A worker starts every unit from
the state of the fork and returns what it read of these; the parent compares that with the state the serial run has at
that unit, and where it differs, or the unit has any layout error, throws the answer away and runs the serial code for
that unit. Nothing reads the image or the claims before every unit is laid. The data objects, the jump tables, the
header statics, the guards' overlaps, the local data proofs and the comparison of every segment with the base stay in
the parent, unchanged. No row is skipped or sampled, and a worker that dies fails the gate.

**How it is proven.** `g1932/gate_equal.py` runs `check_elf.run_gate` with one process and with many on the same inputs
and compares the exit status, the results and their order, every field of the layout's report, the SHA-256 of each
rebuilt segment and of `layout.json`, both output streams and the cache's tables and file names. It also compares a warm cache with a cold one, `--full` with both, the
tools as they were before the change, and a run in which chosen functions are read with one byte altered: exactly
those rows are computed, and exactly those fail. On random subsets of 300 rows with four processes every item is
equal, also with one unit in three forced through the parent's recomputation, and with rows whose symbols were
exchanged so that the gate fails (`g1932/runall-1.txt`, `runall2.txt`). The full tree's run on the
build host (20 threads, 15,499 rows, a tree in which 75 rows are unequal so that the failing path is the one compared;
`g1932/harness_reach.log`): the tools as they were 4,181 s (row phase 2,573 s, layout 1,601 s); the new code with one
process 3,382 s; with every core 393 s (172 s and 220 s); with a warm cache 269 s; `--full` 600 s; with chosen rows
altered 338 s. Between every pair of runs the exit status, the results and their order, every field of the layout's
report, the four files' SHA-256, the error stream and the cache are equal (118 comparisons). The one difference
reported, the output stream of the old tools against the new, is ninja's own progress: the old tools' run was the
first in its tree and printed 2,849 `IR` lines and the module's link line where the later runs print `ninja: no work
to do.`; with those lines taken out the two streams are the same file. Open: 86 units are still laid in the parent
(they read what an earlier unit wrote), and the layout at 220 s is far above the 80 s of one core estimated above.

**Not changed.** What is compared, the rows, the cache's keys and `config/`. The cache's keys hold the digest of
`tools/`, so the first gate after this change computes everything once, and `tools/base_elf.py` is an input of the
game module's edge, so ninja links the module once more.

## D135. The game region was built with debug information (2026-12-22)

**The question.** D30 gave the library line `-g` on the refused load folds of LLVM 3.3 and left the game line without
it: the game region had one such site, and 3.7.1's peephole counts `hasOneNonDBGUse` (PeepholeOptimizer.cpp:1097), so
that mark says nothing about the game. Tree c reported two drafts that become equal under `-g`, FUN_00f548a0 and
FUN_00e03530 (`c2174/STATE.txt`). Round 1942X asks whether the game line is a `-g` line.

**Where debug information reaches the bytes (3.7.1 with main's patches, `tools/cc/src/llvm-3.7.1.src/lib`).** Under
`-g` a named local or parameter becomes a `dbg.value` and, in the machine function, a DBG_VALUE instruction. Seven
places do not step over it, six in code generation and one in the loop vectoriser:

| | pass | what the DBG_VALUE does | mark in the bytes |
|---|---|---|---|
| 1 | CodeGen/MachineCopyPropagation.cpp, CopyPropagateBlock, the operand loop | its register counts as a read, so the copy leaves the list of copies that may be dead | a register copy nobody reads, before `ret` |
| 2 | CodeGen/BranchFolding.cpp:146, OptimizeImpDefsBlock (called at :216) | the block must begin with IMPLICIT_DEF; a DBG_VALUE in front ends the scan and the block is not emptied | a block that is one `jmp`, or a `jmp` to the next instruction |
| 3 | CodeGen/StackSlotColoring.cpp, RemoveDeadStores | the reload and the store back to the same slot must be neighbours | `mov r, [slot]; mov [slot], r` |
| 4 | Target/X86/X86ISelLowering.cpp:19894, EmitLoweredSelect | the second CMOV of a pair must be the next instruction | two selects lowered apart |
| 5 | CodeGen/OptimizePHIs.cpp:147, IsDeadPHICycle | `use_instructions` counts it, so an unused induction variable stays | a counter nobody reads |
| 6 | CodeGen/SelectionDAG/SelectionDAGBuilder.cpp:904, `++SDNodeOrder` | a dbg.value takes a source order number, so a block's last instruction no longer ties with the constants the next block's phis take (ScheduleDAGRRList.cpp:2443, 2518) | at a loop's entry the load selected before the zero: `xor ecx, ecx; mov rax, [p]` for `xor eax, eax; mov rcx, [p]` |
| 7 | Transforms/Vectorize/LoopVectorize.cpp:4817-4875, calculateRegisterUsage | an interval ends at the next instruction's number (:4834); when that is a dbg.value, which has no user, :4857 skips it before :4864 closes the interval, so the usage is higher | a lower interleave count of a vectorised loop |

Mechanism 1 is a known defect: LLVM bugs 50580 and 49446, fixed in 2021 by e90c6f559637 ("Fix differences in code gen
when compiling with -g", https://reviews.llvm.org/D104394). The function of mechanism 2 was removed upstream for
another reason (r284036, 2016-10-12, https://reviews.llvm.org/D25478): 4.0.0 has no OptimizeImpDefsBlock. Mechanism 6
was reported and fixed in 2017 ("Do not increment SDNodeOrder for debug intrinsics", https://reviews.llvm.org/D27261,
r292485); 4.0.0 (:940) still has it. The general report is https://llvm.org/bz37728.

The passes the round read and found careful (they skip DBG_VALUE or debug intrinsics): BranchFolding's tail merge and
empty block test (:345-400, :1136), TailDuplication (:269, :347, :614), PeepholeOptimizer (:1097), RegisterCoalescer,
LiveVariables, TwoAddressInstructionPass (:453 counts physical registers only), the machine schedulers,
RegisterScavenging, SimplifyCFG, JumpThreading (:262), InlineCost (:945), LoopRotation (:216). Two IR block size tests
do count debug intrinsics, LoopIdiomRecognize.cpp:294 and MergedLoadStoreMotion.cpp:362, 532. The list is a reading,
not a proof that nothing else reacts; the whole module below is the test.

**The marks traced to the pass.** The installed compiler's sources with a switch each that makes one pass blind to debug
values (`x1942/sw/`, `-tlg-dbgfix=<mask>`, a study build, never a candidate). Single units, text bytes:

| function | without `-g` | `-g` | `-g`, that pass blind | `-g`, the other passes blind | base |
|---|---|---|---|---|---|
| FUN_00f548a0 (1) | 344 | 352 | 344 | 352 | 352, every byte equal under `-g` |
| FUN_00e03530 (2) | 246 | 248 | 246 | 248 | 248, every byte equal under `-g` |
| FUN_008e1680's draft less one early return (2) | 553 | 555 | 553 | not run | the same `jmp; jmp` tail at 0x8e18a3 |
| FUN_00358220 (6) | counter eax, pointer rcx | counter ecx, pointer rax | as without `-g` | as with `-g` | ecx and rax at 0x358538 |
| FUN_00904990 (7) | 677, 16 records a pass | 533, 8 a pass | 677 | 533 | 533, 8 a pass (0x904ae0) |

FUN_00f548a0 (`t/f548g.txt`): both `return value` paths hold `XMM3 = COPY XMM0; DBG_VALUE XMM3 "value"; XMM0 = COPY
XMM3; RETQ`. The second copy goes as a nop; the first is dead, and the DBG_VALUE keeps it: the base's `vmovaps xmm3,
xmm0; ret` at 0xf5492a and 0xf5492f. FUN_00e03530 (`t/e03530g.txt`): `vector` and `rotation` are unwritten when the
loop is never entered; that way in is a block of IMPLICIT_DEFs, left as `jmp` to the next instruction at 0xe035cd.
FUN_008e1680 was predicted before it was compiled: a jump-only block with `-g`, none without; both held. FUN_00904990's
note (round 1846S) already named the interleave count as its one cause; with `-g` 125 of its 131 instructions are the
base's (`idiff.py`; r12 and r14 stay exchanged).

**The kind of debug information.** `-g`, `-g -fstandalone-debug` and `-gdwarf-2` give FUN_00e03530's mark.
`-gline-tables-only` gives none of the marks: FUN_00e03530, FUN_00f548a0, FUN_00358220 and FUN_00904990 compile to the
bytes they have without `-g`, and so do 940 functions of 472 sampled units. Line tables describe no variables, so there
is no debug value (CompilerInvocation.cpp:396-410). The setting is one that describes variables.

**Census of the base, independent of our source.** The game region (0x1a3e00 to 0x14c0000, 16,344 functions) against
the module without `-g` (16,127 functions) and with it. Scripts `x1942/{deadcp2,jmpjmp,jmpnext,prehdr}.py`, sites in
`x1942/t/`.

| mark | base | ours without `-g` | ours with `-g` |
|---|---|---|---|
| 1: a register copy nobody reads before `ret` | 14 in 7 functions | 0 | 4 in 2, both the base's |
| 2: `jmp` to the next instruction, less tail calls and the float parity shape | 1 (0xe035cd) | 0 | 2, the base's and one in a far draft (FUN_00963d70, 497 bytes of 681) |
| 2: a block that is one `jmp`, less the float parity shape | 3 | 0 | 2, in FUN_00db98e0 and FUN_00dbdc20 (below) |
| 6: `xor c, c; mov p, [rbp - x]` at a loop's entry, counter ecx and pointer rax | 9 | 0 | 5 |
| 6: the same, counter eax and pointer rcx | 0 | 5 | 0 |

The last two lines are the plainest: the base has the one form only, the module without `-g` the other only, the module
with `-g` the base's only. The base's nine are 0x2ddd44, 0x358538, 0x5a25c8, 0x5a299e, 0x5a2ce8, 0xaf8296, 0xb50d66,
0xe633a4 and 0xfb22e1. Ours are FUN_00358220 and the destructors of Object016b67f0 and Object016bddf0 (each compiled
twice, D1 and D2), the base's 0x358538, 0xb50d66 and 0xe633a4. None is in a row.

**A second mark of mechanism 6, weaker** (tree c's scan `c2180/r2180/pre.py`; here `x1942/leaimm.py`, `t/leaimm_*.txt`):
a frame address and a constant before a loop, `lea r, [slot]; mov r32, imm` or the reverse.

| | base | ours without `-g` | ours with `-g` |
|---|---|---|---|
| `lea` first | 20 in 11 functions, no row | 2 (one constructor, twice) | the same 2 |
| of these, the constant is the loop's counter | 5 (0x57b6bd, 0xdcf257, 0x11afbc4, 0x11c4182, 0x11c9d44) | 0 | 0 |
| constant first | 41, 16 in rows | 18, 16 in rows | the same 18 |

The base has both orders, so this mark does not separate the settings by itself, and `-g` moves none of our sites. All
16 rows with a site keep it under `-g`. Of the five counters two are written, FUN_011afaa0 and FUN_011c9c20, and
both need `-g` (below). In the fifteen others the constant is 0xdeadc0de, not a counter; our one
constructor has that form without `-g`, so they say nothing.

`tools/fingerprint.py --obj` gives the two modules the same figure on every line but the instruction total (1,909,667
without, 1,909,655 with): none of D30's or the generation's marks moves (`x1942/fp/`).

**The whole module both ways (origin/main 49a29d15, 9,597 units, tree x; every unit and the link stage built twice,
the second time with ` -g` on the three 3.7.1 lines of `config/flags.base.txt`).** 0 units fail, the stand-in log and
the one-definition list are the same.

- The unit stage: with the debug data stripped, 9,595 of 9,597 units' optimised IR is the same text; one differs in the
  order of its declarations only (leaf_00ca2f80.cpp), one in code (FUN_00904990, mechanism 7).
- The link stage: 14,527 functions a side; the code of one differs, FUN_00904990.
- The object: 16,064 functions common by name (63 a side differ in the number the link gives an array's destructor).
  The bytes differ in 20: 3 rows, 9 drafts, 8 without a name in the base's list. 11,960 rows keep every byte and every
  relocation's place.
- The nine drafts all move toward the base, none away (`gaincheck.py`, equal instructions of the aligned listings):

| draft | equal, without | with | of | mechanism |
|---|---|---|---|---|
| FUN_002bca80 | 147 | EQUAL | 156 | 6 |
| FUN_00358220 | 266 | EQUAL | 279 | 6 |
| FUN_00e03530 | 60 | EQUAL | 61 | 2 |
| FUN_00f548a0 | 70 | EQUAL | 72 | 1 |
| FUN_002d7a90 | 102 | 107 | 137 | 6 |
| FUN_00904990 | 104 | 120 | 128 | 7 |
| FUN_0075ec90 | 84 | 89 | 144 | 6 |
| FUN_00963d70 | 79 | 80 | 188 | 2 |
| FUN_00f6ebc0 | 57 | 59 | 72 | 1 |

  The notes of four of them, written rounds before this one, name exactly what `-g` cures as all that was left:
  FUN_00358220 (1741E, 1743E: the copy loop counts in ecx and keeps the block in rax), FUN_002bca80 (the loop's rsi and
  edi), FUN_00f548a0 (the dead copies), FUN_00904990 (1846S, the interleave count).

  The eight without a name are the two copies each of the destructors of Object016b4408, Object016b67f0 and
  Object016bddf0 (the base's FUN_00af7eb0, FUN_00b50cd0, FUN_00e63200: 28, 6 and 6 instructions nearer) and of
  ObjectRef0075eae0's constructor (inlined in FUN_0075ec90).
- The cause of each of the 20, by code-generating the `-g` module's own bitcode with one pass at a time blind to debug
  values (`masks.sh`, `t/class_g.txt`): mechanism 6 alone gives 13 back their control's bytes, mechanism 2 four,
  mechanism 1 two; the last, FUN_00904990, no code generation switch does (it is the vectoriser's, mechanism 7).
- `src/sce/`: 124 functions of 84 units, none changes a byte.

**The three rows lost, and why they are not evidence against `-g`.** Each was written to fit a compiler without debug
values, and in each the mark is the debug value of a local our text names. A form without that local is equal with `-g`
and without it (`mini.py`, the forms in `x1942/v/`):

| row | first difference under `-g` | mechanism | the form equal both ways |
|---|---|---|---|
| FUN_001b0680 (leaf_001b0680.cpp) | +0x8, `push r12` (the constant 2 of `slot = 2` selected after the compare, one more saved register) | 6 | the slot chosen by an inline function: `if (count < 2) return 0; if (name == tailSupport) return 2; return 0;` (`1b0680j.cpp`) |
| FUN_00db98e0 (leaf_00db98e0.cpp) | the `jbe` to 0xdb9997 goes to a `jmp` at 0xdb997f instead | 2 (`result`) | `if (!node)` returns the nil entry, then `return nextNode(table, node + 1, key);` (`db98e0b.cpp`) |
| FUN_00dbdc20 (leaf_00dbdc20.cpp) | the `je` to 0xdbdccc goes to a `jmp` at 0xdbdc8f instead | 2 (`i`) | `unsigned i = key->type & 0xf ? static_cast<int>(key->value.number) : 0;` (`dbdc20a.cpp`) |

  No second setting is needed. `-gline-tables-only` keeps the three rows as they are and gives none of the gains
  (`mini.py l` for three; FUN_00358220's unit compiles to its bytes without `-g`): it is the line without `-g`.

**The module as it would be installed** (`g2.sh`, `obj/g2.o`: `-g`, the three rows in the new forms, everything else as
main has it). Against the module without `-g`, 17 functions change bytes: the nine drafts and the eight without a name
above, and no row. All 11,963 rows that have a module symbol keep every byte and every relocation's place
(`count_base.py g2`; FUN_0042da30 has no symbol under its own name in either), and 11,942 of them equal the base with
the linker's fields masked, the same number as without `-g` (`eqctl.py g2`; the 21 others are shared
`__cxx_global_array_dtor` names, compared between our two modules only). The `.bss` order of the link's local names
moves, so many targets are written with another number; resolved to the variable each lands in, all 383,601 relocations
of the 16,047 unchanged functions reach the same symbol at the same offset (`tgt.py ctl g2`, `t/tgt_g2.txt`; the numbers
the link adds to a name are dropped, so for the array destructors this says the kind and not which one: the gate must).

The seven functions, out of that object by the gate's own comparison (`match_check.compare`, its targets and
`constant_reads`; `proof7.py g2`): FUN_002bca80 159/159, FUN_00358220 285/285, FUN_00e03530 63/63, FUN_00f548a0 72/72,
FUN_001b0680 122/122, FUN_00dbdc20 59/59, FUN_00db98e0 71/71, no wrong target and no wrong constant. The gate itself
(`tools/build.sh gate-all`, the layout and the data) was not run on it.

**Eight more drafts, written in tree c while this ran.** They are not in the module above. Each unit compiled alone
with its stand-ins (`mini.py`, copies in `x1942/v/c11/`), instructions equal by position:

| draft | without `-g` | with | mechanism |
|---|---|---|---|
| FUN_011afaa0, FUN_011c9c20 | 146 of 148 | EQUAL | 6: the base has `lea r12, [slot]; mov r13d, 1` before the loop (0x11afbc4), ours the reverse |
| FUN_00f6ebc0, FUN_00fbd880, FUN_01015f70, FUN_01215490, FUN_01227330, FUN_0124bbe0 | 23 of 72 (70 aligned) | EQUAL | 1: FUN_00f548a0's text in its six copies |

The first two were written with one difference left, and their note put it down to mechanism 6 before `-g` was tried.
`-gline-tables-only` leaves them at 146.

**What this does not show.** The witnesses are few. The seven dead copy functions are one source function in seven
units, so mark 1 rests on one function, though all seven are now equal; mark 2 rests on two, FUN_00e03530 (equal) and FUN_008e1680 (the site only).
FUN_004422b0's 0x446e62 fits (cl and dl are unwritten there and read at 0x446e82 and 0x446e8b) but is not written, and
a small model of it (`t/m4422.cpp`) gave no such block either way, so it is a reading, not a witness. Mark 6
rests on FUN_00358220, FUN_002bca80 and the nine census sites, which are one inlined loop in seven functions (an array's
elements copied after its count is set), mark 7 on FUN_00904990. The four belong to four passes
that share nothing but the debug value. The census of mark 6 is cut to pointers reloaded from the frame, a cut made after
the first count: over every pointer the zero stands first at 174 base sites (12 with the counter in the lower register),
43 of ours without `-g` (11) and 43 with it (6), where other causes mix in. Not counted: FUN_002266a0's jump-only block 0x2270ef
(its register is already written there, so it is no IMPLICIT_DEF block; what holds it is not settled, a model,
`t/m2266.cpp`, has no such block either way); the three of
FUN_00ec18b0 and the `jmp` to the next instruction of FUN_00ede120 (the float parity shape `jne; jnp; jmp`, ours without
`-g` too); the two tail calls to the next function (0x2e367b, 0xa118fb); the 73 copies overwritten before a read (the
pass never deletes those); and the 69 reload and store back pairs in 52 functions (mark 3): the ten of those functions
that have a definition in the tree compile to the same bytes singly with and without `-g`, so the pairs have another
cause. The library, built with `-g` by 3.3 (D30), has none of marks 1 and 2 in 3,353 functions, so their rarity says
nothing against `-g`. Which `-g` option the developers passed is open between those that describe variables. The
sound prefix `src/game/sndx/` and `src/sce/` have no witness of their own.

**The decision.** The game line carries `-g`, as the library line does
since D30: the region was built with debug information that describes variables. Exact change, `config/flags.base.txt`:

- the line that begins `src/game/ cxx=3.7.1-src` (line 209): append ` -g` after `-Isrc/include`;
- the line that begins `src/game/sndx/ cxx=3.7.1-src` (line 210): the same, since its units are part of the same module
  and the module was measured so (its 258 functions do not change singly);
- the line `src/sce/` (line 211): no byte says either way (0 of 124 functions change). It was measured with `-g` too;
  leaving it as it is claims nothing. It is left.
- the comment on `src/game/` (line 31 on): one sentence, "-g since D135: the region was built with debug information,
  which four of 3.7.1's passes read as code (a dead copy, an emptied block, the source order, the interleave count)."

With it, in one commit: the three rows' forms above, and the rows gained: four in main's
sources (lines in `x1942/t/newrows.txt`), eight more with tree c's units. The source and flag edits are
`x1942/install.patch` (`git apply --check` passes at 49a29d15). No compiler change, no patch.

**Costs.** `module.lto.bc` 91 MB for 25, `module.o` 112 MB for 24, the game's build directory 1.4 GB for 0.6. One latent
point in `tools/game_module.py:427` (untaken_uses): it reads every textual IR line that names the variable, and a unit
that defines an untaken variable would name it on a `!DIGlobalVariable` line; none does today (the four are only
declared), so nothing is refused now; the mirror ran with `and not line.startswith("!")` added there.

**Trigger to revisit.** A row no native form of which is equal under `-g` and which is equal without it; or a base site
of mechanism 6 with the form that only a line without debug values gives.

## D139. A static's guard is placed through a longer straight run to its call (2026-12-22)

**The question.** The landing's gate of 2026-12-22 refused thirteen new rows (the seven `recordOf` users from
0xf68e60, the four `valueOf` users from 0x1224ff0, FUN_013e8e90 and FUN_0147f270) with "its address is taken by
something other than `lea rdi` before a call of __cxa_guard_acquire, __cxa_guard_release, __cxa_guard_abort". Each is
equal to the base instruction by instruction.

**What the base holds.** Ordinary guarded statics: the byte test, the acquire, the initialiser, the release. The
refused reference is the release's own `lea rdi, [guard]`: the scheduler raised it above the initialiser's stores, so
it stands 11 instructions before its call at 0xf68efa and 16 at 0x13e8f10, with rdi not written and no branch between.
`static_guard` in `tools/layout_link.py` followed a `lea rdi` for 8 instructions and 64 bytes only.

**The decision.** The run followed from the `lea rdi` is 32 instructions and 256 bytes, and it now ends at any jump
as well as at `ret`, a write of rdi or the call itself. What is proven is unchanged: rdi holds the guard's address,
unwritten, in a straight line, at a call of one of the three guard functions. The check is longer and, by ending at
every jump, stricter along its way.

**Measured.** Round 2198F (`scratch-archive/f2198/r2198`): of the 57 guard references of those units the tool placed
38 and refused 19; with the change it places all 57, one address per guard. The gate over the whole tree is the proof
of no change elsewhere.

**Trigger to revisit.** A guard reference whose `lea rdi` and call are separated by a branch.

## D140. A lookup table's extent is read from the function that indexes it (2026-12-22)
`rodata_table_access` in `tools/layout_link.py` gave a table reached by `lea` the bytes up to the next object the
unit's symbols name. Where the table is the last object before an aligned one, that extent took in the section's
padding, and the placement compared padding of ours with the base's next object.

**The decision.** The table's size is read from the function's own instructions: the index check before the `lea`
(`cmp index, last; ja`) and the read at `[table + index*scale]` give `(last + 1) * scale` bytes. The extent is
shortened to that size only when what it drops is less than 16 bytes, all zero, and ends on a 16-byte boundary, that
is, only padding. Where the check or the read is not found in the straight code around the `lea`, nothing changes.

**Measured.** Round 2200F (`scratch-archive/f2200/r2200/tool_proposal`): of 176 tables the rule shortens 4; the other
172 keep their extent. FUN_00a2f370 is placed by it. The gate over the whole tree is the proof of no change elsewhere.

**Trigger to revisit.** A table indexed with a check the rule does not read (a signed compare, a mask).

## D141. A compiler-named local is reached through own objects the module no longer holds (2026-12-22)
`compiler_local_aliases` in `tools/match_check.py` names a unit's compiler-named locals by what each reaches among the
unit's own objects. A constant folded into its readers, or a static function the link took in line, has no symbol
left in the module object, so a local that reached its anchor only through one had no anchor and no name.

**The decision.** The closure passes through an own object or function the module object no longer defines, and what
counts as reached is what the module object still holds. Nothing else in the naming changes.

**Measured.** Round 2200F (same directory): over 815 units, 485 aliases are the same and 1 is new; none changes.
FUN_0131e4d0 is named by it. The gate over the whole tree is the proof of no change elsewhere.

**Trigger to revisit.** Two locals of one unit that reach the same kept set.

## D142. A guard's static may be one the link stage split into pieces (2026-12-22)
The guard check in `tools/layout_link.py` asked the module object for the guarded static by its whole name. Where
GlobalOpt splits a function-local static into its fields (`<static>.<i>`), no whole symbol is left and the check
refused the guard.

**The decision.** Where the module object defines no whole static but defines its pieces (`match_check.SPLIT_PIECE`),
the static's extent for the guard's overlap test is the sum of the pieces' sizes. Each reference to a piece is still
proven at its own address by `match_check.split_statics`; nothing about a whole static changes.

**Measured.** Round 2202F (`scratch-archive/f2202/r2202/tool_proposal`): over a module object of 1,433 guards, 1,405
statics are whole, 28 split, none neither. FUN_008eba90 (static at 0x581f778, three pieces) is placed by it. The gate
over the whole tree is the proof of no change elsewhere.

**Trigger to revisit.** A split static whose pieces do not lie in one run in the base.


## D143. A compiler-named local is also proven through an external object its unit defines (2026-12-22)
`compiler_local_aliases` in `tools/match_check.py` proved a unit's `__cxx_global_array_dtor` by the unit's own
internal objects it reaches. An array another file reads is external (`Name D_581a250[]`, read by FUN_007f2e90; the
table of heaps `D_5943280`), so its destroy helper reached nothing the check counted and had no name.

**The decision.** A unit's own names may include the external objects (`D_<hex>`) it defines with plain external
linkage: a link allows one strong definition of an external name, so it is that unit's alone, as an internal name no
other file defines is. Its external functions stay out (the link may reach one by another of its names, a
destructor's D2 for its D1). The proof runs on the internal names first, as before; only a name that stays unproven
is tried again with the external objects added, so a proof that held before holds on the same terms. Two earlier
forms were refused by the gate: every external definition, and external objects in one pass, each lost FUN_01323040's
file initializer (its object `D_5adac98` is external, and the one-pass form took the initializer off the path that
names it by the file's name).

**Measured.** Landing 1940: FUN_00805940 (an established row whose array became external when its second reader was
written) and FUN_00ca23f0 had no proven name; with the change both are named. The gate over the whole tree is the
proof of no change elsewhere.

**Trigger to revisit.** A unit with two compiler-named helpers that reach the same external object.

## D144. A library constant the game loads through a rewritten GOT load is the library's (2026-12-22)
`tools/module_boundary.py` rule 5 gives the library every object the code reaches through a GOT slot: an object one
module declares and the other defines. It looked for the slot. Three read-only constants (0x14b4360, 0x14b4380,
0x14b4390: 16 bytes each) have none, and the map gave them to the game, so a game function that reads one was
compiled with the constant as the module's own and loaded it as the operand (`vmovaps xmm, [rip+x]`), where the base
has `lea reg, [rip+x]` and a load through `[reg]`.

**The reading.** That pair is a GOT load the linker rewrote: with the object in the same image the linker turns
`mov reg, [rip+slot]` into `lea reg, [rip+object]`, and drops the slot when every load of it was rewritten. An object
of the module's own never has the pair: its address is the operand of the load itself.

**The decision.** A read-only object that both the library and the game reference, whose every game site is a `lea`
and one at least is next read through its bare register, is carved out as `lib` like a slot's target. A string both
use has the `lea` alone (its address passed on) and stays the game's. `config/modules.base.txt` is regenerated by the
tool, never edited.

**Measured.** The three objects: 31 of 31, 9 of 10 and 31 of 31 game sites read so (first 0xe9b8a3, 0xe9b22d,
0xe9b89c), against 248, 203 and 241 library sites (tree e, round 2208E). The map differs by three 16-byte `lib` runs
and nothing else; `--self-test` and `--local` pass on the changed tool. FUN_00eb3aa0 (446 bytes) is equal with the
map and is this landing's row for it; 24 game functions read the three. The gate over the whole tree is the proof of
no change elsewhere.

## D145. A static's guard address kept in a register across a loop is placed too (2026-12-22)

**The question.** The constructor of SpellSystemTask (`_ZN14Object016b2298C1ERK4Name`, 0xa5d530, 3,357 bytes) is equal
to the base instruction by instruction in a module of its units (tree e, round 2220E), and the gate's relocation
step refuses its two guard references at 0xa5df85 and 0xa5e06f with "its address is taken by something other than
`lea rdi` before a call of __cxa_guard_acquire, __cxa_guard_release, __cxa_guard_abort".

**What the base holds.** A guarded static reached in a loop. The loop-invariant address of the guard is formed once
before each loop in a register calls preserve (`lea r14, [rip + guard]` at 0xa5df82 and at 0xa5e06c) and handed over
inside it (`mov rdi, r14` at 0xa5e08a before the acquire at 0xa5e08d, and again at 0xa5e096). It is the compiler's
own hoist of the `lea rdi` D139 describes; no source form writes it or removes it, and a text changed to give
`lea rdi` at each call would be steering.

**The decision.** `static_guard` in `tools/layout_link.py` keeps its rule, and where it fails tries a second proof
(`hoisted_guard`) on the base's own bytes: the instruction at the site is `lea <reg>, [rip + guard]` with rbx or r12
to r15, ours and the base's alike; the stretch the register holds the address in runs from the lea to the next
instruction, in address order, that writes the register in any width (another lea of the same address is not such a
write); no jump of the function enters that stretch from outside it; the function's only indirect jumps are tail
calls, each with the epilogue's pop of the register in the straight run before it; and inside the stretch at least
one `mov rdi, <reg>` stands in D139's straight run (no jump, rdi unwritten) before a call of one of the three guard
functions. The rest of the guard's proof is unchanged: the one-byte test of the guard, the address in the game's
zero-initialised .bss, one address per guard and one guard per address. What is proven is the same as before: the
value the relocation places is the argument of a guard routine.

**Measured.** On the base (supervisor, 2026-12-22): both sites are accepted and give 0x5834448; the same site with
one byte of the lea's head changed is refused; of the 1,180 rip-relative leas into those five registers in the 600
functions from the table's index 9000 (0x9f7cc9 onward), the two sites are the only ones accepted (770 and more are
refused for no hand-over to a guard routine, the others for a stretch entered from outside). The rule is reached
only after the old rule has refused, so no reference placed before is placed differently; the gate over the whole
tree is the proof of no change elsewhere.

**Trigger to revisit.** A guard address kept in a register that is saved to the stack and reloaded, or handed over
through a second register.

## D146. After allocation the reload of a compare-exchange's spilled operand is taken last: lockreload-02, a local rule (2026-12-22)

**The question.** D122 (lockreload-01) puts a lock's spill reload at its use, below the lock's own inputs. In the base it also stands below a node the lock does not wait for: `mov r14d, 1`, the NEXT lock's value, above
`mov rdx, [rbp-0x80]; lock cmpxchg [rdx], ecx` (0x13afbf0 in FUN_013af8f0, 0x13b01b0 in FUN_013afea0), and the same at 0x1334184 in FUN_01333b70. This build takes the reload first. With the order right the three functions are equal.

**The mechanism (LLVM 3.7.1).** The post-RA list scheduler takes the highest available node (`latency_sort`, lib/CodeGen/LatencyPriorityQueue.cpp:23). D122 gave the reload its lock's height, 8 in FUN_013af8f0's block; the next lock's constant has height 4
(`b2150/r2150/pra.txt` 14960-15100). No latency on the reload's own edge puts it below 4, so this is the queue's order and not an edge's.

**What the base shows (`x1930/a1.py`, `a2.py`; the first re-run in round 1978X with the same count).** 1,470 locks of the game region are fed by a frame reload. At a compare-exchange whose reload has no other reader, 118 nodes the lock does not wait for stand above the
reload (94 register-only, 20 rip loads, 4 frame loads) and 1 between it and the lock (0xed7a17, a named local's load: D122). For `lock inc` it is 404 above and 23 between: the rule names LCMPXCHG only.

**The decision.** `tools/patches/llvm-3.7.1-lockreload-02-cmpxchg-reload-taken-last.patch`: in `latency_sort`, after the locked decrement's test, a load of one memory operand whose every data successor is an LCMPXCHG at latency 0 (the edge only lockreload-01 makes)
loses to every other available node. No public release has it: a local rule.

**Alone over the module (round 1980X, code generation over the linked module of 634d92805, `x1980/log/one.out`).** 9 functions change, 0 of 12,812 rows lost, 4 newly equal: FUN_00206580, FUN_00c2a2e0, FUN_00c51ca0, FUN_00cf0e60. All four are this rule's.

**Candidates (round 1930X, module of 2e695072).** ld1, the rule: 3 functions change, 0 rows. ld3, the reload into any locked instruction: 4, 0 rows; not clean in the census. ld1 taken.

**Source forms excluded.** The reload is the allocator's and the constant is the next lock's operand: no statement orders the two. FUN_01333b70 is 373 of 375 with this order the only difference (`s2200/r2200/main_patch/never.tsv`, its row for the function: "one order at 0x1334184, the post-RA queue").
That is a reading and a residual, not a list of refuted compiles: no worker's file holds one for this order.

**Trigger to revisit.** A written base function with a node the lock does not wait for between such a reload and its compare-exchange.

## D147. A frame store of a value the region does not define waits a cycle for a locked increment or a 32-bit exchange-and-add below it: frmstore-04, a local rule (2026-12-23)

**The question.** D111 and D119 (frmstore-01, -02) give a frame store's order edge into an LCMPXCHG one cycle when the stored value is free or lives through the region. Two orders are left. At 0xeabddb (FUN_00eabda0) the base stores a record pointer the region has just LOADED before the exchange's
`xor eax, eax`. And before `mov r, -1; lock xadd [mem], r` it stores a spill ahead of the constant (0x619610 in FUN_00618dc0, 0xaa934e in FUN_00aa91f0, where it is the whole difference). This build puts the constant first in all three.

**The mechanism (LLVM 3.7.1).** One edge for both: the Barrier edge from a store to the barrier chain below it, `BarrierChain->addPred(SDep(SU, SDep::Barrier))`, lib/CodeGen/ScheduleDAGInstrs.cpp:937, latency 0. The lock's constant has a data edge of 1, so it stands one higher and is taken first. At `TrueMemOrderLatency`
(1, :869) the two tie and the lower NodeNum, the store, goes first. FUN_00618dc0's region: heights 5 and 4 (tree c, `c2248/r2248/log/p15.pra.txt` 22460-22560). The guard's store is not reached: it is volatile, a barrier itself (:870-889).

**frmstore-04, what the base shows.** Every frame store of a region above a `lock inc` or `lock xadd` against the lock's ready register-only inputs (`x1932/q2/cx.py`, re-run in round 1978X), sites with the store before / after the input:

| the stored value | xadd | inc |
|---|---|---|
| an immediate | 4 / 2 | 13 / 1 |
| a register the region does not define above the store | 28 / 8 | 137 / 2 |
| a register the region defines | 0 / 4 | 0 / 163 |

The 8 are one shape (`mov rax, -1; mov [slot], r14; lea r14, [rdi+8]; lock xadd [rdi+8], rax`) with two marks: the xadd is of 64 bits, and the stored register is redefined before the lock. Round 1980X told the two apart on the `lock inc` sites (`x1980/cx80.py`): there the register is redefined before the lock at 21 sites with the store first and 1 with it after
(0xa4604f, an input with a longer path of its own), and at 7 of the 21 the redefining instruction is one this lock does not wait for (0x2dec0f, 0x33545e, 0x86d761, 0x86d933, 0xa1ce1d, 0xbd0ac1, 0xd442c4). So the redefinition is no condition of the `lock inc`; the condition is: **no instruction of the region above the store defines the stored register, and an xadd is not of 64 bits.** Round 1978X put the sites to the 81 stores whose next lock is an xadd,
one by one (`x1978/t/table78.md`; 44 store first, 37 input first):

| the store | base order | sites |
|---|---|---|
| incoming value, no redefinition | store first | 36 |
| the constant itself redefines the stored register (`mov [f], rax; mov eax, 1; lock xadd [m], rax`) | store first, forced at any latency | 6 (0xd6b9bb, 0xe9efed, 0x12ffc73, 0x130c6b1; 0x1be370, 0x1bec66 below a `lock inc`) |
| below a `lock inc`, chained above one of those by its object | store first, forced (inferred: both slots are members of the object at rbp-0x1040) | 2 (0x1be36a, 0x1bec60) |
| redefined by another instruction before the lock | input first | 8, all 64-bit |
| the value defined by the region | input first | 7 |
| the stack guard's store | input first | 2 |
| behind the chained store of a loaded value of the same object | input first (inferred: the order chain of one object) | 2 (0xe9ffea, 0xea083c) |
| below a Name's raise (`lock inc`), the constant above the raise | input first | 18 |

**No site is left out.** Two readings of the draft of round 1976X are withdrawn. "No store-first site redefines its register" is false (the six above; they are forced and decide nothing). "The first lock of the region" is not a condition of the base: the 18 sites below a raise all store an index read again later, and latency 1 does not move
the written ones (the row FUN_00e7cc70, FUN_001b11d0, FUN_008e68d0: compiled). Whether the store KILLS the register is not a condition either: 0x3e1ce8 stores a pointer the next instruction reads.
On the 81 xadd sites the width and the redefinition predict the same. They differ on `lock inc` sites with a redefinition only: the 21 above, and in the module one draft, `Object016c1558::slot5` (FUN_010e9860), where the width rule gives the base's order (0x10ea04a: the store, `lea`, `shl`, `lock inc`) and the redefinition does not.
A third form, the redefinition asked of the xadd alone, cannot be told from the width by any site of the base or the module.

**The decision.** `tools/patches/llvm-3.7.1-frmstore-04-incoming-frame-store-before-locked-inc-xadd.patch`: the edge into a LOCK_INC, or an LXADD of 32 bits or less, takes one cycle when the store does not load, is addressed off the frame or the stack pointer and stores an immediate or one register that nothing of the region above the store defines. NOT changed: LOCK_DEC, LXADD64, heap, global and volatile stores, every other
edge, the queue. No public release has it as it stands (r259673, 3.9.1 / 4.0.0, gives the latency to every store before a barrier that may load, D111's t1 family): a local rule.

**Held: frmstore-03 (a value the region LOADED, above a compare-exchange).** Alone over the module it changes no function (0 of 16,623), and with the two others none. Its one witness is FUN_00eabda0, whose text is not in main: EQUAL in a mini with it, unequal without. It is to be installed with that text or not at all. What the base shows (`x1930/a3.py`, 504 frame stores in compare-exchange regions): a loaded value that lives out stands before the exchange's constant at 0xeabddb and 0xa0b334, where both become available together. In the 26 cases of the other order the constant is free before the load's five cycles are
over (0xeabf93, 0xeb0325, 0xeb2b2c, 0xbe2111, 0x1333bb0), which latency 1 leaves as it is. A `lea`-defined value stays after (0xf00e10, in the rowed FUN_00f00e10): loads only.

**Candidates.** Compared over the module of 634d92805 (control 12,812 of 12,812 rows equal), on top of lockreload-02:

| | the store's edge takes one cycle when | changed besides | rows lost | the drafts' sites |
|---|---|---|---|---|
| lx1 (round 1976X, module of 89cca17a4) | above an LXADD, the stored value is free (killed) | 2 | 0 | FUN_00aa91f0 EQUAL; `Object016bd3b0::readBack` takes the order the 8 sites refuse |
| lx7 | lx1 and the register not redefined before the lock | 1 | 0 | FUN_00aa91f0 EQUAL |
| in33 (round 1978X) | above an LXADD or a LOCK_INC, the region does not define the stored register before the lock, killed or not | 6 | 0 | FUN_00aa91f0 EQUAL; and the base's order at 0x52bee4 and 0x52c1f4 (FUN_0052bd30, `Object016ab238::slot15`), 0x2e24d0 (FUN_002e24a0), 0x8e1737 (FUN_008e1680), 0x883050 (FUN_00882f30) and 0x3e1ce8 (FUN_003e1b40), which lx7 leaves |
| **wid, taken** (round 1980X) | above a LOCK_INC or an LXADD but LXADD64, the region does not define the stored register above the store | 7 | 0 | in33's, and `Object016c1558::slot5` |

wid is wider than lx7 and is taken because the base shows it: five written drafts hold sites that lx7 misses, every site named takes the base's order for the store and the lock's input (disassembly read on both sides), and no row moves. readBack is unchanged by it, and says nothing either way: its own base function,
FUN_00df3010, has no frame store in that run (0xdf309f: `mov rax, -1; lea rbx, [rsi+8]; lock xadd`); the spill is our draft's.

**Source forms excluded.** The stores are the allocator's spills: no statement names them. FUN_00aa91f0 took six compiles of source forms with this one instruction left (round 2152E, the function's note in `leaf_00aa91f0.cpp`). For FUN_00618dc0 the two forms in `c2248/r2248/main_patch/never.tsv` ("saveVolumes static alone", "null test round FUN_00cbc2d0") were
refuted on paper and by call sites, NOT compiled.

**What it leaves.** The immediate store at 0x1335511 (an equal store of its region stands before the input), 0x8dd3b3 and 0xa4604f (the input has a longer path of its own).

**Trigger to revisit.** A written base function with a frame store of an incoming value above a locked increment or exchange-and-add that stands after the lock's constant.

## The measurement of D146 and D147 (one compiler, the two patches together)
**The files and their order.** `llvm-3.7.1-frmstore-04-incoming-frame-store-before-locked-inc-xadd.patch` and `llvm-3.7.1-lockreload-02-cmpxchg-reload-taken-last.patch`, in `x1980/patches_final/`. In the glob's order (after the host patch) every patch that touches lib/CodeGen/ScheduleDAGInstrs.cpp or LatencyPriorityQueue.cpp was applied to the tarball's two files (`x1980/log/fin.out`): no reject.

**The compiler.** The installed line's objects (x1920's build34) and those two files, relinked (`x1980/cc/clang-fin`). A full build of the tarballs with the two patches was NOT made; round 1978X's full build had the three files.

**The module (round 1980X, code generation over the linked bitcode of 634d92805).** Control, the installed compiler: 12,812 game rows, 12,812 equal. The candidate: **0 lost**; of 16,623 functions 16 change; 5 newly equal: FUN_00aa91f0 (frmstore-04), FUN_00206580, FUN_00c2a2e0, FUN_00c51ca0, FUN_00cf0e60 (lockreload-02).
With patch 33 (FUN_01333b70) and tree c's draft of FUN_00618dc0 in the module: both EQUAL (1,884 and 7,077 bytes). In minis FUN_013af8f0 and FUN_013afea0 EQUAL. The 84 src/sce units are byte-identical under the installed and the candidate compiler. The libraries (LLVM 3.3) do not take the patches.

**The gate's relocation step** (`layout_link.apply_relocs`, tree x at 563c3322d, over round 1978X's objects, whose code for these seven functions is the same): FUN_00206580, FUN_00aa91f0, FUN_00c2a2e0, FUN_00c51ca0, FUN_00cf0e60, FUN_01333b70, FUN_00618dc0: bytes, targets and constants IDENTICAL to the base, 0 errors. The gate itself was not run.

## D148. The graphics library's own files are built without optimisation: the prefix `src/game/anzu/external/ps4/src/gnmx/` at -O0; its functions the base holds at no address are made local by a list; the untaken proof reads a store of any width (2026-12-23)

**Question.** `JsDeviceContext::JsDeviceContext()` (FUN_0130c660, 2,566 B) holds the graphics context's set-up in line, and its bytes, with those of the library's functions behind it (from 0x1329f80), are not what the game line's -O2 gives for any text tried: the constructor came to 2,703 B at -O2 (58 of 437 instructions).

**Evidence.** The executable names the library's file: `D:\trico\engine\anzu\external\ps4\src\gnmx\gfxcontext.cpp` (0x15cf172, used at 0xb97c70); the unit's path is that one. Three marks in the bytes belong to an unoptimised unit that the link then optimised, and to nothing else (study rounds 1980X, tree f rounds 2252F to 2258F): a `min` or `max` reference's slot chosen by `cmov` and loaded twice (8 sites in 4 functions, FUN_0130d070, 01302bb0, 01329f80, 0132a300; none elsewhere from 0x1a3e00 to 0x14b0000); loops tested in their header alone; and no tail jump in the stretch (0 in 42 functions, where the game region has 3,667). Only -O0 gives the marks (FUN_0132a300: 267 B at -O0, 211 at -O1 and -O2). The population is not one address range: by the marks the unoptimised functions are 0x1329f80..0x132e32b, 0x132f390..0x132f4ec and 0x132fee0..0x133013d, and FUN_0132e330, 0132eb10, 0132f4f0, 0132f5c0 between them are optimised (vectorised copies, a rotated loop, the cursor read once in each arm, which an unoptimised unit cannot give: the link's InstCombine widens both loads and the late SimplifyCFG hoists the pair), as are FUN_01329890 and 013299d0 before it (tail jumps). Those stay in units outside the prefix. Why the two populations interleave by address is not explained.

**Witnesses.** Nine functions equal at -O0 with plain text: FUN_0130c660 (437/437, the library's code in line), 0132a300, 0132b850, 0132bad0, 0132bd70, 0132bee0, 0132fee0, 01330010, 0132a410. FUN_0132b850 and 0132bad0 had been reached at -O2 only through a reference template and a counted loop, which were steers and are gone. FUN_0132bd70 and 0132bee0 are equal at both levels and prove nothing. No function needed a steer at -O0. Still open at -O0, each a few bytes away: FUN_01329f80, 0132b6d0, 0132b780, 0132f390, the setters 0x132a670..0x132b310.

**Decision.** (A) `config/flags.base.txt` gains the prefix line, the game line's flags with -O0 for -O2. (B) `tools/game_module.py` step 3a (`inlined_local`): a function of our units listed in `config/inlined.base.txt` is made local in the module, as the finished link, which exports none, could; the tool refuses a row the base holds at an address, one not defined exactly once, a variadic one, one nothing calls, and one used other than by a direct call. The list is nine symbols of the context's set-up, all in line in FUN_0130c660. It is a list and not a rule: the module holds some two thousand external definitions with no address, and making them all local is not shown. (C) `D_5adaaa8 untaken` in `config/local_data.base.txt`, with `tools/module_boundary.py`'s property 2 widened: the kept load may stand across a store of a general register of any width, or of a byte, through a pointer in registers other than the loaded one that hold no frame address. The game line has -fno-strict-aliasing, so no width of store is told apart from the variable. D_5adaaa8: 42 kept loads, 0 contradictions, three witnesses (FUN_0130c660, 01322590, 0130af40). The widened proof accepts 15 of 1,178 variables where the old one accepted five; only a row of the config makes a variable local, and this adds one. What it can miss is in the tool's text: a pointer the optimiser knows not to be the variable's (a block just allocated).

**Measured.** Tree f's control at the commit 118 of 118 equal, patched 123 of 123, the relocation step identical on all; the gate over the whole module is this landing's.

**Addendum (2026-12-23, round 2296F): FUN_0132eb10 is unoptimised.** The Evidence above lists FUN_0132eb10 among the optimised functions on its vectorised copy. That mark is refuted: the copy of 48 words (0x132ec73) is the packet writer `CommandBuffer01496a80::writeDataL2`, which the base holds at no address (its body stands here and at 0x132e876 in FUN_0132e330, both with the count 0x30); made local (`config/inlined.base.txt`), the count reaches its body before inlining and the link's IPSCCP proves the loop's back edge dead, which leaves the one-trip vector form in an unoptimised unit. The function's own mark is `test byte [+0xe55c], 1` on a bool, and at -O0 with plain text it is equal (961 B, 232 of 232). Its unit moved into the prefix. A vectorised copy is therefore no sign of an optimised unit here; FUN_0132e330 (the rotated search at 0x132e480), FUN_0132f4f0 and FUN_0132f5c0 are to be read again on their other marks before either population claims them.

## D149. A frame store of a value the region LOADED waits a cycle for a compare-exchange below it: frmstore-03, a local rule; the same above a locked increment, frmstore-05, is held (2026-12-23)

**The question.** D147 held frmstore-03 until its one witness has its text. At 0xeabddb (FUN_00eabda0) the base stores a record pointer the region has just loaded (`mov [rbp-0x98], rcx`) above the exchange's `xor eax, eax`; this build takes the `xor` first. FUN_0052bd30 (`Object016ab238::slot15`, 0x52bf1b and 0x52c22b) has the same order above a `lock inc`.

**The mechanism (LLVM 3.7.1).** A locked instruction reads memory, so a store above it is the store-then-load case for which buildSchedGraph's own comment allows a cycle (`TrueMemOrderLatency`, lib/CodeGen/ScheduleDAGInstrs.cpp:869). The Barrier edge from a store to the chain below it (:937) is made without it, at latency 0. With the cycle the store ties with the lock's input and the lower node number, the store, goes first. Upstream gave the cycle to every such store in r259673 (3.9.1 / 4.0.0). **Which stores take it is a census fit and not a mechanism:** the wide form loses rows (D111's t1), so D111, D119, D147 and this rule name the frame stores the base shows, by where the stored value comes from.

**What the base shows.** Above a compare-exchange (`x1930/a3.py`): store first at 0xeabddb and 0xa0b334, where the store and the constant become available together; the 26 sites of the other order have a constant that is free before the load has ended, which a cycle leaves as it is. A `lea`-defined value stays after (0xf00e10, in the row FUN_00f00e10): loads only. Above a `lock inc` whose own input is loaded too (`x1982/ld82.py`): the two loads side by side, 74 sites, 74 store first; the input's load two or more earlier, 1 site, input first (0xa4a208).

**The decision.** `llvm-3.7.1-frmstore-03-loaded-frame-store-before-cmpxchg.patch` (round 1930X's, unchanged), with the text of FUN_00eabda0 (`00eabda0_text.patch`), its row.

**Held: frmstore-05 (the same above a LOCK_INC).** The base's 74 sites are all in functions without a row, and the patch makes no function equal. Over the module of e023cbf32, with frmstore-03: 0 rows lost, 5 of 16,642 functions change (FUN_00a04750, FUN_00b5d170 and FUN_00ccabc0 toward the base; `Object016ab238::slot15` and `Object016c7c78::update` have no name in the comparison), none newly equal. It serves FUN_0052bd30's two sites, which has other differences left (0x52bed9/0x52bee0, 0x52bf41). By D147's own ruling on frmstore-03 it is installed with its first row and not before: `x1984/patches_held/`.

**Measured.** See "The measurement of D149 to D151". FUN_00eabda0 in a mini with its text over main's headers: EQUAL (414 bytes) with frmstore-03, unequal without it (rounds 1982X, 1984X). frmstore-03 alone over the module of 634d92805: 0 of 16,623 functions change.

**Source forms excluded.** The stores at 0xeabddb, 0x52bf1b and 0x52c22b are the allocator's spills: no statement names them.

**Trigger to revisit.** A written base function with a frame store of a loaded value that stands after a compare-exchange's constant which became free together with it; the first row that needs frmstore-05.

## D150. A compare-exchange or a 32-bit exchange-and-add is a predecessor of the region's exit at its full latency: lockexit-01, a local rule (2026-12-23)

**The question.** Where a block ends in a lock and the stack guard's address is loaded for a later block, the base takes the load last: `xor ecx, ecx; mov eax, 1; mov r15, [rip+slot]; lock cmpxchg [r14], ecx` (0x21536d, FUN_002150c0, 334 of 337 with this the only difference; round 2260B); before a `lock xadd` at 0x846a61 (FUN_008465b0), the load D111 left open, and at 0xab2669 (FUN_00ab2190, 315 of 318; round 2262C). This build takes the load first in all three.

**The mechanism (LLVM 3.7.1).** A region that falls through or ends at a conditional jump takes the successors' live-ins as uses of its exit (addSchedBarrierDeps, lib/CodeGen/ScheduleDAGInstrs.cpp); what defines them has an edge to the exit of its full latency. The guard's load has one: height 5. The lock has not: the exchange gets buildSchedGraph's live-out edge, its latency less one (height 3, its constants 4), an exchange-and-add whose value is read gets none (height 4, its constant 5). Give both the full edge, and
- beside the exchange the constants stand at 5, a tie with the load, and the node number puts the allocator's load last;
- beside the exchange-and-add the heights stay 5 and 5, but the exit now has two unscheduled predecessors. Without the lock the guard's load was the only one, so it counted as solely blocking a node (LatencyPriorityQueue.cpp, latency_sort's second key) and went first. Now the node number decides.

One edge, two effects. **What is inferred:** that the lock has the edge because one of its implicit definitions (EAX, EFLAGS) is taken for live out. The base shows the edge's effect and not its cause, and 3.7.1 and 4.0.0 do not make it.

**What the base shows (`x1984/gotcen.py`: a load that nothing below in the region touches, against a register-only constant that the region reads and nothing above holds, both on one side of the locks; pairs, constant first / load first).**
| the region holds | ends at | the guard's address (GOT slot 0x16d80c0) | every other load |
|---|---|---|---|
| a compare-exchange | `jmp` | 97 / 0 | 0 / 4 |
| a compare-exchange | a fall-through | 51 / 0 | none |
| a compare-exchange | a conditional jump | 18 / 0 | 3 / 22 |
| an exchange-and-add | a conditional jump | 16 / 0 | 0 / 1 |
| no lock | any | 7 / 5 | 213 / 161 |

- 38 of the 182 guard pairs stand in rows, all but 2 at a `jmp`, where nothing changes.
- The other loads stand first beside the same constants. That fits a tie and not a height above it: a load of the source stands earlier in the text, the allocator's load of the guard at the block's end (inferred from the pass's rule, not read site by site).
- At a `jmp` a load stands first at 0x712307, 0xce4fcd and 0xce560f: there the lock has no such edge, or its constants would be a cycle above.
- The population without a lock (88 / 53 in round 1982X's count) is not this rule's: its constants have other readers and other heights.

**Two earlier statements withdrawn.**
- liveout-01 (round 1982X: a live-out load one cycle less, in a block that falls through and holds an LCMPXCHG). It answers the first effect only and missed the conditional ends. Its census (256 to 0) counted 69 loads that stand below the lock.
- guardload-01 (round 1984X: the guard's load one cycle less at every end). With locktie-01 it loses 228 rows: in FUN_0033b550 the guard's load stands above a frame load of the same latency, with no lock in the region.

**The decision.** `llvm-3.7.1-lockexit-01-cmpxchg-xadd-full-latency-to-exit.patch`. The width is a fit: with every LXADD the row FUN_00d66e30 is lost (0xd66f45: `lea rcx, [table]`, live out and the exit's only predecessor, stands above `mov ax, -1; lock xadd` of 16 bits, as 3.7.1 has it), and the census's 16 pairs are all of 32 bits. No reason for it is in the public sources. If it is to be left out, the LCMPXCHG half stands alone. Unchanged: a region that ends at a jmp, a call or a return, LOCK_INC and LOCK_DEC, every other LXADD, every other instruction, every region before allocation. A local rule.

**Candidates (code generation over the module of e023cbf32, against the compiler with D146, D147 and frmstore-03/-05).**
| the full edge for | changed | rows lost | newly equal |
|---|---|---|---|
| LCMPXCHG | 8 | 0 | 4: FUN_007d6930, FUN_007d6f50, FUN_00a44fa0, FUN_002af320 |
| LCMPXCHG and every LXADD | 16 | 1: FUN_00d66e30 | the four, FUN_008465b0, FUN_00ab2190 |
| **LCMPXCHG and LXADD32 (taken; measured with the two other patches, see below)** | 15 | 0 | the same six |

**Source forms excluded.** The load is the allocator's: no statement names it. FUN_002150c0 (`b2260/STATE.txt` 1605-1607): two unlocks, one on the miss's own way out, compiled: 1,324 bytes for 1,292, and the base has one unlock. FUN_008465b0 and FUN_00ab2190: their notes name this one instruction.

**Trigger to revisit.** A written base function with the guard's load above a lock's free constant, or one that shows the 16-bit exchange-and-add with the edge; a public source in which a locked instruction defines a live-out register.

## D151. An unread copy of a lock input's value does not raise the input: locktie-01, a local rule (2026-12-23)

**The question.** FUN_008ad0f0 (848 bytes, 220 of 222; round 2262B) differs in one order: the base has `mov rax, [r14+8]` above `lea rdx, [name table]; mov r15, rdx; shl rcx, 5; lock inc [rcx+rdx+0x10]` (0x8ad374), this build the `lea` first.

**The mechanism (LLVM 3.7.1, lib/CodeGen/LatencyPriorityQueue.cpp).** The load (by lockload-01's edge) and the `lea` (by its data edge) have one height. latency_sort's next key is getNumSolelyBlockNodes, the nodes that wait for this node alone: the `lea` alone blocks its copy `mov r15, rdx` and scores 1 against 0. Without the copy they tie and the lower node number, the load, goes first: the base's order. **Why the copy does not count is not in the public sources:** the condition is the census's.

**What the base shows.** A register-only input of a 32-bit `lock inc` that is copied before the lock into a register the region does not read, with a load in reach: the load first at all sites (`x1984/copycen.py`: 0x8ac1a2, 0x8ac1a6, 0x8ad36f, 0x8ad374, 0x8af4f1; round 2262B's scan adds 0x8ed5c8), the input first at none. Four functions, no row among them. FUN_008ad0f0 is the one witness that decides: FUN_008ed120's draft has the base's order at 0x8ed5c8 with and without the rule, FUN_008ac030's draft is far from the base (75 of 147) and FUN_008af240 is not written. A thin census: one witness.

**The decision.** `llvm-3.7.1-locktie-01-copy-of-lock-input-not-blocked.patch`: in the solely-blocked key a `MOV32rr`/`MOV64rr` with no data successor in the region is not counted for a register-only node whose value reaches a LOCK_INC or LXADD of 4 bytes or less. The height, every other blocked node and every node that feeds no such lock are unchanged. No public release has it: a local rule.

**Candidates (code generation over the module of e023cbf32, against the compiler with D146, D147 and frmstore-03/-05).**
| | changed | rows lost | newly equal |
|---|---|---|---|
| **an unread copy, of a lock input (taken)** | 1 | 0 | FUN_008ad0f0 |
| an unread copy, of any node | 51 | 28 or more | FUN_008ad0f0 |

**Source forms excluded (on paper, round 2262B; not compiled).** The bytes show the same nodes in the same order; the load's only edges are the locks' and `mov rax, [rax]` below them, so no statement order gives it a greater height.

**Trigger to revisit.** A written base function with a copied lock input above a free load of the same height.

## The measurement of D149 to D151 (one compiler, the three patches together)
**The files and their order.** `llvm-3.7.1-frmstore-03-loaded-frame-store-before-cmpxchg.patch`, `llvm-3.7.1-lockexit-01-cmpxchg-xadd-full-latency-to-exit.patch` and `llvm-3.7.1-locktie-01-copy-of-lock-input-not-blocked.patch`, in `x1984/patches_final/`. In the glob's order among every patch of e023cbf32 that touches lib/CodeGen/ScheduleDAGInstrs.cpp or LatencyPriorityQueue.cpp, over the pinned tarball's two files: no reject (`x1984/cc/mkpatch.py`). The three touch no other file.

**The compiler.** The objects of the installed line's incremental build (x1920's build34, x1980's) with these two files compiled and relinked (`x1984/cc/clang-fin`). A full build of the tarballs with the three patches was started and NOT finished.

**The module (code generation over the linked bitcode of e023cbf32, `x1984/log/frun.out`).** Control, the installed compiler, all three stages (`x1984/log/m0.out`): 12,832 game rows, 12,832 equal. The candidate: 12,832 equal, **0 lost**; of 16,642 functions 16 change, 14 toward the base, none away; 7 newly equal: FUN_002af320, FUN_007d6930, FUN_007d6f50, FUN_008465b0, FUN_00a44fa0, FUN_00ab2190 (lockexit-01), FUN_008ad0f0 (locktie-01).

In minis FUN_00eabda0 (frmstore-03, with its text) and `Object00214e10::~Object00214e10` (0x2150c0, lockexit-01; the text origin/main has since 2026-12-23) are EQUAL.

**The gate's relocation step** (`layout_link.apply_relocs`, tree x at e023cbf32) over the nine functions: bytes, targets and constants IDENTICAL to the base, 0 errors.

**The library units.** The 84 src/sce units are byte-identical under the installed compiler and the candidate (`x1984/obj/sce_inst`, `sce_fin`). The libraries (LLVM 3.3) do not take the patches.

**Not run.** The gate.

## D152. The machine combiner is the released one: combuse-01 is withdrawn, the debug value was the reader (2026-12-23)

**Question.** D109 made the combiner price a new root by every reader of its result (combuse-01) and left the folded-compare-only class open: a three-term sum read once, by a compare with its constant folded in, is kept by the base at some sites and rewritten at others with the same traced features. What separates them?

**Mechanism (llvm-3.7.1, read).** MachineCombiner::getLatency takes the first reader on the register's list (`reg_begin`, one step), and that walk does not skip debug values. Under `-g` (D135) a sum held in a named variable has a DBG_VALUE; ScheduleDAGSDNodes.cpp, ProcessSDDbgValues, emits it right behind the sum when it is the next in source order, before the compare is made, so it is the first reader. It has no ReadAdvance: the new root is priced at the full 3 cycles, the tie refuses and the sum is KEPT. With no name the first reader is the folded compare (ReadAfterLd, 0 cycles) and the sum is REWRITTEN. This is an eighth place beside D135's seven. combuse-01 was measured on 2026-12-13, without `-g`; it stood in for this and, by `use_nodbg_instructions`, hid it.

**Measured (e023cbf32's linked module, code generation alone; compiler D147 + frmstore-03, lockexit-01, locktie-01).** Control: 0 functions changed. The released rule: 3 of 16,642 functions change; 2 rows lost, 1 draft toward, 0 away. The two rows (FUN_00fea7e0, FUN_01256eb0) are the converse: the base rewrites and our text named the sum; with the sum in the condition both are equal (167/167). 84 src/sce units byte-identical.
Two other readings on the same bitcode: every reader with the debug value counted gives the released rule's three functions; the first reader with the debug value SKIPPED changes 53 functions and loses 19 rows (FUN_002d6fc0, 013939a0, 00f530e0, 014312a0 among them: D109's own). The debug value is what decides.
The written functions with such a sum under a folded compare: 42; 36 agree, 6 differ, each answered by naming the sum or not: the two rows, FUN_00ff5d30 and FUN_01262400 (75/75, newly equal), FUN_00907f70 (66 to 73 of 103), FUN_00725d60 (85 to 94 of 98 in a mini). FUN_00abfac0 in tree b's draft: 240 to 248 of 272. No exception.
**Not measured before the landing.** The six texts over the whole module (minis only, by the link stage and match_check.compare), and any module of a commit after e023cbf32: the landing's gate, with the compiler built whole from the tarball and the patch set, is that measurement.

**Decision.** `tools/patches/llvm-3.7.1-combuse-01-latency-over-every-use.patch` is removed; nothing replaces it. One local rule fewer.

**For the trees.** At a tie a kept `(y + x) + z` under a compare with a folded operand says the developers named the sum; a rewritten `y + (x + z)` says they did not. The name is source, not a steer: it is written where the bytes show it.

**Trigger to revisit.** A row whose sum has a first reader in the bytes and in the machine function that prices it otherwise.

## D153. NOT TAKEN: loop strength reduction's pick is the released one; the record sorts were lcssa-01's (2026-12-23)

**The question.** FUN_01003940 and FUN_01004380 came out 64 and 48 bytes long: the partition's lower scan kept an address of its own. Counting the first register's uses in NarrowSearchSpaceByPickingWinnerRegs (lsrbest-01) made both equal and lost no row, but FUN_001a9e10 (0x1a9e10, src/sce) shows the released pick at the same tie.

**The answer (round 1996X).** `lcssa-01`, a rule of this project, removed the loop-closed phis in the units. Without it (D156) both sorts are EQUAL in the whole module under the released pick, 643 of 643 and 807 of 807, every target right. The tie was made by the rule: FUN_001a9e10's base form and the sorts' are one compiler's, the released one.

**What `src/sce` compiles with.** 3.7.1, the game line's build, and not the libraries' 3.3 (config/flags.base.txt; D91). A 3.7.1 rule does reach it.

**Kept for the record.** The held draft with its measurements: `x1992/w/D153_1996_held.md`; the patch: `x1992/patches_final92/llvm-3.7.1-lsrbest-01-first-register-counted.patch`, not to be installed.

## D154. InstCombine keeps `(2^n - 1) - x` as a subtraction: subxor-01, a private change (2026-12-23)

**The question.** The graphics library's five setters (FUN_0132a670, FUN_0132a9a0, FUN_0132acd0, FUN_0132b050, FUN_0132b310) and FUN_0131cdb0 make `1 << (15 - (index & 7))`. The base has `and edi, 7; mov ecx, 15; sub ecx, edi` (0x132a6a4 to 0x132a6ac; the others at 0x132a9dd, 0x132ad0d, 0x132b086, 0x132b346, 0x131d096). This build has `xor ecx, 15`.

**The mechanism (LLVM 3.7.1, lib/Transforms/InstCombine/InstCombineAddSub.cpp:1578-1592, visitSub).** "Turn this into a xor if LHS is 2^n-1 and the remaining bits are known zero." `index & 7` has its high bits known zero (ValueTracking.cpp:208-286), so every spelling of the expression meets the fold in the first InstCombine that sees both.

**No public revision lacks the fold.** 3.3 to 3.6.2 have it in SimplifyDemandedUseBits (InstCombineSimplifyDemanded.cpp), reached from visitSub; r236268 (D9417, 2015-04-30) moved it into visitSub in one commit; 3.7.0, 3.7.1, 3.8.0, 4.0.0 and 9.0.0 have it there (the files read). So taking it out is a PRIVATE change: it restores no public state and no author is known for it. It stands on the census and on 0 rows lost, and on nothing else.

**Could another order of the released passes keep the subtraction?** No. The constant is the text's own and needs no pass to form it. The link's list (PassManagerBuilder.cpp:433-542) runs InstCombine three times: before the inliner (:456), after it (:478) and at the end (:524). The setters' units are -O0, so their locals are in memory until SROA (:484), but InstCombine forwards a block's own stores to its loads, and the mask and the subtraction stand in one block: EVERY one of the three runs makes the xor. Measured with runs left out (a mini of 13 units, `x1992/v/b4.o` to `b7.o`):

| runs left out | the xor | bytes of the five (base 805, 808, 889, 691, 691) |
|---|---|---|
| none | there | 803, 806, 879, 689, 689 |
| the last | there | 783, 783, 839, 655, 655 |
| the last and the second | there | 783, 783, 839, 655, 655 |
| the last and the first | there | 485, 485, 449, 384, 385 |
| all three | gone | 498, 509, 451, 438, 438 |

The subtraction survives only where no InstCombine runs at all, and there the functions are half the base's size. So the base ran InstCombine over this code and InstCombine kept the subtraction.
A late constant (the inliner's argument, SROA, GVN) is no way out either: all of these run before :524. SimplifyCFG's linear switch table makes `15 - x` after it, from a switch of eight cases: nothing in the bytes asks for one.

**What the base shows (`x1992/censub.py`, `notand.py`, the whole game text; round 2268F's `subw.py` agrees).**
| | sites |
|---|---|
| `C - v`, v's bound visible and within C: the fold missing | 6, the ones above |
| the folded form, `xor` of a masked value with C | 0 (0xf7f80f, `(x & 2) ^ 3`, is a select's) |
| `not r; and r, C`, C of 3 or more: the folded form of `C - (x & C)` | 0, but for one `and 0xffff` |
| `C - v` with no bound on v in its block | 182, 39 of them in rows; those with C = 7, 15, 127 and 255 read in the draft functions: a pointer difference, a loop's counter, a bound known by a branch alone, a minuend that is not constant: the fold does not ask for them |
| `31 - lzcnt` | 8, neutral: `_lzcnt_u32` of the compiler's own header, whose answer may be 32; `__builtin_clz` would have folded (compiled, `x1992/v/lz.cpp`) |

6 for, 0 against. **The weak side:** the six are one idiom of one library whose files are -O0 units (FUN_0131cdb0's is the library's sampler setter, taken in line at the link), so all six show the LINK's InstCombine. Over the whole module of our text (a445417bb with the open patches) the link's fold has these six places and no other to act on (`-tlg-subxor-log`, `x1992/log/arms94.out`). For the units' own runs the base shows nothing either way.

**The decision.** `tools/patches/llvm-3.7.1-subxor-01-low-mask-minus-value-kept.patch`: the block is left out of visitSub. Every other fold of a subtraction is unchanged.

**Measured.**
The link and the code generation over the whole module (the text of a445417bb with the open patches 01, 02, 03, 05, 06 and tree f's setters; code by the installed line's code generator; control: the same binaries with the fold on, link and code byte-identical to the installed compiler's, 0 of 16,650 functions differ):

| | functions changed | toward / away | rows lost of 12,872 | newly equal |
|---|---|---|---|---|
| **the fold left out at the link** | 6 | 6 / 0 | 0 | FUN_0132a670, FUN_0132a9a0, FUN_0132b050, FUN_0132b310 |

The other two are FUN_0132acd0 (889 bytes, equal with the text origin/main has since bef934583, below) and FUN_0131cdb0.

The unit stage over every game unit (the same text; the patch files' compiler against the installed one; `x1992/w/units94.sh`, `w/udis.py`): the optimised bitcode of 9,694 of 9,694 units is the same text once the study's own directory names are taken out. The rule acts at the link alone. (Two units that differed on e023cbf32 are the graphics library's, at -O0 since D148.)

**In minis, from the text, by the patch FILES' compiler (clang-f, opt-f), every relocation target compared:** with origin/main's text (bef934583) all five setters are EQUAL: FUN_0132a670 200 of 200 (805 bytes), FUN_0132a9a0 197 of 197 (808), FUN_0132acd0 218 of 218 (889), FUN_0132b050 164 of 164 (691), FUN_0132b310 162 of 162 (691); 0 bad targets. FUN_0132acd0 is a second witness of another kind: its two `15 - slot`, one in each arm, are joined in the base (0x132aed3 complements the entry's shift), and the fold is what keeps this build from joining them. FUN_0131cdb0 with the sampler setter in the library's file (`patches_src94/05_sampler.patch`): 1,769 of 1,785 bytes, 117 of 393 in place (1,750 and 21 with the fold): a draft, the subtraction at 0x131d096 the base's.

**The library units.** The 84 src/sce units: no object changes by this rule (83 identical under the patch files' compiler; the one that differs, FUN_001a9e10, differs by D153's rule alone, `x1992/sce94.sh`, `w/lsrlog.sh`).

**Together with D156 (round 1998X).** The pair clang-c / opt-c, this rule in and `lcssa-01` out: the five setters equal in a mini of 143 units on 5c93dd79b with the landing's text, 0 rows lost; figures in D156.

**What is not excluded.** This is a private change: no public revision lacks the fold, and no source gives a reason for taking it out. It rests on the six sites of one library, on none against it, and on the fold acting nowhere else in our module. A change of another shape (the fold refused for a shift's amount alone, or for a 16-bit result) would give the same six sites and is not told apart from this one.

**Trigger to revisit.** A base site with the folded form; a public or vendor source that explains the subtraction another way.

**Addendum (round 2000X, 2026-12-23): the fold is refused for a shift's amount alone. subxor-02 replaces subxor-01.**

**What was wrong.** The census above looked for a masked value under C >= 3 and left out the one-bit case, so "against: 0" was not true. Tree b found the site. The whole game text again, with a value known to be 0 or 1 counted (`w/cen1.py`, block-local):

| the base | sites |
|---|---|
| `xor r, 1` on a setcc's or an `and 1`'s value | 17, all in functions without a row |
| `xor r, 3` on a setcc's value | 1, 0x4a55c3 (FUN_004a5210, not written) |
| `1 - v` or `3 - v` of such a value kept as a subtraction | 0 |
| `15 - (x & 7)` kept | the six |

Two of them are one idiom, an index into a table of names: 0x464a2d (FUN_00463a90) `setae al; movzx eax, al; ...; xor eax, 1; lea rdi, [rcx + rax*8 + 4]`, and 0x4a55c3, the same with `xor rax, 3`. `D_57d6c20[1 - distant]` gives the first under the released fold and `mov ecx, 1; sub ecx, eax` under subxor-01. The other sixteen prove nothing by themselves: visitZExt (InstCombineCasts.cpp:889-892) writes the same xor for a widened `!flag`. For 0x4a55c3 a probe (`v/idx.cpp`; its function is not written): `table[2 + !flag]` gives the base's `movzx eax, al; xor rax, 3` with the fold and `sub rcx, rax` under subxor-01; `3 - flag` and `flag ^ 3` give a 32-bit xor, `flag ? 2 : 3` none.

**What tells the two kinds apart.** Not the size of C (3 folds, at 0x4a55c3) and not the operand: a rule that keeps the subtraction for a masked operand loses FUN_0132a670 and FUN_0132a9a0 in a mini. The user does: all six are the amount of a shift, `1 << (15 - slot)`; the two are an index.

| rule (mini, `w/sub.sh`) | the five setters | 0x464a2d |
|---|---|---|
| the released fold | none equal | xor, the base's |
| subxor-01, no fold | 5 equal | sub |
| no fold when the one use is a shift's amount | **5 equal** | **xor, the base's** |
| no fold for a masked operand | 3 equal | xor |

**The decision.** `tools/patches/llvm-3.7.1-subxor-02-low-mask-minus-value-kept-as-shift-amount.patch` in subxor-01's place. It is still a private change: no public release tests the user.

**Measured.** Over the whole module (439b3910b with the landing's text; control: the landing's pair, 12,891 rows, 0 not equal), units, link and code by a compiler built from the patch file:

| units whose bitcode changes | functions changed | rows lost of 12,891 | the five setters |
|---|---|---|---|
| 1 of 9,693 (leaf_00463a90.cpp) | 1, FUN_00463a90 (4,200 to 4,196 bytes of 4,186, a draft) | 0 | equal |

src/sce: 84 of 84 objects byte-identical, 90 of 90 rows. In our own text subxor-01 had one kept `1 - flag`, this one, and it stands in no row (`w/keep1.py`), so the gate could not have shown it.
The compiler built whole by tools/build_llvm.sh with this patch passed the gate with the landing that installed it (15,900 rows).

**What is not excluded.** The line between the two kinds rests on six sites of one idiom and two of another. A rule on C >= 7 or 15 fits the same eight sites; it was not built.

**Trigger to revisit.** A base site with the xor under a shift's amount, or with `C - flag` kept under another user.

## D155. A test of another unit's constant answer is kept by the released compiler: the call stands under a cast at the link. ipret-01 is not taken (2026-12-23)

**The question.** Nine calls of the base, in three functions, test an answer that can only be one constant: FUN_00c32940 (0xc35cd4, 0xc35d04, 0xc35d2e: FUN_00d8ba30, FUN_00d37b20, FUN_00ca7750), FUN_00cc5b30 (0xcc5ded, 0xcc5e16, 0xcc6a24, 0xcc6a4d: FUN_00c696d0; 0xcc6605: FUN_00d662a0) and FUN_00ee5950 (0xee5a93: FUN_00edd740). This build folds the test at the link. Is that a rule of the base's compiler, or a property of the text?

**The fold (LLVM 3.7.1, lib/Transforms/Scalar/SCCP.cpp).** IPSCCP is the link's first pass (PassManagerBuilder.cpp:440). It tracks the result of every definition (:1713-1716) and gives it to each DIRECT call. A call whose callee is a cast has no called function (visitCallSite, :1083): its answer is unknown. InstCombine removes the cast later, before the inliner, and nothing of it is left in the bytes.

**Where a cast comes from, with one declaration in one header.** clang writes `{}*` for a member that points to a function when that function's type is the very one being converted (tools/clang/lib/CodeGen/CodeGenTypes.cpp, `FunctionsBeingProcessed`, :527-530). So a unit whose FIRST use of a class is a function of the same signature as one of the class's callbacks holds another type under the class's name than its neighbours do. The linker maps two types on each other only if they are isomorphic (lib/Linker/LinkModules.cpp, areTypesIsomorphic, :132); `{}*` and a function's pointer are not. The class, and every class that reaches it, has a twin, and each call between the two sides is under a cast.

**Our own module has it** (`x1992/castcen.py`, the linked module of e023cbf32 before the link's list): 606 of 94,768 direct calls, of 73 functions, stand under a cast, FUN_00ee5c10's of FUN_00edd7f0 among them (a445417bb: 605 of 95,412, of 70).

**The nine sites.**
| caller | the answer read as | the callee sets | declarations in our tree | the class the callee takes reaches |
|---|---|---|---|---|
| FUN_00c32940, three | eax | eax | one each (FUN_00d8ba30 not written) | Type00503fb0, the registration's record: `create`, `destroy` |
| FUN_00cc5b30, four, FUN_00c696d0 | eax | eax | neither is written | not known |
| FUN_00cc5b30, one, FUN_00d662a0 | eax | eax | one, a header's | Type00503fb0 |
| FUN_00ee5950, one | eax, `js` | eax | one, a header's | PlayerOps00edd500: `setParameter` |

No site reads al, so two declarations with `bool` and `int` are excluded for all nine. A C call without a prototype is excluded at 0xee5a93 (clang would clear al).

**Measured (text of cf33de6d5, the INSTALLED compiler, clang 7bdce6b9, opt a83e9853, the fold on; match_check.compare with every relocation target).**
- FUN_00edd740 and FUN_00ede020 moved into leaf_00edd500.cpp (sndx_player.c), between FUN_00edd500 and FUN_00edd7f0 as the base has them: **FUN_00ee5950 EQUAL, 112 of 112, 388 bytes** (384 and 80 of 112 before). The nine rows of the three units are equal before and after. FUN_00edd500 is the file's first function and has `setParameter`'s signature.
- The same in the WHOLE module (a445417bb with the open text patches 01, 02, 03, 05, 06 and tree f's 44; installed compiler; `x1992/eqh94.py`): 12,872 rows, all equal; FUN_00ee5950 EQUAL, 388 bytes, 0 bad targets; its call of FUN_00edd740 is one of the module's 606 under a cast.
- A probe, not a text: a function `void (Object016b9108 *)`, which is `destroy`'s signature, put first in func_00c32940.cpp: the tests of FUN_00d37b20 and FUN_00ca7750 are both kept, as the base has them. The callees' files are unchanged. One cause in a caller's file gives all of its sites.
- Not shown: which function stands first in the files of FUN_00c32940 and FUN_00cc5b30. FUN_00cc5b30 is not written, so its five sites rest on the mechanism alone.

**The decision.** ipret-01 (`x1992/patches_final92/`) is not installed. The rule is not narrower than a source form: the only one of the three callers that is written to the end is equal without it.

**For the trees.** A test of another file's constant answer: write the test, put the callee and the caller in their own files, and look at which function each file begins with. Do not move the callee into the caller's file.

**Trigger to revisit.** A base function that keeps such a test where the callee takes no class with a function's pointer in reach.

**The rule's arm, for the record.** The whole module (a445417bb with the open text patches, patch 06 among them; control q0): 1 function changes, FUN_00c32940's draft (13,970 to 13,976 bytes of 16,186); 12,872 rows, 0 lost, nothing newly equal.

## D156. The loop-closed phis are removed by the link and not by the units: lcssa-01 is withdrawn, lsrbest-01 is not needed (2026-12-23)

**The question.** `lcssa-01` (D81; upstream r271602, 3.9.0) adds InstructionSimplify after the last loop-invariant code motion of -O2, so that a value a loop leaves behind reaches code generation without its one-entry phi. It was taken on 2026-11-14 for FUN_00cb57e0 and the fourteen functions of the 0xf1a950 family, when each unit was still compiled to its end. Two drafts spoke against it then, 0x1af9d0 and 0x583bb0. Does anything need it now?

**The mechanism (LLVM 3.7.1).** The game is linked as one module (D83, D87). The link's own list runs InstCombine twice after the units' last LICM (lib/Transforms/IPO/PassManagerBuilder.cpp:478 and :524), and InstCombine folds a phi of one entry. So in the game the phis go at the link, with or without the rule. The objects of [0x1a3a70, 0x1afa60) (src/sce, D91) never see that link: their phis stay, unless the rule takes them.

**What the base shows.** In the unlinked objects the phis are there: four functions, none against. In the linked game the released passes take them away in time for every row, and where the rule had taken them away earlier, in the units, twelve functions came out differently, none of them nearer the base.

| src/sce, aligned instructions | base | with lcssa-01 | without |
|---|---|---|---|
| FUN_001af9d0 | 21 | 7 | **21: EQUAL**, 22 of 22 with the nop, 64 B |
| FUN_001af930 | 52 | 36 | **52: EQUAL**, 53 of 53, 155 B |
| FUN_001a5eb0 | 90 | 56 | 88 |
| FUN_001a5cb0 | 142 | 90 | 122 |

The texts are the tree's, unchanged. The other 120 functions of the 84 units do not change by the rule.

**Measured over the whole module** (the text of a445417bb with the open text patches, patches_src94/03 and 06 among them; every one of the 9,694 units put through the unit stage without the rule, then the installed link and code generation; control: 61 units byte-identical when the same binary has the rule; `x1992/w/unitarm.sh`, `log/arm_nl.out`):

| units whose bitcode changes | functions changed after the link | toward / same / away | rows lost of 12,872 | newly equal |
|---|---|---|---|---|
| 1,587 | 12 | 9 / 1 / 0, and the two sorts | **0** | FUN_01003940, FUN_01004380, FUN_00ed4240 |

- **The record sorts.** FUN_01003940 (643 of 643 instructions, 2,615 bytes) and FUN_01004380 (807 of 807, 3,303 bytes) are EQUAL with every target, and so is their caller FUN_00ff2bf0 (1,007 of 1,007), with the RELEASED loop strength reduction. With the rule they were 2,679 and 3,351 bytes. The study had put that on NarrowSearchSpaceByPickingWinnerRegs (D153, lsrbest-01, held): that local rule only undid what this one had done, and is dropped.
- FUN_00ed4240 (sndx): 102 of 102, from 32.
- Drafts toward the base, aligned instructions: FUN_00aeffb0 85 to 133 of 241, FUN_0057f430 121 to 140 of 152, FUN_00c11cf0 60 to 70 of 96 (its size now the base's), FUN_00e66290 118 to 128 of 152, FUN_00c127a0 125 to 127 of 143, and three by one instruction.
- The rows the rule was taken for, FUN_00cb57e0 and FUN_00f1a950 with its copies, are equal without it, as is FUN_00dacb80, which D81 counted for the rule.

**The decision.** `tools/patches/llvm-3.7.1-lcssa-01-instsimplify-after-late-licm.patch` is removed; nothing replaces it. One forward port fewer. The other two patches of PassManagerBuilder.cpp, ltopre-01 and unswitch-01, apply to the released file without it (one hunk with an offset of 3 lines).

**What it settles.** D81's "what stands against" for this rule, and its trigger ("a row or draft that needs the phi kept beside one that needs it gone"): the two stand in two kinds of object, not in two compilers.

**Text to change with it.** `x1992/patches_final98/11_compiler_comments.patch` (config/flags.base.txt:45, :53-54, :91, :93-94, tools/build_llvm.sh:35, :49).

**New rows (`x1992/rows_1996.txt`):** FUN_01003940, FUN_01004380, FUN_00ff2bf0 (text: `x1992/patches_src94/03_record_sorts.patch`), FUN_00ed4240 (its stale note: `patches_src96/10_ed4240_note.patch`), FUN_001af9d0 and FUN_001af930 (theirs: `patches_src96/09_sce_notes.patch`). The bytes of the two sorts are also those of FUN_0126ee60 and FUN_0126f8a0, whose caller is not written so yet.

**Together with D154 (round 1998X).** clang-c and opt-c: PassManagerBuilder.cpp and InstCombineAddSub.cpp from the released tarball with the patch files that remain (ltopre-01, subxor-01, unswitch-01) over the installed line's other objects. A mini of 143 units on 5c93dd79b with the landing's five text patches, the front end, the unit stage and the code generation by clang-c and the link by opt-c: the nine game rows of the two decisions equal, 0 bad targets, 0 of 278 rows lost against the installed compiler; src/sce by clang-c: 90 of 90.

**What is not excluded.** That the original's units did run such a pass and the unlinked objects came from another build of the compiler: no game row tells the two apart, and nine drafts of twelve are nearer without it. That the phis go at the link by InstCombine is read from the pass list and not traced for each row.

**The whole build.** The compiler built whole by tools/build_llvm.sh from the tarball and this patch set (subxor-01 in, lcssa-01 out) passed the gate with this landing: 15,892 rows, every loaded segment equal.

**Trigger to revisit.** A game row that keeps a loop-closed phi through the link, or a src/sce function that needs it gone.

D157 onward are in docs/DECISIONS-3.md.
