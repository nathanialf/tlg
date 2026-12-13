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

INSTALLED: pending.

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
