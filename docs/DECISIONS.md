# Decisions

The record of every decision that shapes what "matched" means in this tree,
and the standard each one had to meet. A decision here is not revisited by
taste; it is revisited when its stated trigger fires, with the same evidence
standard it was made under. New decisions are appended, never edited in
place; a superseded entry gets a "Superseded by" line.

## The standard

1. **Evidence from the executable first.** A claim about the original
   compiler, its flags or its libraries is backed by a measurement over the
   whole executable (`tools/fingerprint.py`: every function, not the few we
   have written) or by a primary source (Sony's own talks and patches,
   upstream LLVM source at a named tag), cited in `docs/TARGETS.md`. One
   function's diff is a hint, never a justification.
2. **Measured, not argued.** A change to the compiler or to a flag is made
   only with the probe (`tools/compiler_probe.sh`) and the gate run before
   and after. It must not lower the score of any function already matched,
   and it must raise the whole-executable agreement it was made for.
3. **Per prefix, never per function.** Flags and the compiler attach to a
   source prefix in `config/flags.base.txt`, with the evidence written beside
   them. No file-level or function-level steering, no pragmas, no attributes
   that exist to change codegen (`CLAUDE.md`, "Rules").
4. **No unexplained residue.** A function that will not match is not
   claimed and is not forgotten: its diff is classified (source form, flag,
   compiler behaviour, Sony-only) in `docs/NOTES.md` and feeds the next
   decision. "Unmatchable" is a classification that must name the compiler
   mechanism (file, pass, commit), not a shrug.
5. **Reproduce, do not approximate, when the mechanism is known.** When an
   observed behaviour is traced to a specific upstream change (a Sony
   commit, a backend feature), the project reproduces it in a from-source
   compiler build with a documented backport patch, rather than living with
   the mismatch or picking a release that happens to have it alongside
   behaviours the executable does not show.
6. **Nothing lands red.** The pre-commit gate compiles and compares every
   claimed function; the hashes of the base files are never edited; a
   claimed function is never un-claimed to pass.

D1 to D44 are in `docs/DECISIONS-D1-D44.md`, unchanged; this file continues from D45.

## D45. The game compiler emits a weak-linkage structor as its own function (2026-11-09)

**Question.** Rounds 103A to 108A matched 248 complete destructors of the game region that are a
five-byte jump to the class's base-object destructor, and five constructors of the same shape,
as free-function stand-ins: upstream 4.0.0 under the game line never emits them (an inline or
instantiated destructor's D1 is replaced by its D2, an explicit instantiation's D1 and D2 share a
D5 COMDAT body, a strong one is an alias). Which rule the base's compiler followed bears on D6.

**Evidence (round 109A's census and tests, the supervisor's patch and gate, 2026-11-09).**

- Every game vtable with functions in slots 0 and 1 (1,868): 507 whose D0 calls the slot-0 body
  (the alias relation; 476 with D0 the next function), 248 whose slot 0 is `jmp X` with D0 calling
  X (X 147 to 2,925 bytes, median 550; 123 store the vtable itself, 125 a base's), 905 whose slot 0
  is a body D0 does not call, 208 a bare ret. No virtual-base shape. The thunks sit in the
  linker's linkonce stretch from 0x1340000 (122 of the 123 own thunks), the aliases below it (497
  of 507). The library region, 3.3's: 29, 14, 95, 87.
- Nine structor cases (strong, inline, explicit instantiation, derived inline, virtual base; a
  small and a big body) compiled under the game flags with 3.3, 3.4.2, 3.5.2, 3.6.2, 3.7.1, 3.8.1,
  3.9.1 and 4.0.0, and 4.0.0's cc1 without -mconstructor-aliases (a109/t/). Strong: every compiler
  aliases D1 to D2. Inline: 3.3 emits D1 as its own function (`jmp D2` when big) with D0 calling
  D2; 3.4.2 and later replace D1 by D2. Explicit instantiation: 3.3 to 3.5.2 the thunk, 3.6.2 and
  later the D5 group. Aliases off: no alias at all, D1 and D2 twin bodies for a strong class, which
  the 507 exclude. Only 3.3's rule gives all three of the base's relations in the base's places.
- One rule in 4.0.0's ItaniumCXXABI.cpp getCodegenToUse (weak-for-linker linkage returns Emit
  before the RAUW and COMDAT cases) reproduces 3.3's shape in all nine cases (a109/t/4p_*) and
  leaves the other cases as 4.0.0 has them; the whole gate, every row of both regions, passes
  under it from an empty object cache (scratchpad d45/gate_structor.log, 5 minutes).

**Ruling.** The game line's compiler is 4.0.0 built from source with the backport
`tools/patches/llvm-4.0.0-structor-01-weak-structor-emitted.patch` (cxx=4.0.0-src in
config/flags.base.txt), D6's generation and flags unchanged. A destructor or constructor the base
holds as a thunk is written as the class's own inline (or instantiated) structor, not as a free
function; the stand-ins of rounds 103A to 108A are rewritten as classes where the class is known,
and the "derived from" comments corrected where the target is the same class's D2. The bytes of
D2 and D0 do not move; only the D1 and C1 rows gain their class symbols.

**Trigger to revisit.** A weak-linkage structor the base holds as one body where the patched
compiler emits two (a RAUW shape in the base); or an alias the base shows for a definition the
patched compiler emits separately.

## D46. The game compiler's X86 backend keeps three pre-3.9 rules (2026-11-09)

**Question.** After D45, three shapes of the game region remained that upstream 4.0.0 never emits:
a bool global shrunk to i1 is loaded with a mask (`mov al, [rip + x]; and al, 1`; `movzx eax, byte
ptr [rip + x]; and eax, 1; cmp eax, 1`), a compare of a byte or a word is done at i32, and a zero-
extended setcc is `sete al; movzx eax, al` where 4.0.0 clears the register first (lib/Target/X86/
X86FixupSetCC.cpp, new in 3.9). Round 113A's five `return field == k` functions and round 112A's
0xb108d0 failed on them.

**Evidence (round 114A, scratchpad a114/; the supervisor's whole gate, d46/).**

- The i1 mask is codegen, not IR: every release from 3.6.2 to 5.0.2 produces the same `load i1`
  of the shrunk static; 3.7.1 and 3.8.1 select the mask (X86InstrCompiler.td, "zextload bool ->
  zextload byte"), 3.6.2 and 3.9.1 onward do not. The base's 32-bit masks are the imm32 forms
  (`25 01 00 00 00`, `81 e2 01 00 00 00`): 3.7.1's patterns, not 3.8.1's imm8 ones. Census: the
  game region's 20 byte globals stored only with constants 0 and 1 and never address-taken are
  loaded at 45 sites, all masked, none bare; the 11,994 `mov al; test al, al` loads are all
  address-taken guards. The i32 compare (X86ISelLowering.cpp EmitCmp, 3.5.2 to 3.8.1; 4.0.0 keeps
  it only for i16 against an immediate): the game region has 15 byte or word compares against a
  nonzero value, all `cmp x, 1` feeding sbb or adc or a misdecode; the library region, whose 3.3
  predates the rule, has 900. FixupSetCC: 1,548 `setcc; movzx` pairs in 775 game functions and no
  xor-before-setcc form but 76 ordinary zeroed registers; the library 234 pairs, none of the form.
- Source forms excluded by bytes: a bitfield (read-modify-write stores where the base stores a
  plain byte), a written `& 1` (selects `83 e0 01`, never the base's imm32), a flag (none restores
  either pattern).
- Three one-rule backports (X86InstrCompiler.td with 3.7.1's patterns; EmitCmp with 3.8.1's
  condition; createX86FixupSetCC left out of the pipeline), applied together: 0xb108d0 and the five
  setcc functions compile equal; the two bool-reading drafts move their first difference past the
  flag test; every one of the 1,471 matched game rows is equal per function (a114/sw/), and the
  whole gate passes from an empty object cache (d46/gate_three.log, 6m52s).

**Ruling.** The three patches join the structor backport in the 4.0.0 source build of the game
line (tools/patches/llvm-4.0.0-i1load-01, -cmp-01, -setcc-01). Each is one instruction form or
one pass, narrower than any source form, with the source alternatives excluded above: a compiler
change may never stand in for a source shape (the ICO lesson, 2026-11-09).

**Trigger to revisit.** A shrunk bool the base loads bare; a byte compare against a nonzero value
the base does at 8 bits outside the sbb/adc forms; a `xor; cmp; setcc` the base emits where a
register was not otherwise zeroed; or 0x5a8dbb4 (masked, yet stored by setne) and the 15 `cmp
byte, 0` globals, left as a probe: whether those are struct members or wider-stored neighbours.

## D47. Two more pre-3.8 rules of the game compiler's X86 backend: no shrink-wrapping, an `or` is an address only with a constant (2026-11-10)

**Question.** After D46, round 125A met two shapes upstream 4.0.0 never emits. Five small
functions (0xd8ff10, 0xd8ff30, 0x582360, 0x582380, 0xc871e0) set up their frame at entry where
4.0.0 moves `push rbp; mov rbp, rsp` below an early test (lib/CodeGen/ShrinkWrap.cpp, enabled for
X86 by X86FrameLowering::enableShrinkWrapping). 0x12fd220 keeps two `or` instructions of operands
with no common bits where 4.0.0 selects one `lea` (X86ISelDAGToDAG.cpp, the `or` case of the
address matcher).

**Evidence (round 126A, scratchpad a126/; the supervisor's whole gate).**

- Shrink-wrapping. Census: of the game region's 16,341 functions 12,521 push rbp, every one as its
  first instruction; 12,563 push a callee-saved register, none after a branch or an exit; the 78
  functions whose early exit needs no frame (a test before any stack use, branching to `pop rbp;
  ret`: the shape 4.0.0 shrink-wraps) all keep the frame at entry. The library region (3.3):
  2,101 and 15, likewise. History: ShrinkWrap.cpp exists in 3.7.1 but is off (lib/CodeGen/
  Passes.cpp:220, `EnableShrinkWrap(false)`); upstream r255175 (5d2f7cfd44db, 2015-12-09, "[X86]
  Enable shrink-wrapping by default") turned it on, first released in 3.8.0. 0xd8ff10's source
  compiled with each release: 3.6.2 and 3.7.1 set the frame up at entry, 3.8.1 to 5.0.2 below the
  test.
- The `or`. Census: the game region has 44 `or r, r` of bit-disjoint operands beside an `or $C` on
  the same register (25 functions) and 21 with an operand shifted by 1 to 3, and no `lea` with a
  displacement over two bit-disjoint registers; the 68 two-register `lea`s of disjoint operands
  without a displacement are the `or_is_add` pattern every release has (3.3's
  X86InstrCompiler.td:1189). History: 3.7.1 matches only "X | C" as "X + C" (X86ISelDAGToDAG.cpp:
  1268-1280); upstream r252515 (32538d681177, 2015-11-09, "[x86] try harder to match bitwise 'or'
  into an LEA", D13956) added the haveNoCommonBitsSet test, first released in 3.8.0. 0xbc4a68's
  expression compiles to the base's `lea (r,r); and; and; shl; or; or $0x406` under 3.7.1 and
  under the backport, to one `lea` under 4.0.0.
- Source forms excluded by bytes. Shrink-wrapping: a local read before the test, an explicit early
  return and a result variable are each still shrink-wrapped by 4.0.0; a form that needs the frame
  on the early path adds bytes the base does not have. The `or`: written as `+`, `^` or `|=` the
  expression still gives 4.0.0's `lea`; the masks and shifts are in the base's bytes, so any source
  for those sites has operands the compiler proves disjoint. The hidden option
  `-enable-shrink-wrap=false` gives the same objects as the first backport; the backport was taken
  because it touches X86 alone and leaves the game line's flags as they are.
- Two one-rule backports (enableShrinkWrapping returns false; the `or` case restored to 3.7.1's
  text), each alone over the 2,909 matched game rows in 2,615 files: no row changes (a126/sw/).
  The five functions compile equal under the first; 0x12fd220 keeps its two `or`s under the second
  and still differs in the order of an and/shl pair (list-ilp), so it is not claimed.

**Ruling.** Both patches join the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-shrinkwrap-01-no-x86-shrink-wrap.patch, llvm-4.0.0-orlea-01-or-constant-only.patch):
six backports with D45's and D46's. Each is one pass or one matcher case, narrower than any
source form, with the source alternatives excluded above. With D46's three, five X86 rules of the
game compiler now read as 3.7's (the imm32 mask patterns, no FixupSetCC, no shrink-wrapping, the
constant-only `or`; the i32 compare is 3.5's to 3.8's).

**Trigger to revisit.** A game function whose frame setup follows a conditional branch; a `lea`
with a displacement over two bit-disjoint registers in the game region; or a matched row that
needs either 3.8 behaviour.

## D48. The game compiler's MachineSink is 3.9's: no edge split by branch probability, no sinking of subreg_to_reg (2026-11-10)

**Question.** Rounds 123A and 127A met functions whose base keeps a return constant in the entry
block before the test, on one shared `ret` (`mov eax, 1; je ret` in 0xc11e40; `xor eax, eax; test;
je` in 0x13c8870), where the game line moves the constant onto a block of its own behind the
branch. Round 123A filed it as a missing source form.

**Evidence (round 128A, scratchpad a128/; the supervisor's whole gate).**

- Two rules of lib/CodeGen/MachineSink, both first released in 4.0.0, make the split. Upstream
  r284757 (f03f51555a63, 2016-10-20, "Using branch probability to guide critical edge splitting",
  D24818) breaks a critical edge for a cheap instruction when the edge's probability is at or
  under 40% (MachineSink.cpp:400-402; a null or `== 0` test gives 37.5%). Upstream r278466
  (7e103d92cc2b, 2016-08-12, D23210) made TargetInstrInfo::shouldSink return true, where up to
  3.9.1 it refused insert_subreg, subreg_to_reg and reg_sequence; a 64-bit zero is a
  subreg_to_reg, not as cheap as a move, so once it may be sunk its edge is broken at any
  probability. 3.9.1's MachineSink.cpp differs from 4.0.0's by the probability test and edits
  without effect (a128/hist/ms_391_400.diff).
- The releases: 0x13c8870's and 0xc11e40's sources compile to the base's bytes under the prebuilt
  3.6.2, 3.7.1, 3.8.1 and 3.9.1 and split under 4.0.0 and 5.0.2 (a128/hist/rel/summary.txt).
- Census over the game region, straight-line liveness from both successors: 15,871 sites keep a
  cheap definition before a branch although it is live on one critical successor only and 4.0.0's
  rules would split the edge (467 in the library, the 3.3 control); at a shared `ret`, 34 sites in
  28 functions. 4.0.0's form at a return (one eax constant and `ret` on a single conditional
  edge): 11 sites in 9 functions, each read: tail calls on the other path, bool returns (an 8-bit
  copy, which the earlier releases split too), switch defaults and even compares; five of them are
  matched rows and stay equal under both backports. The script's wider count of split-looking
  blocks (751) is register copies at joins of several predecessors; twenty read, none the shape.
  No counterexample found.
- Source forms excluded by bytes: a result local, a ternary and the arms swapped, on both
  functions, six compiles: all still split under the unpatched line.
- Two one-rule backports (the probability test removed; shouldSink restored to 3.9.1's text). Over
  the 2,929 matched game rows in 2,634 files no object changes under the first or under both.
  0xc11e40 and 0x7790c0 compile equal under the first alone, 0x13c8870 needs both. The hidden
  option `-machine-sink-split-probability-threshold=0` gives the first backport's objects; no
  option gives the second, so both are patches (D47's reasons).

**Ruling.** Both patches join the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-msinksplit-01-no-probability-split.patch, llvm-4.0.0-msinksubreg-01-subreg-not-sunk.
patch): eight backports with D45's, D46's and D47's. One decision, two patches, because they are
two upstream commits and one function needs both. Round 123A's "shared return" class is closed as
this rule, not a source form. These two are target-independent code generation of late 2016,
where D46's and D47's are X86 rules of 3.7 and 3.8; D6's fingerprints (the trap pair, the merged
constant stores) remain 4.0.0's. Whether a single upstream state holds the whole region is D6's
open question and the next investigation's (every matched row and draft under each prebuilt
release, failures classified).

**Trigger to revisit.** A game function with a cheap constant alone on a block reached by one
conditional edge where neither a tail call, an 8-bit copy nor a switch explains it; or a matched
row that needs either 4.0.0 rule.

## D49. The game compiler's CodeGenPrepare keeps the load test: a select on a compare of a single-use load is a branch (2026-11-10)

**Question.** Three drafts (0x5894e0, 0x92ce60, 0x139eae0) differ from the base in one shape: the
base branches over one `mov` where the game line selects a `cmov`, and each compare has a memory
operand. Round 129A found that the prebuilt 3.6.2, 3.7.1 and 3.8.1 compile all three to the
base's bytes and 3.9.1 and later do not. They had been filed under FoldTwoEntryPHINode and round
123A's comparison class.

**Evidence (rounds 129A, 130A, 131A; scratch a129/, a130/, a131/ under
.claude/handoff/scratch-archive/; the supervisor's whole gate).**

- The rule: isFormingBranchFromSelectProfitable (lib/CodeGen/CodeGenPrepare.cpp) turned a select
  into a branch when its compare has one use and an operand that is a load with one use, "to
  avoid stalls on a load from memory". Upstream r261809 (161dc1c60532, 2016-02-25,
  "[CodeGenPrepare] Remove load-based heuristic", D16836) removed that test and nothing else;
  3.8.1's function text equals the text of r261809's parent (a130/hist/), and 3.3 has the same
  test (lib/Transforms/Scalar/CodeGenPrepare.cpp:1805). First release without it: 3.9.0.
- Census over the game region (a130/cen4/): a compare with a folded memory operand feeding one
  select is a jump over one `mov` at 302 sites and a single `cmov` at 18; a masked memory test
  (an `and` of the load, not a LoadInst operand) is 0 branches against 45 `cmov`s; register
  compares are 1,583 against 9,637. Twenty of the 302 read. The 18: 14 select chains, a reused
  compare, a sext, a combined condition, each a form the test itself leaves a select (the
  reconstructions give the same under 3.8.1 and under the backport), and 0x131f599.
- 0x131f599, the candidate counterexample, sits in FUN_0131f450 beside a heuristic branch. Round
  131A wrote the function (CreateRasterizerState of JsRasterizerState.cpp by its assert strings;
  a131/s5.cpp): under the backport the site compiles to the base's `cmp dword ptr [rax + 0x30],
  2; cmove` and the bool site at +0x50 to the base's branch; under the installed line both are
  `cmov`. In the IR at CodeGenPrepare the site's compare has two uses (two identical selects made
  by the last SimplifyCFG's store speculation, one for the store and one for the value read
  again), so the test does not fire; the bool's has one. The source form is a constructor that
  initialises the register and a creator that sets it through the member (a131, probe_one.ll and
  probe_two.ll). The rule holds there as upstream had it. The function as a whole is not matched
  (five residuals away from the site, linkage among them).
- Source forms excluded by bytes: a result variable, the ternary and the arms swapped on each of
  the three drafts, nine compiles: all `cmov` under the installed line. A choice between `if` and
  `?:` cannot produce a split that follows the operand's kind (load 302 to 18, masked load 0 to
  45).
- One hunk restores the test in 4.0.0's function. Over the 2,932 matched game rows no object
  changes; the three drafts compile equal; no hidden option gives the same objects.

**Ruling.** The patch joins the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-cgpload-01-load-compare-select-to-branch.patch): nine backports. FoldTwoEntryPHINode
(0x5894e0) and the 1/-1 comparison class are closed as this rule where the compare reads memory.

**Trigger to revisit.** A game site where a compare with one use and a single-use load operand
feeds a `cmov`; or FUN_0131f450 matched whole with a source that contradicts the reading above.

## D50. The game region is one module; the libraries are the other (2026-11-11)

**Question.** The game region reaches its own data with direct operands and stores its own
vptrs with the +0x10 folded into the `lea`, where a translation unit compiled alone under the
game line reaches an object another file defines through the GOT (D10's relaxed `lea` and a
load). By round 132B about 800 small functions waited on it: direct reads of shared objects,
folded vptr stores, and the deleting destructors emitted with them.

**Evidence (rounds 124A, 133A, 134A; scratch a124/, a133/, a134/ under
.claude/handoff/scratch-archive/; the gate).**

- The base, by census of every RIP-relative operand by the region of its instruction
  (tools/module_boundary.py, 440,278 operands): the game reaches 53,033 of its data addresses
  only directly and 4,295 of its vptr stores are folded; it reaches the libraries' objects only
  through the GOT forms (24 `lea` sites, 3 library vtables as `lea; add 0x10`) and never
  directly; all 21,974 thread-local accesses are general-dynamic relaxed by the linker (D23),
  none local-dynamic, local-exec or compiled initial-exec; the game region is one CIE run in
  .eh_frame (0x1afa60 to 0x14a8fa0), where the libraries have 637.
- No flag makes a declaration local: an extern object is a GOT load under -fPIC, -fPIE,
  hidden and protected visibility alike (clang gives a declaration no visibility unless it is
  explicit, CodeGenModule.cpp:1039-1041). A definition is local under protected visibility
  (4.0.0 TargetMachine.cpp:137). PIE is excluded by the thread-locals (a definition goes
  local-exec), hidden by the three library vtables and the thread-local model.
- Round 133A built the game's sources as one module in scratch, four ways. The form taken:
  every file to unoptimised bitcode by the front end at -O2, one link, a generated definition
  for every game-side object the sources declare and no file defines yet, one -O2 pipeline and
  code generation. All 2,935 matched game rows equal; the nine linkage witnesses, written as
  plain externs, equal; a library object, a library thread-local, a library vtable and the
  imports keep their GOT and PLT forms. A second optimisation run over per-file optimised
  bitcode loses 8 rows (GlobalOpt deletes stores the unwritten part of the module reads) and
  was dropped. The per-file variant with stand-ins holds the same rows and witnesses but cannot
  give two shapes the base has, which need another file's body: a destructor that keeps only
  its vptr store because a member's empty destructor in another file was inlined (0xcef1f0's
  shape), and a thunk whose callee always returns 1 (`call F; mov eax, 1`, IPSCCP over an exact
  definition, 0x1374750's shape).
- The user, 2026-11-10: the game as one module is accepted, the libraries being the other
  module; a source statement that emits nothing is wrong.

**Ruling.** The gate builds src/game/ as one module (tools/game_module.py, tools/gen_ninja.py,
tools/compile_cpp.sh): each unit to bitcode with `-Xclang -disable-llvm-optzns`; llvm-link
(built from the game compiler's own source, installed beside it in
tools/cc/llvm-4.0.0-src-tools/ by tools/build_llvm.sh); stand-in definitions generated into the
build directory, protected, writable, zero-initialised, with the declared type and alignment,
for the objects config/modules.base.txt gives the game; one -O2 and code generation to
build/base/game/module.o. The game line gains `-fvisibility=protected -ffunction-sections`
(the second so that a call between two functions of the one object keeps its relocation for
the gate). config/modules.base.txt is written by tools/module_boundary.py from the base and
checked by `--check`: one cut per data area, with the exceptions carved out (the CRT's objects,
0x16c82b0 and 0x16c9060, the libraries' three thread-locals, and every object the game reaches
through a RELATIVE GOT slot, 0x14b2060 among them). Nothing is added to a source file. A name
two game files define, and a thread-local a game file defines, are refused by the build.
tools/quick_diff.sh compiles a module of the one file and its stand-ins by default and the
whole module with `--module`; a difference between the two for a function is cross-file
optimisation and is reported with `--both`. D17 stands for an object one file owns. First rows
under it: 0x1373a50, 0xb10d80, 0x13320a0, 0xe030d0, 0x37aa70.

**What it is not.** The stand-ins are the gate's, like the bytes it takes from the base for
unwritten functions (D7): they hold no content, and an optimisation that needs an object's
content (a const table folded) is not reproduced until that object is claimed (D8, D18). The
module is incomplete: a file-local object is judged on the functions written so far, as before.
A thread-local stand-in is emitted at default visibility because 4.0.0 gives a protected
thread-local definition the local-dynamic model where the base has general-dynamic
(TargetMachine.cpp:172; 3.6.2's rule at TargetMachine.cpp:107-117 keeps general-dynamic): the
one-rule backport is open, to be ruled with its census before any game file defines one.

**Trigger to revisit.** A game access to a library object in direct form, or to a game object
through the GOT, that the boundary gets wrong; a matched row whose bytes differ between the
single-file module and the whole module for a reason other than another file's body; a link of
the module that merges two different bodies under one name.

**Addendum, 2026-11-11 (round 156C).** The module is not internalised: it is one module whose
functions have external linkage unless the source says `static`. Evidence over the region
(scratch c156/): 86 directly-called functions whose address is never taken keep a value in rax
that no caller reads, and 6 one in xmm0 (six read by hand: a `mov eax, 1` or `mov al, 1` before
the epilogue, callers that overwrite rax); a function with local linkage would have lost that
return (SCCP.cpp:1676-1680, DeadArgumentElimination.cpp:501 of the compiler's source). The 12
game thread-locals are general-dynamic at all 20,990 game sites and the executable exports
nothing that would have kept them external. An internal rewrite of the gate's module, tried in
scratch, deletes 1,551 matched functions whose callers are unwritten and changes 128. What had
looked like a mark of internalisation is not one: an unused argument is dropped at the call
sites of ANY function whose exact definition the module holds (DeadArgumentElimination.cpp:
242-278), so FUN_00c831d0's first argument is unset at 378 of its 380 call sites once its body
is written. A dropped return value does need local linkage: the nine accessors FUN_00a64740 to
FUN_00a65bd0 are `static` in the source, and a file of src/game/ may hold a static with its
callers from far-apart addresses (the game is one object in the base; a file boundary there is
the tree's own).

## D51. Four more rules of the game compiler: protected thread-locals stay general-dynamic, the scheduler's operand order, the switch condition's width, ReassociateOps' operand order (2026-11-11)

**Question.** D50 left a thread-local stand-in at default visibility because 4.0.0 gives a
protected thread-local definition the local-dynamic model. Rounds 132B and 135B met drafts that
compile to the base's bytes under the prebuilt 3.8.1 and not under 3.9.1 or later.

**Evidence (rounds 138B, 141B, 145B; scratch b138/, b141/, b145/ under
.claude/handoff/scratch-archive/; each patch built alone on the nine-backport source, then
together; the supervisor's whole gate).**

- Thread-locals. Upstream r273921 (8121becac311, 2016-06-27, "Teach shouldAssumeDSOLocal about
  tls"), first in 3.9.0, made getTLSModel treat any non-default visibility as local. The base has
  general-dynamic at all 21,974 thread-local sites and local-dynamic at none (D23, round 124A). A
  protected `__thread` definition is TLSGD under 3.8.1 and under the patch, TLSLD under 3.9.1 and
  the unpatched line. With the patch and protected thread-local stand-ins FUN_00d6a930 is equal
  and every game row holds.
- The scheduling graph. Upstream r269076 (a356bb7fa46d, 2016-05-10), first in 3.9.0, makes
  ScheduleDAGInstrs::buildSchedGraph visit an instruction's defs before its uses; 3.8 took the
  operands in list order, which gives the post-RA list scheduler other dependence edges. The rule
  has no byte form to count; the sweep stands for the census: no matched row changes, and
  0xbe5650, 0x13c8720 and (in the whole module) 0xd41700 compile equal. Post-RA scheduling itself
  runs in the base: turning it off breaks 225 matched rows.
- The switch condition. Upstream r274233 (7c6eab577743, 2016-06-30, D12965), first in 3.9.0, lets
  InstCombine narrow a switch condition to any width; 3.8 narrowed only to a width at least the
  largest legal integer. Census: jump tables indexed by a zero-extended byte less a nonzero
  lowest case are 2 at i32 (0xed8bf8, 0x1304664), a form the unpatched line cannot emit, and 5 in
  i8, each the form an if chain on a char gives under 3.8.1 too. No matched row changes. No draft
  becomes equal by this patch alone (0x12fd360 also needs the layout rule below).
- ReassociateOps. Upstream r262148 (982224cfb8de, 2016-02-27), first in 3.9.0, builds
  (op y, (op x, c1)) as (op (op y, x), c1) where 3.8 built (op (op x, y), c1). Census: the
  member-function pointer's vtable slot is addressed with the pointer's offset as base and the
  vtable as index at 49 sites of the game region and in the other order at none. No matched row
  changes; 0xd332b0 compiles equal.
- Together: all 3,437 matched game rows equal in the module and per file; six functions of the
  module change, all drafts.
- Source forms: none of the four has one (a TLS model, a scheduling order, an integer width
  chosen by the optimizer, an operand order inside the DAG combiner are not spelled in C++); for
  the switch, four spellings were compiled and none gives the base's width.

**Ruling.** Four patches join the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-tlsprot-01, -schedops-01, -switchwidth-01, -reassoc-01): thirteen backports. The
game module's thread-local stand-ins become protected like every other and a game file may
define a thread-local (tools/game_module.py; D50's exception is closed).

**Held, not adopted.** (1) r277187's forward check in MachineBlockPlacement (mbpprob-01): it makes
0x12fd360 equal together with the switch patch and changes no matched row, but it has one
witness, no byte form to census, and six other layout drafts (0x13985e0, 0x13999c0, 0x139a080,
0x845560, 0x1395c30, 0x1395e40) are unchanged by it: it waits for a second witness. (2) No tail
duplication in MachineBlockPlacement (r283934): 0xebbb70 says the base lacks it, 25 guard-and-
latch pairs look like its copies, and 10 pairs of 3 to 5 common instructions, which it cannot
copy and tail merging should merge, stay unmerged by a mechanism not found: conflicting
evidence, held. (3) The min/max canonicalization (r287585): it breaks a matched row and its
witness stays unequal for two more reasons.

**Trigger to revisit.** A game thread-local access in the local-dynamic form; a matched row
that needs 3.9's scheduling order, switch width or operand order; the member-pointer address
with the vtable as base.

## D52. std::function and its lambdas are written as the developer wrote them; an instantiation's vtable is inferred from its claimed slots (2026-11-11)

**Question.** About 500 small functions of the game region are the virtual slots of the standard
library's function implementation objects, one eight-slot vtable per lambda held in a
`std::function`; 11 large functions create them. Rounds 135B to 146C wrote the slots as free
functions on hand-declared classes with one derived vtable row each (D14): 340 rows that way.
That is not the source: the developer wrote a lambda where a `std::function` was wanted, and the
library's header did the rest.

**Evidence (rounds 147A, 148A; scratch a147/, a148/ under .claude/handoff/scratch-archive/).**

- The executable imports `_ZSt19_Xbad_function_callv` (the throw of an empty function object),
  `_ZSt14_Xlength_errorPKc` and `_ZSt11_Xbad_allocv`, each name verified by its NID: the game uses
  the SDK library's `std::function`.
- The data model, from the bytes: 65 implementation vtables, every one of 8 slots and no other
  count: copy, move, call (arguments by reference), target type (returns 0: no type info),
  destroy and free, the complete and deleting destructors, the callable's address. A function
  object is 0x20 bytes of space and the implementation pointer at +0x20, null when empty; the
  implementation is built in the space up to 0x20 bytes and on the heap above; the destructor is
  `if (impl) impl->slot4(impl != &space)`, the call tests the pointer and calls
  `_Xbad_function_call`.
- A header written from those bytes (src/include/functional, with src/include/utility and
  src/include/new; nothing read or copied from any vendor's library) and three lambdas written
  in their creating functions compile slots 2 to 7 of their vtables to the base's bytes (147A);
  13 vtables are migrated in the tree with every re-pointed row equal in the gate (148A). Slots 0
  and 1 differ in one thing, the null test after operator new (a compiler rule under
  investigation, round 149B's opnew-01), and are not claimed until it is ruled.
- Three facts of the source the bytes force: the callable sits in a holder of its own (an empty
  lambda's copy is one byte); the implementation holds an allocator with a user-provided copy
  constructor and destructor; the implementation is copied by its implicit copy constructor.
- Folding: 4 of the 65 vtables have slots the linker folded with other functions; the other 61
  keep byte-identical slots apart. D15's one name per address covers the folded ones.

**Ruling.** (1) src/include/functional is the tree's `<functional>`: `std::function`,
`std::allocator` and the `_X` helpers are facts (the imports); every internal name is ours and
carries the derived-name marker. (2) A lambda is written as a lambda in the function that
creates it; that function may stand in the tree as an unclaimed draft with a NONMATCHING note
while the lambda's functions are claimed, each proven on its own bytes. (3) A row for an
instantiation is `FUN_<addr> <unit> <the compiler's mangled symbol>`. (4) An instantiation's
vtable takes no hand-made row: tools/base_elf.py resolves it as the one base vtable that holds
every claimed row of the instantiation in its slot, once slot 0's row is claimed and that
function stores the vtable's address point; until then nothing may reference the vtable, and
`tools/vtable_names.py --check` lists it as pending and fails on any disagreement of slots.
(5) tools/rename_rows.py rewrites the symbol column when an enclosing function is renamed or a
unit's lambdas are renumbered, accepting only the one assignment under which every row compares
equal. (6) A slot is claimed only after `tools/quick_diff.sh --both`: the whole module is the
measure (two single-file results in round 148A were wrong against it). (7) The 340 rows of the
earlier form and their D14 rows are migrated vtable by vtable as each creating function's file
is written; none is added in the old form.

**Trigger to revisit.** An implementation vtable with a slot count other than eight; a function
object whose layout contradicts the header; a vtable two instantiations both claim.

## D53. Four more rules of the game compiler: operator new's result, a new-expression's alignment, DSE's trim, X86FixupBWInsts (2026-11-11)

**Question.** The copy and move slots of the std::function implementation objects (D52) keep a
null test after operator new that the game line deletes; rounds 146C and 147A met it
independently, and round 146C met two more shapes: an unaligned zeroing store right after
operator new where the line stores aligned, and a byte load in a loop kept as `mov al` where
the line widens it.

**Evidence (rounds 147A, 149B, 151B; scratch a147/, b149/, b151/ under
.claude/handoff/scratch-archive/; each patch built alone, then together; the supervisor's
whole gate).**

- Operator new. Upstream r256787 (2016-01-04, first in 3.8) replaced isKnownNonNull's test for
  an operator new call that may be the builtin (a new-expression) with a nonnull attribute on
  the declaration, so every call loses its null test. Measured on a probe: 3.7.1 keeps the test
  after a direct call and folds it after a new-expression; 3.8.1 and 4.0.0 fold both; the patch
  gives 3.7.1's result. Census: `test rax, rax` follows 156 calls of `_Znwm` in the game region,
  every one branching to `_Xbad_alloc` (130 of them std::function's copy and move slots), a form
  the unpatched line cannot emit; 2,110 calls are untested. The nothrow forms are not imported.
  No matched row changes; the three examples' slots 0 and 1 compile equal.
- A new-expression's alignment. Upstream r283789 (2016-10-10, first in clang 4.0) takes the
  storage of a global operator new as aligned to min(16, the type's size). Census: 142 call
  sites store a zeroed vector register at offset 0 of the result, all unaligned, none aligned;
  every one of the 34 zeroed aligned stores after a call lands in an object whose size is a
  multiple of 16 (vector members, aligned by their type).
- DeadStoreElimination. Upstream r267197 (2016-04-22, first in 3.9) shortens a memset at its
  start; 3.8 at its end only. Census: 32 zeroing 16-byte stores are rewritten in their first 8
  bytes at once, which the trim would have cut; the search for a zeroing run the base does
  shorten at its start found 47 candidates, each explained by a constructor storing fields one
  by one. Its limit, stated: where a memset covers exactly the fields the two give the same
  bytes, so the search can only fail to find a counterexample. Alone the patch changes no
  function of the module; with the alignment patch 0x137c3e0 compiles equal (it needs both).
- X86FixupBWInsts. The pass was added off in r260572 and turned on in r265830 (2016-04-08), both
  first in 3.9. Census by the pass's own conditions (control flow, natural loops and forward
  liveness rebuilt from the bytes): 802 `mov r8, m8` lie in an innermost loop with the 32-bit
  register dead after the load, and 1,004 `mov r16, r16` have a dead upper half: sites the pass
  rewrites. A sample of 40 byte loads read: 35 provably meet the conditions, 4 undecided (an
  argument register reaching a call), 1 in an outer loop (the pass skips it), none live. The
  hidden option gives the same module as the patch. No matched row changes; 0x47de10 compiles
  equal.
- Together with every earlier backport: all 3,523 matched game rows equal.
- Source forms: none of the four has one (a null test the source writes is kept or deleted by
  the optimizer; an alignment the front end assumes; a store the optimizer trims; a move the
  back end widens).

**Ruling.** Four patches join the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-opnew-01, -newalign-01, -dsebegin-01, -fixupbw-01): seventeen backports.

**Held, not adopted.** SimplifyCFG's sinking through an end block with a conditional arc
(r280364, 2016-09-01, first in 4.0; sinkcond-01): it makes 0xf170d0 equal with every row equal
and keeps r279460's sinking that the matched 0x1393600 needs, but its byte census is not done.
**Not a compiler rule.** The order of a switch's compares follows the order of the arms in the
source (the fall-through rearrangement after the probability sort, SelectionDAGBuilder.cpp:8970;
every release from 3.6.2 to 9.0.0 agrees): 0x92ce20 is equal with `default:` written first.

**Trigger to revisit.** A game call of operator new whose null test the source must have and
the base lacks; an aligned zeroing store at offset 0 of a new's result in an object not a
multiple of 16; a zeroing run the base shortens at its start that field stores do not explain;
a `movzx r32, m8` in an innermost loop that only the pass makes.

## D54. SimplifyCFG sinks through two unconditional arcs only; D26's nop on the game line (2026-11-11)

**Question.** Two things. (1) Drafts of rounds 143B, 144A and 157A keep, in the base, a store at
the end of each of two arms (`mov [x], 1` and `mov [x], 2`) where the game line stores once in a
block of its own, the immediate chosen by a phi. (2) D26 (2026-10-27) ruled that the PS4 compiler
follows every call to `__stack_chk_fail` with one `nop` and patched the library line; the game
line was left for the day it was a source build (D45) and was never patched: a game function with
a stack canary ended one byte short of the base.

**Evidence (rounds 151B, 154B, 159C; scratch b151/, b154/, sspnop/ under
.claude/handoff/scratch-archive/; the supervisor's whole gate).**

- Sinking. Upstream r279460 (2016-08-22) rewrote SimplifyCFG's SinkThenElseCodeToEnd to sink when
  the instructions differ in an operand, through a phi; the base has it (D6's addendum: the
  matched 0x1393600). Upstream r280364 (88cad7e5cf, 2016-09-01, "Handle tail-sinking of more than
  2 incoming branches", first in 4.0) lifted its restriction to an end block with exactly two
  unconditional predecessors, splitting the unconditional arcs into a `.sink.split` block when a
  conditional arc also enters. Census, control flow rebuilt from the bytes: 104 joins of the game
  region entered by a conditional arc keep two stores of different immediates at the arm ends,
  which r280364 would sink; 107 more with three or more such arms and no conditional arc, its
  other half, also unsunk. The split form with an immediate in every arm occurs once (0x69600a in
  FUN_00691910: two stores merged into one 64-bit immediate), where `x = c ? A : B;` then a store
  gives it with no sinking; the other 176 split-looking sites store a loaded or computed value,
  which a ternary or a shared tail gives. With the patch 0xf170d0 and the call slots 0x8b0700,
  0x8b0eb0 and 0x8afc90 compile equal and no matched row changes.
- The nop. D26's census stands: 5,981 of 5,981 calls of the stub in the game region are followed
  by 0x90, 5,899 game functions end with it. A probe under the unpatched game line ends at the
  call. In 4.0 the failure call is a libcall of the stack protector's lowering (an external
  symbol), where 3.3 called the declared function: the first port of the library's hunk tested a
  global only and emitted nothing (found by the probe on the installed compiler before anything
  was committed); the patch tests both. With it the probe ends `call; nop` and 0x1354ee0 compiles
  equal. No matched game row carried a canary, so none changes.
- Source forms: for the sinking, the arms' operand order was corrected first (`yes == selected`,
  as the compare's operands show) and the two stores remained sunk under the unpatched line in
  every arm order; the nop has none.

**Ruling.** Two patches join the game line's 4.0.0 source build (tools/patches/
llvm-4.0.0-sinkcond-01-two-unconditional-arcs.patch, llvm-4.0.0-sspnop-01-stack-chk-fail-nop.
patch): nineteen backports. The second executes D26 for the game line.

**Trigger to revisit.** A game join entered by a conditional arc where two arms' stores of
different immediates are sunk into a block of their own and no ternary explains it; a call of
`__stack_chk_fail` not followed by the nop.

## D55. The game line stores stack arguments into a reserved call frame: X86CallFrameOptimization off (2026-11-11)

**Question.** Round 173C's draft 0x98eb90 passes three arguments on the stack. The base reserves
the frame (`sub rsp, 0x20`) and stores to `[rsp]`; the installed game compiler pushes them
(`X86CallFrameOptimization`, lib/Target/X86/X86CallFrameOptimization.cpp of 4.0.0). No source
form chooses between a push and a store of an outgoing argument.

**Evidence, over the region.** (1) The base: inside the 19,735 functions of
`config/functions.base.txt`, the game region holds no push of an immediate and no push of a
memory operand (the library region holds 18; every other such push in the disassembly, 6,754,
lies outside any function, in data). (2) The build: the gate's game module compiled by the
installed compiler holds 8 such pushes. (3) With `-mllvm -no-x86-call-frame-opt` (the pass's own
upstream option, line 42 of that file) the module sweep is identical row for row and draft for
draft to the sweep without it (3,822 rows and 178 drafts of round 176B's lists), so no matched
row depends on the pass; 0x98eb90's frame becomes the base's. (4) The prebuilt 3.8.1 release
stores, 3.9.1 and 4.0.0 push (round 173C's probe): the base agrees with the older behaviour, as
in D47, D48 and D54.

**Decision.** `-mllvm -no-x86-call-frame-opt` on the `src/game/` line of
`config/flags.base.txt`. A per-prefix flag, not a patch: the option is upstream's and turns off
exactly the pass in question. The library line (3.3) has no such pass for x86-64 and is not
changed.

**Not shown.** Pushes of a register as an outgoing argument were not counted separately from
prologue pushes. The upstream revision that enabled the pass for x86-64 between 3.8.1 and 3.9.1
was not identified.

**Trigger to revisit.** A game function of the base that pushes an outgoing argument.

## D56. A compiler-named internal function is claimed under its unit's own spelling (2026-11-11)

**Question.** The gate builds the game as one module (D50). Ten units define
`__cxx_global_array_dtor`, the name clang gives an array's destroy helper
(lib/CodeGen/CGDeclCXX.cpp, generateDestroyHelper, of 4.0.0); the link renames all but one by a
counter over the whole link (`.38` to `.46` for the leaf units' helpers in the module object),
and `tools/match_check.py` refused a row on such a name. The source cannot rename it.

**Decision.** A row for a compiler-given internal function (`game_module.COMPILER_LOCAL`) names
it as its unit does: the symbol in the unit's own IR and single-file object, which depends on
that unit alone (clang numbers `.N` inside the unit). The gate maps it to the module's symbol by
two facts the unit's IR and the module object both state
(`match_check.compiler_local_aliases`): what it reaches (the unit's own uniquely named internal
objects, a non-empty set equal on both sides) and who reaches it (every stably named function
of the unit that references it references the candidate). Exactly one candidate must satisfy
both and no other compiler-named function of the unit may reach the same set; otherwise the row
is refused with the fact that failed. `tools/layout_link.py` places the row under the proven
symbol and resolves the owner's reference through it.

**Evidence.** Round 177A: every one of the 23 helpers claimed has one proven candidate; with two
aliases swapped a helper compares 16 of 16 bytes equal but its target fails (the base refers to
0x581ea90, the source to 0x581eaa0) and the owner's reference resolves to the wrong row; the
gate's row count was 6,698 before and after the tool change; a developer-named colliding static
(`_ZL11_mm_set1_psf`) is still refused.

**Excluded.** A module suffix written by hand in the row (it changes when a unit is added);
renaming internal names in the bitcode before the link (rewriting the compiler's output); the
order of the owner's references alone (order is not a proof); the same path for developer-named
statics (D50's addendum: the source can name them).

**Extension (round 181A).** `COMPILER_LOCAL` also covers `__cxx_global_var_init[.N]` and
`_GLOBAL__sub_I_<file>`. What a function reaches is followed through the compiler-named
functions it calls; an initializer the pipeline inlined is passed through to its referrer; twins
are compared within one kind of name; a `_GLOBAL__sub_I_` is proven by being a target of the
module's constructor table (`.ctors` on x86_64-scei-ps4). Within one unit `.N` comes from one
counter shared by initializers and helpers, so a row takes its `.N` from the unit's symbols,
never by counting. First rows: the 25 helpers of twenty static-initializer files
(FUN_00685a40's file and nineteen others); the fault test (two helper aliases swapped: 100 of
100 bytes equal, target wrong, base 0x5829730 against 0x58296a0) was rerun for the new names.

**Trigger to revisit.** A compiler-named function that reaches no uniquely named object of its
unit, or two that reach the same set.

## D57. A header's namespace-scope static: one name in the header, one checked address per unit (2026-11-11)

**Question.** 325 of the game's 332 per-file static initializers begin with the same nineteen
16-byte stores: a math header's `static const` vector constants, constructed into each file's
own copies. The tree names a file-local object by its address (D17); a header static has one
name and a different address in every unit, in 123 different .bss orders.

**Decision.** The object is written once in the header under its derived name
(`src/include/tlg_game_vector.h`: class Vector4, nineteen objects in the base's order). Its
per-unit address is data: `config/header_statics.base.txt`, `<tu> <symbol> 0x<addr>`, one row
per unit and object. `tools/match_check.py` resolves a function's reference to the unit's copy
to `D_<row address>`, then checked like any `D_<hex>`. In the whole module the copy is proven,
not read from the link's `.N`: every function of the unit that references it references one and
the same candidate, and no other unit's proof gives that candidate. A unit with no row, or an
unproven copy, fails the function with the row it needs and where the base's field points.
`tools/layout_link.py` checks every row (the unit proves the copy, the address lies in .bss, no
two rows share one). A file's `_GLOBAL__sub_I_` whose IR reaches no uniquely named object is its
own alias when no other unit defines the name and `.ctors` points at it (D56).

**Evidence.** Round 189A: twelve units, 228 rows, every block store's target verified in both
builds; with two rows swapped, two wrong targets (the base's 0x58b65f0 against 0x58b6600 and
the reverse); with a row dropped, the refusal names the row and the base's field; the gate's
count 6,849 before and after the tool change.

**Excluded.** A `D_<hex>` per unit through the preprocessor (the header would carry each unit's
facts); one `extern` shared object (the base has 325 copies, each stored by its own unit); a
block base address with a fixed layout (123 orders); the nineteen definitions copied into every
file; renaming internal names before the link (D56's exclusion); the link's `.N`.

**Trigger to revisit.** A copy read only through a function the module shares between units,
which no function of the reading unit can prove.

## D58. LoopStrengthReduce counts an immediate once per run of equal offsets: r278927's cost not taken (2026-11-11)

**Question.** 53 array-destroy loops of the game (ten or more names) exit on the add's flags
with a -4 displacement (`add rbx, -4; jne`); the installed compiler compares (`cmp rbx, -4`)
from a zero-displacement base.

**Evidence.** Round 185A: nine source forms of the element's destructor all give the compare;
the prebuilt 3.9.1 gives the base's form, 4.0.0 and 5.0.2 do not. Round 186B: the deciding
change is r278927 (llvm-project 7a79422536d8, 2016-08-17, first release 4.0), which removed
`LSRUse::Offsets`, so `Cost::RateFormula` adds an immediate's cost once per fixup instead of
once per run of equal offsets. Taken back in the cost alone: the module sweep is equal row for
row and draft for draft to the installed compiler's (3,923 of 3,973 resolvable rows in both),
and 12 of the 53 loops compile to the base's bytes where none did; the supervisor's own sweep
of the two patches of D58 and D59 together gave the same (s190: `cmp $-4` loops 12 before, 0
after).

**Decision.** `tools/patches/llvm-4.0.0-lsroffsets-01-immediate-once-per-offset-run.patch`.
The rest of r278927 stays. The patch reproduces the Offsets list's rule over the fixups in
their order; 3.9 also appended to that list when uses were merged, a path not reproduced.

**Not explained.** The base unrolls a list of nine names and loops at ten; every release from
3.8.1 to 4.0.0 unrolls ten and eleven as well (loop cost 15; the base's boundary needs 17 or
18, or a limit in (119, 132]). Open; 37 of the 53 loops also wait on lists not yet written.

**Trigger to revisit.** A game loop whose exit is the compare form where the offsets of its
address uses are equal.

## D59. MOVD and MOVQ between general and vector registers carry no execution domain: r288902 not taken (2026-11-11)

**Question.** Every block initializer of D57 builds its lane mask with `mov eax, -1; vmovd
xmm2, eax; vmovaps [mask], xmm2`; the installed compiler stores with `vmovdqa`. No source form
changes the domain of the store.

**Evidence.** In the game region a `vmovd` of a general register into a vector register is
followed directly by a `vmovaps` store 376 times and by a `vmovdqa` store once (the
supervisor's count over the disassembly; round 189A's count by next use: 456, 42 `vmovups`, 1).
r288902 (llvm-project 8893bd95f015, 2016-12-07, first release 4.0) put six groups of
X86InstrSSE.td in SSEPackedInt; the prebuilt 3.6.2 to 3.9.1 give `vmovaps`, 4.0.0 and 5.0.2
`vmovdqa`. With that file's part of the commit taken back the module sweep is equal row for
row and draft for draft to the installed compiler's, and the twelve initializers in the tree
store with `vmovaps` (12 `vmovdqa` stores before, 0 after).

**Decision.** `tools/patches/llvm-4.0.0-movddomain-01-movd-movq-default-domain.patch`: the
commit's X86InstrSSE.td hunks reversed exactly. Twenty-one backports with D58's.

**Trigger to revisit.** A game `vmovdqa` or `vpxor`-family instruction that only the integer
domain of a preceding movd or movq explains.

## D60. A conditional branch's uses give no edge to the scheduling region's exit: r286544 not taken (2026-11-11)

**Question.** 0x83fef0 stores a value and then tests it (`mov [rbx+0x554], eax; test eax, eax;
jne`); the installed compiler lifts the test above the store. No source form reaches it: the
machine code is the same in 3.9.1 and 4.0.0 until the post-RA list scheduler.

**Evidence.** Round 192B: every game draft compiled alone under the prebuilt 3.8.1 and 3.9.1;
0x83fef0 and 0x1496a80 are equal under both and first differ from 4.0.0 at that scheduler. The
change is r286544 (llvm-project 325cd2c98ab6, 2016-11-11, first release 4.0): the branch's
uses get an edge to ExitSU and macro fusion walks ExitSU's predecessors and zeroes the fused
edge's latency. Both code hunks taken back: every matched row's line identical to the installed
compiler's (3,965 of 4,010 resolvable rows in both), and 0x83fef0, 0x1380640, 0x1380850,
0x1496a80 equal; the supervisor's own build of the unconditional form and sweep gave the same
(s194).

**Decision.** `tools/patches/llvm-4.0.0-condjumpdeps-01-no-exit-edge-for-branch-uses.patch`.
The commit's signature changes stay.

**Trigger to revisit.** A game block where the flag setter is lifted above an independent
store or load before its conditional branch.

## D61. Block placement duplicates no tail: `-tail-dup-placement=false` (2026-11-11)

**Question.** D51 held r283934 (tail duplication during MachineBlockPlacement, first release
4.0) on conflicting evidence: 0xebbb70 said the base lacks it, 25 guard-and-latch pairs of the
base looked like its copies.

**Evidence.** Round 192B: with the pass's own option off every matched row's line is identical
and four drafts become equal (0x4a2c80, 0x8455a0, 0xebbb70, 0xecc810). Round 194B: none of the
25 pairs, and none of the 10 longer unmerged pairs D51 names, lies in a matched row or a draft;
the two drafts that show the base's merged tests need the option off; placement duplication
copies at most two instructions (MachineBlockPlacement.cpp:139-144 of 4.0.0), so it cannot
have made the 10 longer pairs: whatever keeps those unmerged would keep the 25 unmerged too.

**Decision.** `-mllvm -tail-dup-placement=false` on the `src/game/` line of
`config/flags.base.txt`: the pass's upstream option, a per-prefix flag as in D55.

**Not explained.** The 35 pairs the branch folder's tail merging would merge and the base
keeps apart; no function holding one is written yet.

**Trigger to revisit.** A game function, written whole, whose base bytes hold a two-instruction
tail copied into predecessors that only placement duplication produces.

## D62. The anti-dependency breaker skips a def of a kept register: r270935 not taken (2026-11-11)

**Question.** 0xdb00e0 and 0xdafdc0 load the script's pc into r8d and edi; the installed
compiler uses esi. Their notes blamed the allocator; round 194B showed the allocation is the
same and the register is renamed after it, by the post-RA scheduler's critical
anti-dependency breaker.

**Evidence.** Equal under the prebuilt 3.8.1 only. r270935 (llvm-project 05aeeb5cf19e,
2016-05-26, first release 3.9) made ScanInstruction process a def of a register in KeepRegs
instead of skipping it. With that hunk reversed exactly (round 196B): no matched row's line
changes, both functions equal the base, and they are the only two of the module's 4,679
functions that change. `-break-anti-dependencies=none` and `=all` leave both unequal.

**Decision.** `tools/patches/llvm-4.0.0-antidepkeep-01-kept-register-def-skipped.patch`.
Twenty-three backports with D60's. This is the first rule where the base agrees with 3.8 and
not 3.9; D6's addendum (the base is a fork, not a release) stands.

**Held beside it (round 196B), one partial witness each:** clang r282453 (an array
subscript's index emitted before its base: 0xc19ab0, 1 of 23 to 5 of 24, one function of 4,680
changed), r276008 (`returned` inferred on an argument: 0xeeac70, 0 of 32 to 17 of 22, one
function changed), and a condition with no upstream state (D49's load test not applied to a
floating-point select: 0x1395c30 and 0x1395e40 equal, no row changed). Each waits for a second
witness.

**Trigger to revisit.** A post-RA rename in a game function that only r270935's bookkeeping
gives.

## D63. A multi-bit mask compared with itself stays `and; cmp`: r268858 not taken (2026-11-12)

**Question.** 0x968760 tests `(x & 3) == 3` with `and; cmp`; the installed compiler emits
`andn` and tests the result against zero. No source form selects between the two.

**Evidence.** Round 202B's census of the game region: `and C; cmp C` with a multi-bit constant
at 245 sites (32 in the library); of the 98 `andn`, 96 produce a value and the two that feed a
branch (0x1301214, 0x130147c) have a variable mask: no `andn` compare with a constant mask
exists. 0x968760 is equal under the prebuilt 3.8.1 and uses `andn` under 3.9.1 and 4.0.0. The
change is r268858 (llvm-project c2751e7050b2, 2016-05-07, first release 3.9), the and-not
branch of simplifySetCCWithAnd. Taken back: no matched row's line changes and one function of
the module's 4,955 changes, the witness (2 of 37 to 33 of 35; what remains is a spill placed
before a copy, another rule).

**Decision.** `tools/patches/llvm-4.0.0-andncmp-01-no-and-not-compare.patch`. Twenty-four
backports. With D62 this is the second rule where the base agrees with 3.8 against 3.9.

**Held beside it (round 202B).** The loop-preheader protection of CodeGenPrepare
(d3fb38cae522, first release 3.9; its own option `-disable-preheader-prot`): 0xdd2290 is equal
without it and 0x4f46c0 fits, but 0xdacb80 shows a kept preheader holding a copy, and the base
has both forms (1,872 loops with the zero after the guard, 387 above it): held until 3.8's
rule is shown to predict both.

**Trigger to revisit.** A game `andn` whose result is only compared with zero and whose mask is
a constant.

## D64. GVN's scalar PRE reports only its last instruction's change: r253518 not taken (2026-11-12)

**Question.** 0x307330 and 0x402110 keep `add rax, 0x40` before a store; the installed compiler
folds the constant into the store's address.

**Evidence.** Round 208B's table of 253 drafts compiled alone: both are equal under the
prebuilt 3.7.1 only. The first pass that differs is GVN; r253518 (llvm-project adb4057a153a,
2015-11-18, first release 3.8) changed performPRE's `Changed = performScalarPRE(...)` to
`Changed |=`, so a further round runs when an earlier instruction of a block was changed. With
the assignment restored: no matched row's line changes, both functions equal the base, and
they are the only two of the module's 4,998 functions that change (the worker's sweep and the
supervisor's own with the unconditional form: s210). The rule changes how often an IR pass
repeats, so it has no instruction form to census.

**Decision.** `tools/patches/llvm-4.0.0-gvnpre-01-pre-last-change-only.patch`.

**Trigger to revisit.** A game function whose bytes need GVN's further PRE round.

## D65. The rewritten loop exit test truncates the induction variable: r278421 not taken (2026-11-12)

**Question.** 0xd49e00's loop compares its counter at 32 bits (`cmp r8d, ecx`); the installed
compiler compares at 64 (`cmp r8, rcx`). The test is one IndVarSimplify writes (linear
function test replacement), not the source's.

**Evidence.** Equal under the prebuilt 3.7.1 and 3.8.1. r278421 (llvm-project dbcfea98115b,
2016-08-11, first release 4.0) extends the trip count when that is provably equivalent;
earlier releases always truncated the induction variable. Taken back: no matched row's line
changes, 0xd49e00 and 0x470400 equal the base, six functions of the module change (both
sweeps as in D64). Census by a crude form (a 64-bit increment followed by a compare of the
same variable): 1,607 at 32 bits against 828 at 64 in the game region; a 64-bit count is also
legitimate, so the census does not decide alone.

**Decision.** `tools/patches/llvm-4.0.0-lftrwidth-01-exit-test-truncates-iv.patch`.
Twenty-six backports with D64's.

**Held beside them (round 208B).** The switch-weight series r246104, r246129, r246522 (first
release 3.8: the jump table's range check weighted 20 to 80 instead of evenly): three drafts
equal, twelve functions changed, no row changed, but the tested hunk approximates 3.7's weight
of the default edge: held until the three commits are reversed exactly. r249378
(TwoAddressInstructionPass) is refuted by the matched row 0xbe5650. r259673's chain edge from
a non-aliasing store to an unknown load (0x968760's remaining difference): census 5 against 3:
held.

**Note on D58 (round 201A).** D58's trigger fired once (a name-pair list's destructor exiting
on the add's flags in the build where the base compares) and was resolved by a source form:
the count and the entries held in one member instead of two gave the same optimised IR up to
use-list order, and LoopStrengthReduce's choice follows use-list order. No compiler change.

**Trigger to revisit.** A game loop whose rewritten exit test compares at the induction
variable's width where the count is narrower.

## D6, third addendum. The line re-measured over the whole module: it stays; the base is a 3.7-era code generator with a few later changes (2026-11-12)

**Measurement (round 212B).** The whole game module built as the gate builds it by each
prebuilt release (3,691 units, none rejected; the gate's stand-ins unchanged), every matched
row and draft compared. Rows equal of 4,135: the installed line (4.0.0 with twenty-six
backports) 4,087; 3.7.1 3,888 as built and 4,023 once the PS4 settings it lacks are counted in
(the trap after a noreturn call 95 rows, D26's nop 22, no vzeroupper 10, both 8); 3.8.1 3,853
and 3,890; 3.9.1 3,702; the prebuilt 4.0.0 3,699. Drafts equal of 257: installed 5, 3.7.1 20,
3.8.1 9, 3.9.1 4, 4.0.0 2. No row is equal under a release and not under the installed line.
After the PS4 settings 3.7.1 still lacks eight behaviours the base has (58 rows): list-ilp's
register-pressure order r282836 (4.0; 20 rows), the array-destroy helper's function attributes
(clang 3.8; 24), SimplifyCFG's sinking r279460 (4.0; 3), an aligned vector move (3.8; 5),
constant store merging (3.8; 3), r249378 (3.8; one row), two singles. Every backport's witness
is equal under the release the backport restores.

**Decision.** The line stays LLVM 4.0.0 with backports: it holds 64 more rows than 3.7.1 with
every PS4 setting ported, and a 3.7.1 line would need forward ports of two 4.0 passes. But the
base's compiler is, by every count, a 3.7-era code generator with a small number of later
changes, so the method is fixed accordingly: a draft that is equal in the prebuilt 3.7.1's
module and not under the installed line names an upstream change between 3.7 and 4.0 to take
back, found in the public history, reversed exactly, swept over the module (no row changed),
and adopted on an equal witness. D66 to D70 are the first decisions made on that footing.

## D66. A jump table's range check takes BranchProbabilityInfo's weights: r246104 and r246522 not taken there (2026-11-12)

**Evidence.** 0x13985e0, 0x13999c0, 0x139a080 are equal under 3.7.1 only. 3.7 adds the range
check's two edges with no weight, so they take BranchProbabilityInfo's; the 2015 series (first
release 3.8) weights the table by its cases and shares the default's weight out. The exact
reversal for the range check alone (round 210B, built and swept in its unconditional form): no
matched row's line changes, the three functions equal the base and are the only three that
change. Census of which side falls through: the base 315 table against 111 default; the
module 4 and 0 before, 1 and 3 after.

**Decision.** `tools/patches/llvm-4.0.0-switchjt-01-range-check-bpi-weights.patch`. The
series' other parts stay: the unhandled-sum change reproduces 3.7.1's counts on four drafts
without making one equal (held); the bit-test and pivot parts change nothing in the module.

## D67. A sign-extended add is not widened at instruction selection: r250560 not taken (2026-11-12)

**Evidence.** The base keeps `inc eax; cdqe` at 108 sites of the game region (one-sided
census). 0xb34440 and 0xb34470 are equal in the 3.7.1 module and first lost in 3.8.1's, with
the same IR in both; r250560 (bbd524496ccf, 2015-10-16, first release 3.8) promotes
sext(add nsw) in X86's DAG combine. Taken back: no row's line changes, both equal, four
functions change.

**Decision.** `tools/patches/llvm-4.0.0-sextadd-01-no-sext-add-promotion.patch`.

## D68. BasicAA's all-positive-offsets rule is absent, as in 3.7: r246502 not taken (2026-11-12)

**Evidence.** 0x13883d0 reloads a count after a store to entries[count]; equal in the 3.7.1
module, first lost in 3.8.1's at the first InstCombine. The rule was in 3.6 (r221876),
reverted for 3.7 (r245394) and reapplied for 3.8 (r246502, 5989bc6f4161, 2015-08-31). Its use
in aliasGEP taken back: no row's line changes; the witness equals the base and is the only
function that changes. One witness: adopted on D6's third addendum (the base agrees with 3.7
where 3.7 and 3.8 differ and no row says otherwise).

**Decision.** `tools/patches/llvm-4.0.0-baapos-01-no-allpositive-noalias.patch`.

## D69. No chain edge from a spill-slot store to an unknown load: r259673's edge not taken (2026-11-12)

**Evidence.** 0x968760's last difference after D63 is a spill placed before an independent
copy by the post-RA scheduler; equal in the 3.7.1 and 3.8.1 modules. r259673 (ac29f01788e3,
2016-02-03, first release 3.9) rewrote ScheduleDAGInstrs' memory dependencies; the narrow
rule taken back is the chain edge from a store to a non-aliasing stack slot to a later load of
unknown memory. With it: no row's line changes, 0x968760 and 0xedede0 equal, six functions
change, none away from the base. The census of the exact shape is two-sided (five copy-first,
three spill-first), and none of the three spill-first sites is in a function the tree holds.

**Decision.** `tools/patches/llvm-4.0.0-sdichain-01-no-spill-store-chain-edge.patch`.

**Trigger to revisit.** One of the three spill-first sites (0x4c0fa0 among them) written whole
and unequal only in that order.

## D70. Block placement keeps 3.9's forward check: r277187 not taken (2026-11-12)

**Evidence.** D51 held this (mbpprob-01) for a second witness. 0x12fd360 is equal in the 3.7.1
module; with 3.9's three lines restored in hasBetterLayoutPredecessor no row's line changes,
0x12fd360 equals the base and two functions change. D51's other layout drafts are explained
elsewhere (three by D66) or are equal under no release, so the second witness is the
whole-module measurement of D6's third addendum, not another function.

**Decision.** `tools/patches/llvm-4.0.0-mbpfwd-01-forward-check-as-3.9.patch`. Thirty-one
backports with D66 to D69's.

**Held beside these (round 214B).** r271602 (InstSimplify after the late LICM, first release
3.9): 0x1af9d0 equal, but 0xdacb80 moves away (16 to 4 of 78). r243831 with r288365 (a
zero-masking `and` kept instead of a blend): no draft becomes equal. The loop-preheader
protection: two drafts toward, 0xdacb80 away. r282836 taken back is REFUTED (18 rows): the
base has it, so 0xbb4af0 stays a draft.

## D71. After a commute the two-address pass tests the operand tied before it: r249378 not taken (2026-11-12)

**Question.** 0xcef1b0 and 0x1393620 have a `lea` where the installed compiler keeps an `add`;
the matched row 0xbe5650 has two `add`s that r249378's absence would turn into `lea`s, so
round 208B refuted the reversal.

**Evidence.** Round 216B: for both shapes the first pass that differs between the prebuilt
3.7.1 and 3.8.1 is the two-address pass and nothing before it; r249378 (2c4068f40966,
2015-10-06, first release 3.8) re-samples the tied operand after a commute; 3.7 tests the
operand tied before it and converts the commuted `add` to a `lea`. 3.7.1 gets 0xbe5650 wrong
as the tree wrote it (a byte pointer plus an offset) and right when the block's relative
offsets are read as such data is read: each offset added to the block's address as an integer,
offset first: that form is equal under 3.7.1, 3.8.1 and the installed line with and without
the reversal. So the row's old text matched only through a 3.8 behaviour the base lacks.

**Decision.** `tools/patches/llvm-4.0.0-twoaddr-01-no-resample-after-commute.patch`, and
`src/game/unknown/leaf_00be5650.cpp` rewritten in the same commit (a row's text changed, the
row kept). Thirty-two backports. 0xcef1b0 and 0x1393620 become equal; fifteen functions of the
module change; no other row changes.

**Held beside it (rounds 216B, 218B).** The loop-preheader option and r271602: 0xdacb80's two
preheader blocks in the base are the installed line's, block for block. r259736 taken back:
the base has it. A sinking rule in which an operand already sunk still counts as a PHI (no
upstream state): it gives 0xdacb80's three address blocks and loses its preheader copy. D49's
load test not applied to an FP select with a +0.0 arm (no upstream state; the census of the
base is undecided for that arm; "not for an FP select" and "not when both arms are constants"
are both refuted).

**Trigger to revisit.** A game `add` of a commuted two-address instruction that only the
re-sampled operand keeps from becoming a `lea`.

## D72. A jump table needs 40% density: `-jump-table-density=40` (2026-11-12)

**Question.** 0x12fd240 switches over 13 cases in a range of 52; the installed compiler makes
one 52-entry table (25% dense); the base makes a table for the dense part only (8 of 20
values) and compares for the rest.

**Evidence.** The base's 468 jump tables by density (cases over entries, the most common
target taken as the default: an approximate count, round 219C's census repeated by the
supervisor): 7 below 40%, 24 from 40 to 50%, 40 from 50 to 60%, 293 full: a floor at 40%,
where LLVM 4.0.0's default minimum is 10% (`jump-table-density`, SelectionDAGBuilder.cpp:93;
its own value for functions optimised for size is 40) and 3.6.2's lowering requires 40%. With
the option at 40 the module sweep is identical row for row and draft for draft to the
installed line's (s223: 4,219 of 4,268 resolvable rows in both).

**Decision.** `-mllvm -jump-table-density=40` on the `src/game/` line of
`config/flags.base.txt`: the upstream option, a per-prefix flag as in D55 and D61.

**Not shown.** The seven tables under 40% by the approximate count were not read one by one
(a default target that is also a case's target is miscounted as the default).

**Trigger to revisit.** A game jump table, in a function written whole, whose density is below
40% by its source's cases.

## D73. A claimed function's jump table is derived from its row and proven entry by entry (2026-11-12)

**Question.** The game line lowers a switch to a table of 32-bit entries in .rodata, each the
target block's address minus the table's. The layout step refused any unit holding such a
table ("a layout extension"), so no game function with a jump table could be claimed; the
region has 468 tables in 344 functions.

**Decision (round 219C, `jump_table` in `tools/layout_link.py`).** The table has no config
row: it is derived from the function's row on every run. Its address is where the base's own
`lea` points and must lie in the game's read-only data (`config/modules.base.txt`); the
object's table must be exactly its entries, each a PC-relative relocation to a block of that
function; every entry must equal the base's word at that entry or the row fails naming the
entry; the table's bytes are then laid at its address so the segment comparison covers them;
a table that overlaps another claimed object fails its row. Any other data object holding a
relocation that is not a pointer keeps the old refusal.

**Evidence.** The gate's count 7,150 before and after the tool change; with one entry of
0x13985e0's table moved by five bytes in a scratch copy of the object the row fails: "entry 1
(+0x4) targets +0x35 (0x1398615), the base's entry targets 0x1398610"; five functions claimed
through it (0x13985e0, 0x13999c0, 0x139a080, 0xdd1d60, 0x331950).

**Excluded.** A config row typed by hand per table; skipping the table; trusting the object's
entries without the base's bytes.

## D74. The game's bool variables that were local to the optimiser: rows of local data, proven from the base (2026-11-13)

**Question.** Every bool global of the game that GlobalOpt could shrink to one bit is read as a
masked single bit (19 of 19 ordinary globals; the four thread-local bools at 9,382 sites): the
form TryToShrinkGlobalToBoolean gives, and it runs only on a variable with local linkage. Yet
the two thread-local flags D_16dc088 and D_16dc098 have one address each and are read in 2,482
and 542 functions across the whole region with no accessor function between (the smallest
readers hold the read inline), the game was many translation units (332 static initializers),
and functions were not internalised (D50: 89 of 92 kept unused returns are never address-taken).
About 2,800 functions and 511 destructor pairs read the flags.

**The maintainer's ruling (2026-11-12).** "we can internalize variables if they are appropriate
and make sense dev native".

**Decision (round 228C).** The source keeps the developer's form: an ordinary variable
declared in a header and defined once (`extern __thread bool`). That the base's build treated
it as local is the gate's knowledge, as checked data: a row `<symbol>` in
`config/local_data.base.txt` makes `tools/game_module.py` give that variable internal linkage
in the linked module before the pipeline (the prebuilt `opt -internalize` with every other
definition preserved; refused unless the symbol table changes by exactly the rows). A row is
proven from the base before it is used (`tools/module_boundary.py --local`): every read takes
one bit or is a saved copy put back, every store is 0, 1 or that copy; a variable any read of
which compares the whole byte is refused. A stand-in for a row's variable carries one writer
so the shrink's condition holds; it goes when a file defines the variable. Of the 19 shrunk
ordinary bools, 17 are reached from one unit or two adjacent ones and are plain file statics
needing nothing; rows exist for the two flags.

**Evidence.** The proof's counts: D_16dc088 8,224 sites, 8,204 masked, seven saved copies put
back, stores of 1 ten and of 0 three; D_16dc098 1,158 sites, 1,144 masked. The gate's count
7,458 before and after the tool. The fault test: D_58b6008 marked local is refused ("4 read(s)
compare the whole byte ... first 0xb91249"), as are a pointer and the flag at tp -71. With D75
the three destructor pairs 0x138e5f0, 0x13ed250, 0x1482fd0 equal the base.

**Not shown.** No public mechanism internalises variables and not functions; the twelve
shrink-eligible bools the base did not shrink are all bytes inside larger objects, and their
IR form was not compiled. The proof reads 25 instructions of text order after an access, not
control flow.

**Excluded.** A `static` in a header (one copy per unit; each flag has one address); an
accessor function (none exists in the base); internalising the whole module (D50); a
source attribute.

## D75. A thread-local with local linkage stays general-dynamic (2026-11-13)

**Question.** With D74 a flag is local, and the installed compiler then accesses it through
the local-dynamic model; all 21,974 thread-local accesses of the base are general-dynamic
(D23). `-ftls-model=global-dynamic` does not help: a selected model can only strengthen the
computed one (TargetMachine.cpp:190-193 of 4.0.0).

**Decision.** `tools/patches/llvm-4.0.0-tlsprot-02-local-tls-general-dynamic.patch`: in the
position-independent branch of TargetMachine::getTLSModel only a hidden symbol is
local-dynamic. Thirty-three backports. This rule has NO UPSTREAM STATE (every release from
3.8.0 to 12.0.0 gives local-dynamic here): it is adopted on the executable's own evidence: no
local-dynamic access anywhere, beside thread-locals that were local when optimised.

**Evidence.** Round 228C, the rule as a hidden option: option off, the module object is
identical; option on, the module's local-dynamic relocations go from 10 to 0 and of 4,589 rows
swept only the six destructor functions change, to equal.

**Trigger to revisit.** A local-dynamic access (`__tls_get_addr` with a module-base
relocation and `@dtpoff` offsets) anywhere in the base.

## D76. No wrap flags inferred on (A + C) from A's range: r251048 not taken (2026-11-13)

**Question.** 0x583980, 0x583d80, 0x58b7c0 and 0xc060d0 are equal to the base in the prebuilt
3.7.1's whole-module build and not under the installed line: loop strength reduction works on
a 32-bit induction variable where the base has the 64-bit recurrence.

**Evidence.** Round 233B: a reduced function whose `opt -analyze -iv-users` folds zext(i) to
an i64 add recurrence under 3.7.1 and not under 3.8.1, 3.9.1 or 4.0.0. r251048 (8f27415c05,
2015-10-22, "[SCEV] Mark AddExprs as nsw or nuw if legal", first release 3.8) makes
StrengthenNoWrapFlags ask for A's signed and unsigned range when (A + C) is built; read from
the sources, that query computes the backedge-taken count before the extension is requested
and the unfolded extension stays in the unique table. The unconditional reversal built and
swept alone by the round: 0 matched rows change, 4 of 6,123 functions change, all four equal.
The supervisor repeated the build and sweep with D77 and D78 together: 0 rows change, 7 drafts
become equal, 19 functions change (13 toward, 5 level, 1 away), test tree restored by sha256.

**Decision.** `tools/patches/llvm-4.0.0-scevaddflags-01-no-add-const-nowrap.patch`.

**Excluded.** A source form: the four functions' loops are plain indexed loops; no spelling of
the index reached the 64-bit recurrence under the installed line (the drafts stood at 5/29 and
10/62).

**Trigger to revisit.** A game loop whose bytes need a no-wrap flag only A's range can prove.

## D77. A switch's range compare carries the sum of the clusters still to test: r246129 and r246522's share not taken (2026-11-13)

**Question.** Held since round 210B for want of an equal witness: under D66 the false edge of
a case cluster's compare still carried 3.8's sum (the unhandled clusters plus the default's
share, the cluster subtracted before its compare).

**Evidence.** Round 233B: 0x1af030 and 0x1af3c0 are equal in the prebuilt 3.7.1's module and
22 of 59 under the installed line. 3.7's rule (the sum without the default's share, a cluster
leaving it where its compare is emitted, an empty sum left to BranchProbabilityInfo; r246129,
08cb4fc688a9, 2015-08-27, and r246522, 511298b91951, 2015-09-01, both first release 3.8)
built and swept alone on top of D66: 0 rows change; 13 functions change: both witnesses equal,
7 toward (0x12fd240 13 to 49 of 58, 0x13d2490 18 to 41 of 52, 0x13cc210 15 to 24 of 33,
0xb5bc40 1 to 7 of 12), 5 level, 1 away (the draft 0xef65f0, 4 to 2 of 18).

**Decision.** `tools/patches/llvm-4.0.0-switchunh-01-unhandled-sum-as-3.7.patch`.

**Stands against it.** 0xef65f0 (a draft at 4 of 18, not a row). 0x82ee90 is a counter-witness
to the exactness of D66's form, not to this rule: it is equal only with D66 off, which loses
five rows; what remains there is block placement under D66's probabilities for a table whose
gap entry is the default.

**Trigger to revisit.** 0xef65f0 or 0x82ee90 worked to a first difference that names this rule.

## D78. An array subscript's index is emitted before its base: clang r282453 not taken (2026-11-13)

**Question.** Held since round 196B on one witness: clang 4.0.0 emits a subscript's index
after its base (C++17's order); the base's bytes show the index first.

**Evidence.** Round 233B's second witness: 0x13ace60 is equal in the prebuilt 3.7.1's module
and 27 of 63 under the installed line; with the base's field address emitted after the index,
SimplifyCFG hoists the address GVN's scalar PRE left in a split edge and the edge block
disappears. clang r282453 (9e67b9922bb1, 2016-09-26, first release 4.0.0). The unconditional
reversal (round 196B's form) built alone, the module rebuilt from all 4,219 units by that
front end (0 rejected) and swept: 0 rows change; 2 functions change: 0x13ace60 equal,
0xc19ab0 1 of 23 to 5 of 24.

**Decision.** `tools/patches/llvm-4.0.0-subscript-01-index-before-base.patch`. Thirty-six
backports with D76 and D77.

**Held beside them (round 233B).** Load widening: r281074 (22ce5eb05159, 2016-09-09, first
release 4.0.0) taken back makes 0x20d3d0, 0xb46580 and 0xb746b0 equal and changes 110 rows;
with 3.7's field alignment in the front end (part of clang r246985) it changes 5 rows, all
Float4A `vmovaps`; with Float4A holding a vector, 1 row. The base has 5,964 widened sites
(an 8-byte load then `shr 32`) in 871 functions and the module 0, so widening is region-wide
in the base; the candidate waits on Float4A's source form. The deleting destructors 0xeaaf10,
0xeab310, 0xeb1840: the machine scheduler's order on one input differs from 3.7.1; commit not
traced.

**Trigger to revisit.** A game subscript whose bytes need the base emitted first.

### D78 addendum: WITHDRAWN (2026-11-14)

The audit the maintainer ordered ("validate there is no C++ source that can reach the
matches") found an ordinary source form that reaches D78's witness without the rule. Round
240D, repeated by the supervisor: 0x13ace60 with the block array read through an accessor
member (`Block013ace60 &at(int index) { return blocks[index]; }`) is equal (63 instructions,
204 bytes) under the compiler built without subscript-01 and under the installed one alike;
D78's other mover, 0xc19ab0, reaches the same 5 of 24 without the rule through an accessor;
0x58da20 reaches its bytes without the rule through a local for the offset. The leave-one-out
sweep (round 241B) shows no matched row lost without the patch. An accessor is what a
developer writes; the rule is not needed, so it is not kept: `leaf_013ace60.cpp` takes the
accessor form in this commit, and `tools/patches/llvm-4.0.0-subscript-01-index-before-base.patch`
is removed at the next compiler install (the audit holds the build tree until then; the row is
equal under both compilers meanwhile). Thirty-five backports after that install.

D76 and D77 under the same test (round 240D, six developer forms per witness beside the
tree's, compiled without the rule; `scratch d240/forms/README.txt`): none equal. D76's
nearest is a 64-bit index (19 of 27), excluded by bytes (the base compares 32 bits). D77's
nearest is the cases written in descending order (37 of 58). D77 gained three witnesses whose
rows need it: 0xef65f0 (2 of 18 without it; its earlier "away" was the draft's own case
order), 0x13cc210 and 0xb5bc40.

Rule from here on: a compiler rule is installed only after the developer forms tried on its
witnesses under the compiler without it are recorded in its decision.

### D6 fourth addendum: the scheduler flag removed from the game line (2026-11-14)

Question. Is list-ilp the base's DAG scheduler in the game region, or a stand-in for the order of reads in the source?
Evidence. The flag was chosen on two probe rows (0x639e60, 0x779070). Round 241B and round 244B measured the whole gate
module without it: of 5047 game rows 22 were lost; 21 are equal in ordinary C++ once the reads are written in the base's
order (forms per row in round 244B's entry: the header's pushNumber/pushBoolean inline for 0x1b0880, 0xa5edb0, 0x468e60;
the int read before the top for 0x1b1790, 0x1b2700; a clock_t local for 0xde6990; a local for the target pointer for
0x639e60, 0x778dc0; inline setters for 0x779070, 0x7793f0; the argument or key read into a local first for 0x69d360,
0xd41700, 0xd49e00, 0x13580d0, 0x1499360; no block local for 0xdafb70; the operands or compares in the base's order for
0x12fd1f0, 0x135e2b0, 0x135e310, 0x135e3a0; 0x3e3e00 a pair of floats copied by value, round 249B). 316 drafts are equal
without it (221 static initializers, 3 deleting destructors, 92 functions), none is lost. The last row, 0x75f2c0, kept
the base's instructions with another register assignment: the base needs the leave code laid out before the search
loop's body (round 246B's IR probe); no public release from 3.7.1 to 9.0.0 does that for a loop left by break (round
249B's oracle), and the row is equal when the reader count is held by a scope object in the init of a for statement
that runs once, whose destructor clang lays out before the statement's body.
Decision. The flag is removed from the src/game/ line; the scheduler is upstream's default.
Trigger to revisit. A second function whose base order no source order gives without the flag; or a ruling that the
one-pass for scope of 0x75f2c0 is not a developer's form (then 0x75f2c0 is the only row that speaks for the flag, and
the nine unclaimed loops of its shape in census.tsv are the place to test the scope form again).

**Is the one-pass for scope a developer's form?** (the maintainer's test: "would a dev have
written it?"). Round 252B, independent of 0x75f2c0: 155 game functions take this reader lock
in 265 scopes. Three of them (0x45b950, 0x45bad0, 0x45f4e0: a return from inside a loop inside
the scope) keep clang's cleanup destination index in a register (`mov ebx, 2` before the loop,
`mov ebx, 1` on the return path, one leave, `cmp ebx, 2`): the for-scope form produces exactly
those constants and the single leave; plain enter and leave statements produce none, and a
block-scoped object produces none. So the base's own bytes show the for-statement scope with
this lock. The idiom is not universal: 0x45bc50, 0x46bf30 and 0xb91cc0 drop the lock by hand
on two paths (two leaves, no index). No case was found where the plain form is equal and the
scope form is not. The four claimed users are equal with one shared class and macro.

### The audit of the compiler rules (2026-11-14): outcome and the forms recorded

The maintainer ordered every compiler rule of the game line audited: "validate there's no c++
source that can reach the matches"; the deciding test: "would a dev have written it?".
Method: one compiler per rule with that rule alone reversed (36, kept in scratch
`b241/loo/`), the module swept (rows lost without the rule: `b241/dependents.tsv`), then
developer forms compiled without the rule on its dependent rows (rounds 240D, 241B, 245D,
247C; per rule `forms/<rule>/README.txt` under scratch d240, b241, d245, c247), and two-rule
leave-outs for the switch pair (round 248D).

- **Removed.** D78 (subscript-01): an accessor member reaches its witness. The scheduler flag
  `-pre-RA-sched=list-ilp` (above): every row that needed it is written without it.
- **Stands, forms that reach rows without the rule rejected as not a developer's:** newalign-01
  (D53: `new (operator new(sizeof(T))) T()`, a class operator new that clears, a constructor
  that memsets a polymorphic object: at 142 of 142 zeroed new-sites a developer writes
  `new T()`); sextadd-01 (D67: an unsigned return against the data model, whose word holds the
  sentinels 0xffffffff and 0xfffffffd; an unsigned constant nothing evidences); mbpfwd-01 and
  cgpload-01 (`__builtin_expect`); tlsprot-01 (`visibility("default")`); dsebegin-01 (a vector
  store over the vtable pointer; an inline SSE clear the census of 2,266 new-sites speaks
  against).
- **Stands, no form found** (about six per row, every dependent row where five or fewer, else
  sampled by shape): andncmp-01, orlea-01, baapos-01, twoaddr-01, sdichain-01, lftrwidth-01,
  movddomain-01, reassoc-01, switchwidth-01, gvnpre-01, antidepkeep-01, fixupbw-01,
  schedops-01, sinkcond-01, mbpfwd-01, `-tail-dup-placement=false`, lsroffsets-01,
  msinksplit-01, setcc-01, shrinkwrap-01, opnew-01, condjumpdeps-01, sspnop-01,
  msinksubreg-01, i1load-01, cmp-01, tlsprot-02, D76 (scevaddflags-01), D77 (switchunh-01).
  Limits: the heavily depended rules were sampled, most runs were a unit alone, and the 186
  thread-flag readers got no forms of their own under i1load-01 and cmp-01.
- **Stands on drafts or a pair:** switchjt-01 (D66: no row needs it alone; with D77 it is the
  coherent 3.7 pair; draft 0x12fd240 needs both; 0x82ee90, equal only with both out, is the
  open counter-witness); `-no-x86-call-frame-opt` (D55) and `-jump-table-density=40` (D72:
  rows 0x1af030, 0x1af3c0 since round 240D).
- **Open:** structor-01 (D45): its six lost rows are lost by symbol name only; its real
  witnesses (own-vtable `jmp D2` thunks) are free-function stand-ins: one is to be written as
  a class so the rule rests on a row, or the rule goes.

Rule from here on: a compiler rule is installed only with the developer forms tried without
it recorded in its decision.

### D78 second addendum: REINSTATED (2026-11-14)

The withdrawal was the supervisor's error. Its evidence was one function (0x13ace60) that an
accessor reaches without the rule and a sweep of the rows of that day. The install without
`subscript-01` was then gated on main at 3456964b: 18 matched rows are not equal without the
rule (scratch `b249/rows_need_subscript_scores.txt`: 0x7af2c0, 0x968550, 0x9685a0, 0x9685f0,
0x968820, 0xa18a70, 0xdd1dc0, 0xdd1e40, 0xdd24b0, 0xdde5a0, 0xde2e60, 0xde3000, 0xeb2930,
0xedffb0, 0x1367690, 0x139ecf0, 0x13af260, 0x13d02a0), all claimed since, most with the
scheduler flag's removal. Their sources are the plainest C++ there is: `self->unknown50[i]`,
`_Getptolower()[static_cast<u8>(c)]`, `&array->unknown0[i]`, `self->unknown20[i].unknown6`.
The maintainer's test ("would a dev have written it?") decides it the other way round from
how the withdrawal read it: a developer writes the direct subscript, in eighteen functions and
more to come; an accessor in every one of them would be the contrivance. And the reversed
commit (clang r282453, 2016-09-26, C++17's evaluation order) cannot be in the base's 3.7-era
compiler, the same ground on which newalign-01 stands. With the rule installed no matched
row asks for the base before the index.

So: `tools/patches/llvm-4.0.0-subscript-01-index-before-base.patch` stays; thirty-six
backports. 0x13ace60 and 0xc8b0d0 keep their accessor and local forms (equal with and without
the rule). The audit's lesson is recorded with its limit: one function reached by another
form does not unseat a rule; the question is what the developer wrote at ALL its sites.

## D79. The game is built with -ffast-math; the sndx sound runtime is not (2026-11-14)


Evidence (round 262A, scratch a262/: census.py, c_marks.txt, c_totals.txt, q1.py, q5.py, strings_wide.txt, fnflags.txt):
- Strict-math marks in the base. Game region: 25,734 scalar float compares, 94 followed by a parity test; 4,041
  divisions, 29 by a RIP constant (48000.0 seven times, 1000.0 seven, 2*pi eight, 21.0 three, 100.0 two, 360.0, ln 10);
  one `x + 0.0` kept (0xee92d0). Every one of them lies in 31 functions from 0xec18b0 to 0xf0fe30 (the last ends at
  0xf15220). Round 260A's thirtieth division (0x13a674b) divides by a variable in .bss, not a constant.
  Outside those bounds: 0 parity tests, 0 constant divisions, and 229 multiplies by a reciprocal of an integer with a
  prime factor other than 2 and 5 (1/30 52, 1/3 31, 1/360 12, 1/15 12, 1/1080 10, 1/1920 8, 1/255 8) in 136 functions;
  ten read by hand (0xba4950, 0x128e88a, 0x113228a, 0xffa518, 0x106119b, 0xd2bde6, 0xe99f35, 0x142d968, 0xd2a09f,
  0x1429e09): an int converted and scaled by 1/30, 1/6, 1/360; a colour byte by 1/255; `(x + c) * (1/17)`. Each is
  what `x / 30.0f` becomes under reciprocal math; a typed `x * (1.0f / 30.0f)` gives the same bytes, so the mark is
  the absence of any division beside them, not each site.
  Inside the bounds the same census finds 25 such multiplies (0xed3a00's factorial series, 1/32767) beside the 29
  divisions: there a reciprocal is what the source typed.
  Library region (below 0x1a3e00): 1,216 compares, 128 divisions, 0 parity, 0 constant divisions, 7 reciprocals (D24, D40).
- Identity. The code inside the bounds refers to the strings of Sony's "sndx" runtime: its API names (sceSndx...), its
  messages, and assert file names `C:\sound\sndx\trico\runtime\source\sndx\sndx_buss_fx.c` (0xec1210),
  `sndx_player_sequence.c` (0xee05e0), `sndx_audioout_orbis.c` (0xf0e8b0), and after the bounds
  `sndxs_file\sndxs_file_instance.c` (0xf199a3), `sndxs_file_request.c` (0xf1a2a3). A C library. By its strings it runs
  from about 0xebfcc0 to 0xf1a2e0, wider than the marks; below 0xec1170 it is interleaved with the game's sound manager
  (0xeb3c90 to 0xebefd0: vtables, the thread flag, 0xdeadc0de) whose functions carry sndx API strings (API bodies
  inlined into their one caller), and an island of C++ (std::function slots, 0xf0e070 to 0xf0e5a0) sits inside it.
  Both fit a link-time module in which each function keeps its unit's float semantics.
- Oracle (round 260A, a260/c2_oracle.txt, c2_fmf.txt): 0xf51a20, 0x762bd0, 0x7790f0, 0x108d770, 0x109ddf0 equal with
  -ffast-math under 3.7.1, 3.9.1 and the installed compiler; -funsafe-math-optimizations, -fassociative-math
  -fno-signed-zeros -fno-trapping-math, -fno-signed-zeros, -ffinite-math-only, -freciprocal-math change nothing.
- Forms without the flag (round 260A, a260/forms/c2/README.txt): six on 0x108d770, none; six on 0xf51a20, one equal
  (the second component read first to steer the ranks): not a developer's, and fourteen copies.

Change: `-ffast-math` on the `src/game/` line; `src/game/sndx/` the same line without it, holding the units whose
functions lie in 0xec18b0 to 0xf15220 (24 claimed units, 26 rows, 3 drafts, moved by `git mv`, rows re-pointed). No
tool changed: compile_cpp.sh takes the longest prefix for a unit's front end, the module's code generation runs under
the `src/game/` line, and every function carries its unit's "unsafe-fp-math", "no-nans-fp-math", "no-infs-fp-math",
"no-signed-zeros-fp-math" attributes and its instructions' fast flags (TargetMachine::resetTargetOptions,
lib/Target/TargetMachine.cpp:69 to 81).

Gate: first build with the flag: 8,296 rows equal, 6 not (0x4ada80, 0xfb5c50, 0xfb5cf0, 0xfb5d90, 0x1246fd0,
0x1328ed0); 0xeddfe0 and 0xedede0, lost in round 260A's whole-module measurement, are equal in the sndx prefix as they
stood. The six rewritten (below): gate: OK (a262/gate2.log). Six drafts equal as they stood and claimed.

Forms under the flag, for the maintainer's test at all sites:
- 0x4ada80: `if (to < from) return 1.0f - FUN_004ada80(value, to, from);` first, then the step. (`from > to` and
  `from <= to` give `vucomiss xmm3, xmm2`; the base compares to against from.) One site.
- 0xfb5c50 and its three copies: `if (D_14db590 > input->records[0].value && D_14db590 > input->records[1].value)
  return 0;`. Without NaNs the compare keeps the source's operand order (X86 TranslateX86CC swaps only the ordered
  less-than forms), and the base holds the threshold in the register and folds each value from memory: the threshold
  is the left operand in the source. `value < threshold` gives 163 bytes against 159. Four sites, one shape. A ruling
  is asked: the constant-first compare is a house style or it is not; no other claimed row shows it either way (no
  other row of the 8,302 changed under the flag).
- 0x1328ed0: `scale->unknown28[i] * in[i] * 2.0 - 1.0` (the scale read first; the value-first product gives
  `in * (scale + scale)`). Four lines, one shape.

Against: (1) a typed reciprocal is indistinguishable from a division at any one site; the case rests on none of
the region's other 4,012 divisions being by a constant, and on the five reassociated sums. (2) The sndx bounds are
the marks' bounds, not the library's: units of the library outside them that hold float code would need the prefix
too; none is claimed today. (3) 0xde6c40 moves from 11/55 to 9/54 and 0x778080 from 7/77 to 9/63 under the flag
(drafts). (4) The library region's line keeps -fno-honor-nans -funsafe-math-optimizations (D24, D40): whether it is
-ffast-math too is not measured here.

**Supervisor's ruling on the forms (the maintainer's test: what the developers made).** The
four copies of 0xfb5c50 compare the constant first (`D_14db590 > records[0].value`): a
threshold test written threshold-first is ordinary. Against: two drafts move away under the
flag (0xde6c40, 0x778080), and the prefix covers the marks' bounds, not the library's full
string range: a float-bearing sndx unit outside 0xec18b0 to 0xf15220 joins the prefix when it
is written.

## D80. CodeGenPrepare's loop-preheader protection is not in the base: `-mllvm -disable-preheader-prot` on the game line (2026-11-14)

**Question.** Held beside D63 since round 202B: LLVM r265397 (d3fb38cae522, 2016-04-05, first release 3.9.0;
lib/CodeGen/CodeGenPrepare.cpp:471 to 474, the first test of isMergingEmptyBlockProfitable; its option
`-disable-preheader-prot` at :121) keeps an empty loop preheader from being merged into the branch that
enters it. Does the base's code generator have it?

**Evidence.**
- Census of the constant (round 260A, a260/census_dead_*.txt): `mov reg, 0xdeadc0de` BEFORE the thread flag's
  test (`mov; movzx; and; cmp; jne`): base 1,292 sites in 474 functions; the module with the protection 0;
  the module with the option 8 (d263/census_dead_module_after.txt), in the functions claimed by this round.
- Census of a counter's zero (d263/loopcensus.py, loopcensus_base.txt, loopcensus_module_before.txt,
  loopcensus_module_after.txt): a guarded counted loop with `xor r, r` ABOVE the guard's compare (the zero in
  the guard's block: only possible when the preheader is merged): base 78 sites (76 in unclaimed functions),
  module with the protection 0 of 39, module with the option 2 (0xdd2290, 0x13936a0). The other form (the zero
  behind the guard's branch) is 1,064 in the base, 39 in the module before and 43 after: the option's
  compiler makes both forms, the protected one makes only the second.
- Whole tree (round 263D, branch r263d): the flag added to the src/game/ line, everything rebuilt, the gate
  run: `gate: OK`, 8,314 claimed functions before and with the flag, no row differs. 13 of 5,919 module
  functions change (d263/fnchg.txt, the same 13 as a260/php/fnchg.txt).
- Rows: six drafts equal as they stood (0x804c70, 0x373200, 0x4f46c0, 0xdd2290, 0x967d40, 0x13936a0); six
  functions written new under the flag, equal on their first compile (0x13ceda0, 0x1352a50, 0x13aca00,
  0x135fae0, 0x231020, 0x1347ab0), five of them among the smallest ten of the 474.
- The commit cannot be in a 3.7-era compiler (first release 3.9.0); D6's third addendum.

**Forms excluded (the audit's rule).** Round 260A, whole module, without the option
(a260/forms/README_c3_c4_module.txt): the tree's form and six more on 0x804c70, the tree's and three more
on 0x373200: none moves the constant above the flag's test. By construction: the constant is no value of
the source; MachineLICM hoists it to the loop's preheader, and only the block the preheader is can change.
THE TEST at all sites: the sources are a `for` over an array and a release of a counted reference
(`self->item(i)->unknown80.clear()`, `entries.removeAll()`, `table->clear()`): what a developer writes, at
474 functions.

**Decision.** `-mllvm -disable-preheader-prot` on the src/game/ line of config/flags.base.txt (commit
2f670b26 on r263d). An upstream option of the installed compiler, no patch, per prefix.

**What stands against.**
- 0xdacb80 (17 of 80 with the option, 16 without): the base has `test ecx, ecx; je; mov esi, ecx` before its
  first page walk (the count's copy behind the guard) and the option gives `mov esi, ecx; test; je`. The
  function is not reproduced under any configuration (its address shape, the unsunk returns of
  instruction(): rounds 216B, 218B), so the block is read from a function whose IR is not the base's.
- 0xabbfd0 (2 of 64) and the four copies of 0xf501a0 (2 of 29) change and stay far (the IndVarSimplify
  class); nothing to read from them.

**Trigger to revisit.** A game loop whose base bytes show an EMPTY preheader kept apart from its guard (a
block holding only a phi's copy or a hoisted constant, behind the guard's branch, in a function otherwise
equal); or 0xdacb80 equal but for that block.

The option is on both game prefixes (src/game/ and src/game/sndx/): Sony's sound runtime was
built by the same SDK-era compiler, which predates the 3.9 behaviour; its 26 rows are equal
with and without it.

## D81. The game region is built with LLVM 3.7.1 and ten patches; the 4.0.0 line and its 36 patches are retired (2026-11-15)

**Question.** The game line (src/game/, src/game/sndx/) was upstream 4.0.0 with 36 patches and four -mllvm options, most of
them reversals of 3.8, 3.9 and 4.0 changes (D45 to D80). Is the developers' compiler an earlier release with a few later
changes, and which release holds the rows with the fewest items?

**Evidence (by round; scratch under .claude/handoff/scratch-archive/).**
- 268B (b268/): the game module under the prebuilt 3.7.1: 5,342 to 5,378 rows of the game rows without any patch (built
  without -ffast-math: optimistic, 271A).
- 270B (b270/): 3.7.1 built from source (tools/build_llvm.sh 3.7.1; equal to the prebuilt function for function, 6,641
  functions) with four PS4 items (sspnop, tlsprot, structor, trap) and one flag (no vzeroupper): the gate under the switched
  line holds 8,173 of 8,372 rows; the 199 lost fall into named causes.
- 274D (d274/): the same module under the prebuilt 3.8.1 with the same PS4 items: 4,893 of 5,497 game rows against 5,302
  for 3.7.1; a 3.8.1 line would need about 20 items (12 reversals) where 3.7.1 needs about 11, for the same ceiling; eleven
  drafts are equal under 3.7.1 only, none under 3.8.1 only.
- 275C (c275/): the base's 1,386 deleting destructors read against 3.7.1's own inline costs: the stock thresholds with each
  cost 30 lower, which is r286814's one statement.
- 273B (b273/): four forward ports, each built alone and swept alone, none losing a row: inlinecall (+93), initattrs (+68),
  selsink (+7), fpstore (+3): the gate holds 8,344 of 8,372.
- 276B (b276/): on main's 5a9527f6 the switched gate loses 24 rows. Three by source forms equal under both compilers
  (0x8f08d0, 0xcb3ce0, 0x1393600). lcssa (+15: 0xcb57e0 and the fourteen of the 0xf1a950 family; 40 functions change; 0
  lost). fieldalign (+6; 7 functions change; 0 lost). Installed together (b270/build37.sh): gate: OK, 8,373 of 8,373 rows,
  the text segment identical to the base (b276/gate_step5.log).

**Decision.** config/flags.base.txt: both game prefixes take `cxx=3.7.1-src` and the one option
`-mllvm -x86-use-vzeroupper=false`. The four options of the 4.0.0 line go with it: each switched off something 3.7.1 does
not have (D55 the 64-bit call-frame pushes: X86CallFrameOptimization.cpp:128 in 3.7.1 returns for a 64-bit target; D61
r283934, 4.0; D80 r265397, 3.9; D72 the jump-table density: SelectionDAGBuilder.h:304 in 3.7.1 is 40).
The ten patches (tools/patches/llvm-3.7.1-*.patch; a host patch besides), each with its evidence and its sweep in its header:
  PS4 items, no upstream state or a PS4 commit:
   1. sspnop-01      one nop after the stack check's failure call (D26; no upstream state)
   2. tlsprot-01     a local thread-local stays general-dynamic (D75; no upstream state)
   3. structor-01    a weak-linkage structor is its own function (D45; clang 3.3's rule)
   4. trap-01        ud2 after a noreturn call: r264224 (f81836bd18be, 3.9.0)
  forward ports of upstream changes the base shows:
   5. inlinecall-01  r286814 (6df8f27c95a5, 4.0.0), its one statement
   6. initattrs-01   r249722 (200500d6d3bf), r249735 (aec6b2c20e48), r251734 (7791f1a4a952), 3.8.0
   7. selsink-01     r248439 (13e8bbc23735), r250743 (69a50a1e17c9), r255660 (38a022623a6b), 3.8.0
   8. fpstore-01     r248168 (a30ddb652419), r248169 (b77483442943), r248190 (8fb9b94f7f0d), 3.8.0
   9. lcssa-01       r271602 (a485984c0c88, 3.9.0), whole: InstSimplify after the late LICM
  10. fieldalign-01  one number of r246985 (7f416cc42638, 3.8.0): the alignment of a field access in a struct declared with
                     an alignment; NOT the commit (the Address type, 110 files); a narrowing of this project
Retired with the 4.0.0 line: its 36 patches (tools/patches/llvm-4.0.0-*.patch less the host patch): andncmp, antidepkeep,
baapos, cgpload, cmp, condjumpdeps, dsebegin, fixupbw, gvnpre, i1load, lftrwidth, lsroffsets, mbpfwd, movddomain, msinksplit,
msinksubreg, newalign, opnew, orlea, reassoc, scevaddflags, schedops, sdichain, setcc, sextadd, shrinkwrap, sinkcond, sspnop,
structor, subscript, switchjt, switchunh, switchwidth, tlsprot-01, tlsprot-02, twoaddr; three of them live on as 3.7.1 forms
(sspnop, structor, tlsprot-02). Their decisions (D45 to D80) stand as the record of what the base does NOT have from 3.8 on.

**Forms excluded (source forms measured before a compiler change was taken; b276/q/).**
- 0xcb57e0 (lcssa): the tree's form and six more (indexed, a reference to the entry, begin and end pointers, search then use,
  locals, locals with a reference): none equal under 3.7.1 without the pass; five of them equal under 4.0.0.
- the 0xf1a950 family (lcssa): round 271A's forms (the earlier removeAt, the size typed in the call).
- F3 (fieldalign): the copy is Float4A's member-wise copy constructor; no source statement carries an alignment.
- 0x8f08d0, 0xcb3ce0 took a source form, not a patch: the plain conditional, if-return, local-then-if and if-else-assign are
  not equal under 3.7.1 (the last three under neither compiler); `*(c ? &a : &b)`, a pointer local and a const reference are
  equal under both: the reference is the one a developer writes (a getter's result bound and returned).

**What stands against.**
- lcssa: the drafts 0x1af9d0 (equal without the pass: the base rebuilds the found entry from the index after the loop;
  1 of 22 with it; five forms; the prebuilt 3.9.1 does not give it either) and 0x583bb0 (equal without, 30 of 45 with: its
  4.0.0 state). 0xdacb80 moves 43 to 76 of 78 with it. The base's rule may be narrower than upstream's pass.
- fieldalign has no upstream state: upstream's rule for every struct (the same statement without the attribute test) gains
  the six rows and loses 132 to 3.7.1's GVN load widening. Upstream's rule together with 4.0.0's removal of the widening was
  not measured.
- inlinecall: Object016cba00's family at cost 395 and five D1s of 401 to 588 bytes are inlined by the base (275C).
- tools/setup.sh builds 3.3 alone: a fresh checkout needs `tools/build_llvm.sh 3.7.1` (docs/BUILDING.md says so).

**Trigger to revisit.** A row or draft whose base bytes need a loop-closed phi kept (0x1af9d0's shape) beside one that needs
it gone, in one function; an int member load widened or not by its alignment in a struct with no alignment attribute; a
single-block callee costing 368 to 382 in 3.7 units (inlinecall against the two thresholds).

**Supervisor's rulings (the maintainer's yardstick, 2026-11-14: "make what the devs made";
"are we minimizing patching as crutches").** The whole game module was measured under 3.7.1
and 3.8.1 with the same PS4 items (rounds 268B, 270B, 274D): 3.7.1 is nearer by 5,302 rows to
4,893 and needs half the items. Two of the ten patches are flagged as the weakest and carry
their own triggers: `fieldalign-01` is a narrow rule that exists in no upstream state (the
upstream rule for every struct loses 132 rows to 3.7.1's load widening), and `lcssa-01`
(r271602, whole) has two drafts equal without it (0x1af9d0, 0x583bb0) against one far nearer
with it (0xdacb80). The four reversals drafted for the 4.0.0 line on 2026-11-14 (round 265B)
were never installed: 3.7.1 has those behaviours. D80's counter-witness 0x13e8670 and the
counter-witness of the D66/D77 pair (0x82ee90, equal under 3.7.1) are to be re-read under this
line. The 4.0.0 patch files stay in the tree until a separate commit retires them.

## D82. Four of the gate's proofs extended, each derived or proven against the base every run (2026-11-15)

Round 285B closed four gaps that held back functions already equal to the base; none adds a
trusted fact, each has a fault test whose message names the wrong input (scratch b285/).

- **A constant in plain .rodata (extends D73).** 3.7.1 has no `.rodata.cst32`. For a game
  function's PC-relative read of a section that is only allocated, the constant is the
  operand's width at the addend, and it must equal the base's bytes where the base's own
  instruction points, inside the game's rodata. No config row. A `lea` of plain .rodata keeps
  the old rule (there is no access width to read).
- **A masked copy put back (extends D74).** GlobalOpt's shrink accepts a store of a value
  loaded from the variable itself: `mov r, byte; and r, 1` then `mov byte, r` into the same
  operand with the register and the address unwritten between is a copy put back. D_16dc089
  joins `config/local_data.base.txt` on that proof.
- **A destructor no row names (changes D15's fold rule).** It resolves through its class's
  vtable slot (0 the complete or base destructor, 1 the deleting one) when the slot holds the
  first address of a function-table row, claimed or not; the reference is then checked
  against the base's field like any target. A class whose destructor is not its first virtual
  is refused, never wrongly accepted.
- **The guard of a function-local static.** Game module only. The address is the base's own
  reference where the function tests the guard and passes it to the guard routines; one
  address per guard across every claimed function, inside the game's .bss, overlapping no
  claimed object, header static or other guard. Not fault-tested: the four overlap refusals of
  the layout (each needs a full layout run).

Seven rows came with them. Trigger to revisit: a refusal by any of the four that a reading of
the base shows to be right code.

## D83. The game module is built in two stages; D50 is superseded (2026-11-15)

**Question.** D50 builds the game region as one module through one -O2 pipeline: every unit's unoptimised bitcode linked,
then optimised once. Several families of base functions cannot be written in any source under that form, and each is what
a build gives that optimises every unit alone and then runs a link stage over the linked units. Did the developers build in
two stages, what is the form of the second, and what must the compiler carry for it to hold every row?

**Evidence (by round; scratch under .claude/handoff/scratch-archive/).**
- 235C (c235/): two-stage forms alone make 24 of the 34 margin deleting destructors equal (after its own -O2 the D0 has
  inlined its complete destructor, whose callees are still calls; one pipeline inlines the other way). Three base
  destructors called by 60 derived ones want a link-stage inliner.
- 238A: the array's clear(unsigned) exists in four copies with the constant folded in (0x52d740 and 0x52d5f0 clear(0x40),
  0x2e6bd0 clear(0x10), 0xab2940 clear(0x100)): SCCP into a function of local linkage: template members were local when the
  optimiser saw every caller.
- 253A (a253/): the seven save/set/restore writers of D_16dc088 cannot enter the one-pipeline module: the bool copy reaches
  GlobalOpt as zext(trunc(load)) and un-shrinks the flag for 233 reader rows; the base's GlobalOpt saw IR already through
  InstCombine.
- 259B (b259/): the forms on the 4.0.0 line's opt: full internalisation refuted (returns no caller reads are kept, one call
  site included); best form "used odr definitions internal".
- 269C: linkonce members with one call site are inlined at any size (0x13cd320, 0x1439e30): a local function's
  single-caller credit.
- 275C (c275/): stage 1's inliner is at the stock thresholds with the call's own cost credited (inlinecall); no second
  threshold for the per-unit stage.
- 279C (c279/): on the 3.7.1 line form Lou loses 12 of 5,444 game rows and gains what no one-stage form gives: 24 of 34
  margin destructors, the four clears (4 of 4 with the used odr definitions internal, 0 otherwise), 0x13cd320 (171 of
  173), the seven writers with no reader lost (one stage loses 267).
- 281D (d281/): against 3.7.1's addLTOOptimizationPasses (GlobalOpt, FunctionAttrs, GVN, SLP; no Reassociate, no
  TailCallElim): the flag operand order in 0xcbc5a0 and 63 readers (Reassociate ran before the shrink); five constructors
  that call and return where one pipeline tail-calls (0xb0e520, 0x7a27a0, 0x7a2d90, 0x7aedb0, 0xd63f10); 0xa54400's twelve
  floats stored 8 + 4 (two SLP runs).
- 282E (e282/): one unit in two stages (ts.sh): 0x13cd320 equal with `if (p) { delete[] p; p = 0; }`; 0x1439e30 and
  0x1491e40 equal (the base part's implicit destructor inlined); 0xfdbd90 equal; two classes at one vtable address
  (0x16d6730, about ten pairs): identical local vtables merged at a link stage.
- 283C (c283/): the form in the gate (tools/game_module.py and the tools beside it) with an opt built from the patched
  3.7.1 tree. CONTROL: that opt's -O2 over the one-stage module.bc equals the gate's module, 6,667 functions, 0 differ.
  Under the form 8,352 of 8,379 rows equal at first; after the round's sources every row but four: 0x618b00 10/25,
  0xb1a200 15/80, 0x307330 26/39, 0x402110 26/39. 21 margin deleting destructors and 0x13cd320 equal in the tree; on
  313ae159 the five constructors (302 bytes each), 0xc91f20 (255), 0x995b40 (588), 0xa54400 (355, with the link's SLP).
- 290C (c290/): rebased on 41e71ea6, the gate under form Lou loses exactly the four, .relro and .data identical. 3.7.1's
  -flto stage 1 (PrepareForLTO: only EliminateAvailableExternally dropped) changes 7 functions, 0 rows. Sweeps over the
  whole module: stage 1 -O1 939 functions, 158 rows lost; stage 1 -enable-pre=false 2 gained, 25 lost; stage 1
  -bonus-inst-threshold=0 3 functions, 2 gained (0x618b00, 0xb1a200), 0 lost; link -enable-pre=false 3 functions, 2 gained
  (0x307330, 0x402110), 0 lost, draft 0xc1ac70 81/97 to 43/97. Form h (both settings) gated OK; REFUSED by the supervisor:
  two internal thresholds fitted to two rows each.
- 296C (c296/): two censuses and a private probe build. A: of the base's 1,158 reads of D_16dc098, 909 have the
  thread-local's address before the bit-4 branch (IR folded; 903 the inline usable test, `movb; xorb 1; testb 1`), 200
  after (IR two blocks; 187 `movzbl; and 1; cmp 1`, the plain if of 0x618b00), 5 loads hoisted out of loops into `or`, 3
  two-cmov selects: the base speculates thread-local loads, but not as FoldBranchToCommonDest's bonus instruction (0 of the
  1,093 sites that meet its precondition). B: stage 1's GVN performs 136 scalar PREs in 133 functions, the base agrees with
  each; the link's performs 3 (0x307330, 0x402110, draft 0xc1ac70 with no code change), the base agrees with none. Both
  rules hardwired, opt rebuilt, swept with no options: 6,721 functions, 4 rows gained, 0 lost, draft 0xcb8240 11/162 to
  51/159; control (the probe opt with the rules off) equal to the installed clang's stage 1 over all 4,519 units.
- 298C (c298/): before the install, main 58b848bd's ONE-STAGE module.bc through the probe opt (both rules) -O2 and code
  generation: 0 of 6,827 functions differ, the IR identical to the ten-patch opt's (one stage shrinks D_16dc098 to i1
  before SimplifyCFG sees the test; ltopre touches only the link pipeline): trees still on one stage keep every row.
  Installed (tools/build_llvm.sh 3.7.1, thirteen patches: clang-3.7 sha256 f823eee8..., opt b7e31952...). The switch
  rebased onto 58b848bd and gated with the installed opt: 8,624 of 8,627 rows at first, the three lost being
  Array05943280's destructors over Element013742e0, Element013aec80, Element0134aa10 (the link inlines D2 into D1; their
  rows re-pointed to the D1 symbols, each equal); then the hook's gate: OK, 8,627 rows, .text .relro .data identical to the
  base (commit 76f262ad).

**The form.**
1. Stage 1: each unit's unoptimised bitcode (the front end at the unit's flags line, `-Xclang -disable-llvm-optzns`)
   through that line's own -O2 pipeline by the game line's clang, to bitcode (build/base/game/unit/<path>.bc).
2. llvm-link of the stage 1 units and the generated stand-ins, in the sources' order (tools/cc/llvm-3.7.1-src-tools).
3. Made internal in the linked module, in one `opt -internalize` step with every other definition preserved and the
   symbol table compared before and after: the rows of config/local_data.base.txt (D74's proof unchanged) and every
   linkonce_odr or weak_odr definition that another definition of the module names (an alias is not a user). A function
   the source defines with external linkage stays external (D50's addendum: kept returns).
4. Stage 2, the link's pipeline: `opt -std-link-opts -vectorize-loops -vectorize-slp` by the opt built from the patched
   3.7.1 tree: PassManagerBuilder::populateLTOPassManager at the stock thresholds with both vectorisers on, as libLTO runs
   it (LTOCodeGenerator.cpp:538-548 sets PMB.LoopVectorize and PMB.SLPVectorize, OptLevel 2).
5. Code generation alone by the game line's clang (`-Xclang -disable-llvm-optzns`), to build/base/game/module.o.
The gate's proofs run on the new object: D56's alias proof and D57's header-static proof; a piece of a file static that the
link's GlobalOpt splits (`<name>.<i>...`) is placed at the offset of the element it names, from the type the unit's IR
gives the static (tools/ir_layout.py), and counts as its static in D56's proof (0x214710, 0x422e10).
tools/quick_diff.sh's single-file module goes through both stages and is a pre-screen; a row is claimed under --module.

**The two local rules (patches eleven and twelve of the 3.7.1 line; neither has an upstream state).**
- tlsbonus-01: SimplifyCFG's FoldBranchToCommonDest takes no load of a thread-local variable as its bonus instruction.
  Census: 200 base reads of D_16dc098 unfolded where every opt from 3.7.1 to 9.0.0 folds the shape (c296/ctlu); 909 folded
  by other routes, which the rule leaves alone (isSafeToSpeculativelyExecute is not touched: the blanket rule unfolds
  0xcbc5a0 against the base). Alone: 3 functions change, 0x618b00 and 0xb1a200 equal, draft 0xcb8240 nearer, 0 lost.
- ltopre-01: the link stage's GVN does no scalar PRE (GVN(NoLoads, NoScalarPRE), set only in addLTOOptimizationPasses);
  load PRE and every per-unit pipeline unchanged. Census: link scalar PRE fires in 3 functions of the module, the base
  agrees with none; stage 1's 136 are all agreed. Alone: 2 functions change, 0x307330 and 0x402110 equal, 0xc1ac70
  unchanged (81/97), 0 lost. FLAGGED WEAK: three sites, two rows.
The same install carries a thirteenth patch, lxadd-01 (a locked exchange-add one micro-op in the btver2 scheduling model,
round 295E): a code-generation model rule independent of this decision, which the supervisor records as its own decision.

**What was excluded.**
- Whole-program internalisation: refuted by kept returns (D50's addendum; 259B with one call site too); it also deletes the
  unfinished module's unreached functions.
- Every odr definition internal, used or not (279C's Lo): 28 claimed functions deleted.
- A fitted link inline threshold: the 20 base-destructor witnesses want one in (180, 205]: a fit to three callees, not
  taken.
- Helper functions the base lacks (279C's external flag reader and setter): the gate held with them (c283/gate3.log) but
  the base has no function that returns the thread flag (the smallest of the 542 readers of GOT slot 0x16d80f0 is
  0x618b00) and no `mov [rdi+0x40], esi; ret`: refused.
- Per-file optimisation levels (stage 1 -O1 or none for the four rows' units): flags are per prefix.
- The two thresholds of form h (stage 1 -bonus-inst-threshold=0, link -enable-pre=false): each fitted to two rows; the
  link setting also turns off load PRE, which draft 0xc1ac70 shows the base's link had. Replaced by the two narrow rules.
- Stage 1 as -O1, -flto (PrepareForLTO), -enable-pre=false, -enable-load-pre=false: each measured above, none holds the four
  without losses (or at all).
- A second -O2 in place of the link pipeline (279C's D forms): loses the same rows and six more.

**What stands against.**
- ltopre-01 rests on three sites; nothing excludes a link stage whose GVN never sees stage 1's phi (an earlier link pass
  rewriting it) or a stage 1 that ends differently. "No GVN at the link" is excluded (281D's constructors).
- tlsbonus-01 is narrower than any reason found for it (a thread-local access is a call until the linker relaxes it, which
  would stop every speculation route; the base takes the others). The 200 unfolded sites are read from the address
  position, a code-generation signature measured on the module's five sites, not source by source.
- The 20 base-destructor witnesses still want a lower link threshold (6 of 20 at stock).
- The unit map: stage 1 is per tree file; where a row shows two tree files were one unit they become one file
  (user_malloc.c: 0x1b00c0 with its callers). No map of the base's units exists.
- The seven flag writers keep a four-instruction residual (107 of 111); 0x13f33a0 (the base calls where the build jumps)
  is not opened; 0xcbc5a0's usable-test order (281D's (a)) is not given by the form.

**Trigger to revisit.** A base function that shows a link-stage scalar PRE (ltopre-01); a plain `(test) || thread-local`
branch that the base folds (tlsbonus-01); a row that needs a function the source defines with external linkage to be
local; a claimed function deleted because its only written caller inlines it (write the second caller, do not weaken the
rule); a split static whose base addresses are not the whole object's; the 20 base-destructor witnesses explained by
something other than a threshold.

## D84. The locked exchange-add is one micro-op in the game line's CPU model (2026-11-15)

**Question.** Fifteen destructor pairs differ from the base by one register exchange in a loop
over 0xa0-byte elements that each release a Name: the base has the scaled index in rdx and
the Name's id in rcx, the build the reverse.

**Evidence.** Round 287E, with an assertions build of 3.7.1's `llc` used only to read the
scheduler: it is an issue-width hazard, not a heuristic. The btver2 model gives `lock xadd`
two micro-ops (WriteALULd and WriteRMW) against an issue width of two, so after a
one-micro-op compare it waits and the bottom-up scheduler takes the sunk address add first.
Round 292E: no scheduler option holds every row (top-down loses 18, the scheduling model off
12; 3.7.1 already schedules bottom-up only); the model is byte-identical from 3.6.2 to 4.0.0.
Round 295E: the later upstream model (r343671, 2018-10-03, first release 8.0.0) sets WriteRMW
to zero micro-ops for everything: as it stands it loses four rows, all `cmp dword [mem], 0`
where the base keeps two micro-ops, and moves the `lock cmpxchg` functions away. The locked
exchange-add ALONE at one micro-op (one InstRW) changes six functions of the module, loses no
row of 5,701 and makes 0x101ece0, 0x1271520 and 0x128ef90 equal with their D2s; the wider
forms hold the rows and move two `lock inc` drafts against the base.

**Decision.** `tools/patches/llvm-3.7.1-lxadd-01-locked-xadd-one-micro-op.patch`, the
thirteenth patch of the game line. A local rule: it has no upstream state and Sony's
authorship of it is not shown.

**Excluded, with what each costs.** A compiler barrier after the atomic operation in Name's
release (the three drafts equal, 43 claimed rows lost: the deleting destructors whose inlined
body holds two or three releases go over the inline threshold; the same for a barrier at all
201 atomic sites and for a signal fence). `-misched-topdown` (18 rows). `-schedmodel=false`
(12). r343671 as it stands (4).

**Stands against it.** One loop shape carries it. The module cannot tell it from the wider
forms except by two far drafts.

**Trigger to revisit.** A base block where a locked exchange-add is scheduled as two
micro-ops; or a `lock inc` or `lock dec` block that needs one.

## D85. The link stage's inliner runs at a threshold of 175 (2026-11-16)

**Question.** D83 builds the game module in two stages; its link stage (`opt -std-link-opts`) builds the inliner at the
stock threshold, 225. Does the base show the link's inliner at another threshold, and which?

**Census (round 305C, c305/: parse.py, join.py, basechk.py, link_sites.tsv).** The gate's own link command over a copy of
build/base/game/module.bc with the inliner's remarks (output identical to module.lto.bc): 1,362 decisions (514 inlined,
823 too costly, 16 never, 9 varargs). Joined to the base (a claimed caller's row, else the base read: does the caller's
base code call or jump to the callee's address): 1,190 sites with a known base decision. Far callees (out of line below
the linkonce stretch 0x1323040 and more than 0x2000 from the caller: a cross-unit call only the link can inline): the
base inlines 463 sites at a credited cost of 130 or less (Object016b9108's D2, 455 sites at 130; 0xb20610 130; 0xc29c00
75; 0xc9cf90 10) and keeps 69 at 175 or more (the witness bases Object00ccfd00 and Object00ced570 175; 0xc23ea0's
constructor 175; 0x777d30 195; 0x751ca0 and 0x1b59d0 210; Object00c1b7f0 215; 0x3441e0 215). The window is (130, 175]
(credited costs; LLVM inlines when cost < threshold); without the call credit (160, 205]. No hinted callee has a known
cross-unit decision; every far callee contains a call and is external before internalisation; no noreturn or cold caller.

**No stock setting gives it (tools/cc/src/llvm-3.7.1.src).** Every 3.7.1 link driver builds the inliner
default-constructed: LTOCodeGenerator.cpp:542, tools/gold/gold-plugin.cpp:727, opt.cpp:248 (-std-link-opts),
PassManagerBuilder.cpp:647: `createFunctionInliningPass()` = SimpleInliner() (InlineSimple.cpp:85) = Inliner(ID) with
InlineLimit, cl::init(225) (Inliner.cpp:50, 67-68). -O2 is computeThresholdFromOptLevels(2, 0) = 225 (InlineSimple.cpp:
62-72; -O3 275, -Os 75, -Oz 25). No stock value lies in the window; only the C API's
LLVMPassManagerBuilderUseInlinerWithThreshold (PassManagerBuilder.cpp:616-619) or the option takes another number: a
value the link's driver chose.

**Decision.** tools/game_module.py runs the link stage with `-inline-threshold=175` (one option; stage 1 unchanged).

**Measured (round 306C, c306/).** Gate on cd087bd2 with the option alone: every row equal but the four derived
destructors whose base destructor lies at the adjacent address in its own tree file (0xa2a670, 0xa2b360, 0x13e3d40,
0x147ea40). Each adjacent pair written as one unit (leaf_00a2a290.cpp with the two derived classes, leaf_013e3c00.cpp,
leaf_0147e900.cpp; rows re-pointed, four files removed): equal (the unit's own pipeline inlines its own destructor, as
an adjacent base address says it did). The three witness bases Object00c1b7f0, Object00ccfd00, Object00ced570 with
their destructors in their own files (6 rows) and the vtable rows 0x16b8118, 0x16b92f8, 0x16b96c8 named for them: at
225 that lost 44 derived destructors (round 302C); at 175 every row equal. Opened besides: 0x2a8880 (a creator whose constructor the base
calls), 0x134cdf0; 0xc23ea0 is equal by quick_diff --module but not claimed: its constructor 0xc24000 is unmatched and
the layout cannot place the call. Object016cb168's destructor (0x13ada50,
in the linkonce stretch) written inline in its header: its two rows and its four derived destructors equal, and the
linked module through the link stage at 131 and at 175 gives identical IR (5,847 rows equal by the sweep); 130 loses
487 rows (Object016b9108's D2 at 130), 176 loses 13 (the witnesses at 175), 225 loses 47. The tree is indifferent to
any value in the base's window (130, 175]; 175 is its top.

**Against.** The exact value inside the window is not determined by the base (any of 131 to 175 gives the same module).
The window rests on 4 inlined and 7 kept far callees at its edges. The three adjacent merges are unit claims read from
adjacency (the pattern of src/game/user_malloc.cpp), not from a string.

**Trigger to revisit.** A far call site the base inlines at a credited cost above 130 that the tree keeps at 175, or one
it keeps at a cost of 175 or less: either moves or refutes the window; a link driver source naming a threshold.

**Addendum (the rebase onto main, same day).** Two deleting destructors main had claimed meanwhile (0x13e3e20, 0x147eb20) call their complete destructor in the merged units (cost 305 over stage 1's 225): the two classes' destructors are the implicit ones (the member at +0x70 a growable array, slot 2 the key function), which carry the inline hint: equal, with the base's and both slot 2 bodies.

**Addendum (round 763S, 2026-12-05): a callee at exactly 175.** hksi_hksL_checktable, written as an external
function, costs exactly 175 at the link (credit -40, null test 10, assertion 70, frame test 20, the two type tests
35 each, the error call 45; the second test's type reload is the stage-1 body's, merged by stage 2's GVN only after
inlining), and the base has it inlined at the link in eleven functions (round 754D: next 0xdeda10 byte for byte at
176). The comparison is strict (InlineCost.cpp:1286 `return Cost < Threshold`, InlineCost.h:80-82), so an inclusive
reading of the bound is a threshold of 176. Census (s763/census.txt: the gate's link command with the inliner's
remarks over the whole module): 48 sites cost exactly 175, all kept; 18 of them lie in 17 matched rows (FUN_00202f60,
FUN_013af040, 013af050, 013af0a0, 013af460, 013af510, 013b2b20, 013b2bd0, 013b2e60, 013b2e70, 013cbb40, 013cbbf0,
013cbca0, 013cbd50, 013cbe00, 013cbeb0, Object016cb7d0's complete destructor), each equal and keeping the call; at 176
all 17 inline. The bound stays 175, strict. checktable is a source matter: every form that gives the base's
unfactored test keeps the reload and costs 175 (forms with the load merged at stage 1 cost 140 to 170 and give other
bytes); a third argument (the type name passed by the caller) costs 170 and gives next byte for byte, but the bytes do
not distinguish it and nothing names it, so it is not adopted. The eleven stay drafts.

## D86. Stage 1's bitcode is written without the use-list order (2026-11-16)


Question. The tree keeps the use-list order at every bitcode boundary of the two-stage game module (D83): stage 1's
unit bitcode, llvm-link, opt -internalize, the link's opt. Which boundaries did the original's build write it at?

Evidence (sources: tools/cc/src/llvm-3.7.1.src/tools/clang).
- lib/Driver/Driver.cpp:1554-1557: with -flto the backend action's output type is TY_LTO_BC (TY_LTO_IR under -S).
- lib/Driver/Tools.cpp:3057-3062: the driver passes -emit-llvm-uselists only when the action's type is TY_LLVM_BC
  ("For LTO, we don't need to preserve the use-list order, since serialization to bitcode is part of the flow").
- include/clang/Frontend/CodeGenOptions.def:159: EmitLLVMUseLists defaults to 0.
So a 2016 `clang -flto -c` wrote each unit's bitcode without the order; libLTO then read the units, linked, optimised
and generated code in one process, with no bitcode written in between. The tree's llvm-link, opt -internalize and the
link's opt keep the order (llvm-link.cpp:66-69 and opt.cpp:183-186, -preserve-bc-uselistorder cl::init(true)),
standing for that one in-memory run.

Measured (scratch e324/). Every one of the 4,767 units' stage 1 rewritten with `-Xclang -no-emit-llvm-uselists`
(s1one.sh: the command of tools/compile_cpp.sh --ir; without the option it reproduces the tree's unit bitcode byte for
byte), the module built by tools/game_module.build itself (mod.py). Control (the tree's own stage 1 through mod.py):
0 of 7,122 functions differ from build/base/game/module.o. With the order dropped, 5 of 7,122 functions differ
(q1_fdiff.txt; again on HEAD's sources, q1_fdiff_head.txt, 7,125 functions, the same 5), none a row: 0 rows lost,
0 gained. Drafts: 0x13d2490 43/52 -> 49/52 (the loop's two induction variables now in the base's order: 0x90 in edx,
0x40 in esi, the stores in the base's order); 0xf2bd20 (D1, D2) 51/544 and 0x11f7800 (D1, D2) 51/502 unchanged (one
add scheduled one place later). `tools/build.sh gate-all --full` with the change: gate OK, .text .relro .data
identical to the base (gate.txt).

Decision. tools/compile_cpp.sh --ir writes stage 1 with `-Xclang -no-emit-llvm-uselists`; every later boundary keeps
the order. The unoptimised bitcode (game/ir/) keeps it: it stands for the front end's in-memory module of the same
process that runs stage 1.

Against. The sweep moves five functions only; the evidence for the change is the driver's source, not the bytes, apart
from one draft moving toward the base. The tree's later boundaries keeping the order is an emulation of one process
and is exact only if reading a module back with its order reproduces the in-memory lists (the order's purpose,
Tools.cpp:3057-3060).

Trigger to revisit. A row lost or a draft moved away that traces to a use list read back at stage 1's boundary; a
driver of the original's link known to write bitcode between the link's steps.

**D82, addendum (2026-11-16, rounds 350D and 356D): every constant a function reads is compared at the width its instruction reads, in both regions.** The single-function check (tools/match_check.py `constant_reads`) and the gate's layout (tools/layout_link.py `rodata_constant`) compare each merged pool entry (.rodata.cst4/8/16) a function reads with the base's bytes at the address the base's own instruction refers to, over the operand's full width. Before it, a library entry was placed by its run to the first NUL byte and one lane of a 16-byte mask was compared: five library rows (0x523b0, 0x52630, 0x528b0, 0x52b30, 0x52db0) held a sign mask of four -0.0 lanes where the base's has 0 in the fourth. Fault test: the tool change alone fails the gate on exactly those five rows (d356/fault_test.txt). The source is corrected (a three-lane negate, `_mm_setr_ps(-0.0f, -0.0f, -0.0f, 0.0f)`); no row was removed. Over all 9,294 rows: 4,582 constants compared (286 library, 4,296 game), 0 differences; `gate-all --full` OK. Trigger: a read-only constant reached by a form the check does not resolve (it reports the count of symbols not found: 0 today).

## D87. tlsbonus-01 is removed: the fold it forbade is the base's (2026-11-16)

**Question.** D83 adopted two local rules with the two-stage module. One of them, tlsbonus-01, kept SimplifyCFG's
FoldBranchToCommonDest from taking a load of a thread-local variable as its bonus instruction. It was adopted on three
functions (0x618b00, 0xb1a200 and the draft 0xcb8240). Its own header recorded the base's census: of 1,158 reads of
D_16dc098, 909 have the IR folded (903 read `movb; xorb 1; testb 1`) and 200 have it in two blocks. Is the rule right?

**Evidence.**
- The 200 (round 316B, b316/; round 318B, b318/): with the flag read through a function DEFINED in one unit
  (`threadMayUse()`), stage 1 sees a call, the link inlines it, and the reader's test is `br i1 (load i1)`, which the
  stock fold cannot take (its condition is no compare): the base's bytes for that family, with no rule. The base holds
  no body of such a function because its link discarded unreferenced functions: of the game's 16,223 functions 2 have
  no reference, against 45 of 95 in the native objects (b318/census.log).
- The rule is inert (round 322B, b322/rule_off.tsv; round 364C, c364/res/cmp_offoff.tsv): with those readers on the
  accessor, the module built with the rule off at both stages equals the installed compiler's in every function
  (0 of 7,776 on 33e617eb).
- The 903 (round 364C, c364/t1/P_*.tsv, var/P/, variantP.patch): with the test written in place as a plain `if` over
  the object's flag and the thread flag, and the rule OFF at stage 1, the base's form appears at all eight readers of
  that shape the tree has: stage 1's InstCombine makes the flag's branch `icmp eq i8, 0`, the STOCK
  FoldBranchToCommonDest folds it with the thread-local load as its bonus, the link's GlobalOpt shrinks the flag, and
  `and (icmp eq i16), (xor i1 .b, true)` reaches code generation. With the rule on, never. Sweep: 6,560 game rows the
  same, 0 lost; 13 drafts toward the base.

**Decision.** The patch is removed; the game line is LLVM 3.7.1 with twelve patches. Installed 2026-11-17 (tools/build_llvm.sh 3.7.1: clang-3.7 sha256 70083202..., opt ec9164d0...). The rule forbade what 903 sites of
the base show. One local rule of D83 remains (ltopre-01), and lxadd-01 (D84).

**Against.** Variant P is measured on eight readers through two sources, not on the other sites. 0xe70cc0's form
(`mov al, [rax]; and al, 1; je`) is neither family.

**Lesson recorded.** A rule's census counts the sites it contradicts as well as the ones it fixes; this header's own
numbers (909 against 200) said the rule was on the wrong side.

**Trigger to revisit.** A reader whose base form needs the load NOT taken as a bonus under a source form that is not
the accessor's.

**D82, second addendum (2026-11-17, round 373E): a folded destructor is resolved by its vtable PAIR, wherever the pair lies.** The proof of a call to a destructor folded at the link (tools/base_elf.py `folded_destructor`, `destructor_pair`, `source_destructor_slot`) no longer assumes the destructors are a vtable's first two slots: the complete and deleting destructors are the one pair of adjacent slots k, k+1 where the function at k+1 calls the one at k (or the body k's five-byte jump enters, D45); a D1/D2 reference must equal that entry, a D0 slot k+1; exactly one k may qualify; where the compared object emits the class's vtable its own destructors must sit at the same k and k+1. A vtable with no such pair is refused as before. Witness: the fifteen fade rigs (0x13d1730 and copies: destructors at slots 2 and 3, findElement at slot 0). Fault tests, all refused (e373/t0c.log): another class's D2; the class's own D0 named for its D2; slot k+1 not calling k; slot k another class's D1; two pairs; a source vtable with the destructor at slot 0, at slot 1, or D0 before D1. Known gap, to close: tools/check_elf.py's per-row cache key does not include the source vtable's slots (the uncached layout stage resolves by the field's address on every run and still refuses a wrong slot).

## D88. The barrier in compareAndSwap is removed; 473 rows return to drafts (2026-11-21)

**Question.** Since round 280D the wrapper `compareAndSwap(int *, int, int)` in src/include/tlg_game_node.h held an
empty assembly statement after the exchange (`__asm__ __volatile__("" ::: "memory")`), listed as the one exception in
tools/dev_native_allow.txt. It reproduced the base's `pushfq; pop rax; push rax; popfq` after a 32-bit `lock cmpxchg`
with a constant zero expected (6,415 of the game's 20,959 exchanges: the wait loop of the creation spin lock), which 35
source forms without it did not. Is it the developers' code?

**Decision (the maintainer, 2026-11-21: "no barriers. thats not dev native"; then "remove it").** It is not. A
statement that emits nothing and exists to steer the compiler fails the project's own test (CLAUDE.md), whatever it
reproduces. The statement and its allow-list entry are removed. The same ruling refuses the two barriers that would
have made the reader count's release equal (round 372B, 6 rows gained and none lost: not adopted).

**Cost, measured.** With the statement removed the gate fails on 473 rows of the game region (445 on ad0c2b23, 28 more
on 17f09879: every claimed function that inlines the lock's wait loop: the creators above all). Each is returned to a
draft: its line leaves config/matched.base.txt and its file carries a NONMATCHING line naming this decision; no source
was changed to hide the difference. The gate then passes: 9,418 rows on 17f09879. This is the one case in which rows
leave the table: by the maintainer's order, because the source they were claimed with was not the developers'.

**What is known of the open shape.** The exchange's flags are copied across something that clobbers them, only where
the expected value is the constant zero and the exchange is 32 bits wide; with an expected value that is not a constant
the same wrapper gives `lock cmpxchg; cmove; cmp; jne` and nothing is copied. Forms tried without success: the two
__sync builtins, the __atomic strong and weak forms, wrappers returning the old value or a bool, 20 lock loops.

**Trigger to revisit.** A source form or a property of the original compiler (a public LLVM change between releases,
a PS4 driver default) that gives the flags copy: then the 473 return by re-measurement alone.

## D89. A pointer the base stores once with a constant: a row of local data of its own kind, proven from the base (2026-11-22)

**Question.** The game's ASSERT reports through the handler pointer at 0x5ace510: `if (handler) handler(msg, "ASSERT"); else puts(msg);`. The base keeps the null test at every one of its 377 sites and, behind it, runs FUN_00b8a440's body inline (the thread-local 0x16dc080's slot 2), where a compile with the variable external calls through the loaded pointer (`mov rax, [g]; call rax`; round 432E, e432/t1.cpp). How does the gate's module give the base's sites?

**Evidence (e435/region.txt, region_summary.txt; tools/module_boundary.py once_census over every RIP-relative operand of the library, the game and the CRT, and every dynamic relocation).**
- 0x5ace510: 378 accesses in the whole executable; one store, `mov qword [0x5ace510], rax` at 0xb8c34f in FUN_00b8a480 with rax from `lea rax, [0xb8a440]` at 0xb8c33a (a constant, FUN_00b8a440); 377 loads, each `cmp qword [0x5ace510], 0`; no other width or offset, no `lea`, no relocation; no load called through.
- 0x593a588: 6 accesses; one store at 0x1bd073 in FUN_001bd010 of `lea rcx, [0x2034c0]`; 5 loads, each `cmp qword [g], 0`, and behind the test the base calls 0x2034c0 DIRECTLY (0xc6cb63): OptimizeAwayTrappingUsesOfValue's direct call, the stored function too big to inline.
- The contrast, 0x57ad998: one store at 0xeb467b in FUN_00eb45d0 of `lea rcx, [0xebf3f0]`, and nine `call qword [0x57ad998]` with no null test: a variable the optimiser did NOT see as local and stored once (it would have made the calls direct). The proof refuses it.
- Region-wide: of the game's 8-aligned data words read by game code, 6,005 have one qword store; 387 of them have only whole qword loads otherwise and no address taken; 8 of those store a constant, two of which are only null-tested (the two above). The six others pass or store the loaded value (a use the rewrite does not touch), which the proof does not judge and refuses.
- The mechanism (llvm-3.7.1.src, read): GlobalOpt.cpp:1706 (only a variable with local linkage reaches ProcessInternalGlobal); GlobalStatus.cpp:78-123 (stored once: one value besides the initial one; a store of its address or a call taking it refuses, :79-81, :153-158); GlobalOpt.cpp:1807-1835 (the StoredOnce branch calls OptimizeOnceStoredGlobal), :1555-1588 (a null initial value and a constant stored: OptimizeAwayTrappingUsesOfLoads), :738-800 and :677-736 (a call through a loaded value made direct, loads and stores through it rewritten; a compare with null has no case and stays).

**Decision.** A row `<symbol> once <function> <unit>` in config/local_data.base.txt. tools/module_boundary.py once_proof accepts it only when the base shows exactly one store in the whole executable, whole-width, of a constant address (a `lea` before it with no call, jump or ret between), inside <function>; every other access a whole-width load compared with null and nothing else; no load called through; no `lea`, no other width or offset, no relocation. tools/game_module.py makes a proven row's variable internal with the one-bit rows (the same `opt -internalize` step, symbol table compared) and refuses the module unless its units' unoptimised IR stores the variable exactly once, of a constant, in <unit>; no writer is generated. tools/layout_link.py proves every row in the gate, used or not. The one-bit proof (D74 and the D82 addendum) is unchanged: `local_rows` returns the one-column rows only, and `--local` prints the five existing rows' proofs byte for byte as before (e435/local_before.txt, local_after.txt).

**Self-test** (`tools/module_boundary.py --self-test`): 0x5ace510 and 0x593a588 accepted; 0x57ad998 refused (called through); 0x5ace510 with the wrong storing function refused; made-up functions refused with their reason: two stores, the address taken, another width, another offset, a value stored that is not a constant, a load called through, a load passed on, never loaded.

**What it can still miss.** As the tool's text: an address formed otherwise than RIP-relative or by a relocation; a stored register's writer read in text order, not by path; a use beyond WINDOW instructions or after a copy (read as used, refused); whether the source called through the pointer (the module's bytes measure that, not the proof); a second store in a unit not yet written.

**Excluded.** Defining the handler `static` in one file (every ASSERT site in every unit reads it: the source declares it for every file, as the one-bit variables); a stand-in writer generated by the gate (the stored value is a function of the game: the base's own store, in its own function, is what the module must hold); widening the one-bit proof to pointers (its conditions are about a shrunk byte and stay as written).

**Trigger to revisit.** A once-stored row's variable called through, or read at another width, in a function not yet written (the proof reads the base, so this cannot appear) ; a module unit that stores the variable a second time; a once-stored constant whose readers pass the value on (the six of the census) wanting a row: a proof of its own.

### D14 addendum (2026-11-22): a slot the loader fills with an import is compared by the import's name

**Question.** A vtable the link folded into another is proven slot by slot (`merges`). A pure virtual slot holds 0 in the base's file: the loader fills it through an R_X86_64_64 dynamic relocation that names `__cxa_pure_virtual`. The proof compared the base's word with the module's and so refused every vtable with a pure slot (round 445B: `_ZTV17RefHolder013974c0`, folded into the all-pure vtable at 0x16d7b30).

**Decision.** `tools/base_elf.py` `_merge_refusal`: where the base's slot is filled by such a relocation, the module's slot must name the SAME import with no addend; anything else refuses the row with the import's name in the message. Every other slot is compared as before. The comparison is exact: it adds a case the proof could not judge and loosens none it could.

**Evidence.** 0x16d7b30: two slots, both relocated to the pure-virtual import (round 442E, scratch e442/table.txt); the gate passes with the row and refuses a module slot naming any other symbol (round 445B, scratch b445/gate2.log).

## D90. A relocation's target is its row first, its FUN_ name second (2026-11-22)

The tree names a virtual by the address of the first implementation found
(`virtual void FUN_0137ba50();` on Class137ba70), and C++ makes every
override carry that name: `Object016b1308::FUN_0137ba50` is a different
function, at 0x964240, with its own row. `BaseElf.address_of` resolved such a
symbol by its FUN_ component to 0x137ba50, so a this-adjusting thunk to the
override (0x9643d0: `add rdi, -0x30; jmp 0x964240`) read as a wrong target.

Rule. A relocation's symbol is placed, in order:
1. by the function table's own name for it (config/functions.base.txt), as before;
2. by the row table: the one row of config/matched.base.txt whose symbol
   column is exactly this mangled name, when one address alone carries it and
   the name has external linkage (not `_ZL...`, not an anonymous namespace,
   not a compiler-given name such as `_GLOBAL__I_a` or
   `__cxx_global_array_dtor.N`, which several units define, each with its row);
3. by a destructor's vtable pair, a vtable's row, as before (D15, D12, D14);
4. by the name's FUN_/D_ component, as before.
What this cannot place stays unplaced and unverified: a symbol with no row
of its own and no FUN_/D_ component. An override no row carries reads by
rule 4 as the base virtual's address; the base's own field refuses it
(thunk 0xb41630: "base refers to 0xb414a0, source to 0x4340") unless the
override's body was folded onto that address (D15), which is then its address.

Measured and rejected (round 450A, impact.txt): leaving such an override
unplaced (a member `C::FUN_<x>` whose name and signature a row carries under
another class). It would unplace six symbols referenced by claimed rows whose
base field IS the FUN_ address: the D15 folds hkOArchive::FUN_000089f0 (onto
hkOstream's 0x89f0) and hknpReservedEvent1..3::FUN_00040be0 (onto 0x40be0),
and the owners' own unclaimed members Object014068b0::FUN_01408960 and
Object0148c070::FUN_0148d930 called by their derived classes' rows. Rows
alone cannot tell an override from a fold or from the owner's member; the
base's field can, and rule 4 leaves the check to it.

Kept by name (census C, 92 symbols, 89 references from claimed rows in the
game module): a free FUN_<x> spelled with another parameter guess than its
row's (`_Z12FUN_013dfda0P14Object013e2650` against the row's
`_Z12FUN_013dfda0P12Fade013d2490`), a member spelling of a free row
(`Object00cd91f0::FUN_00cef2e0` against `_Z12FUN_00cef2e0P14Object00cef2e0`),
a free spelling of a destructor row. These name the address and nothing
else; the signature is a guess (match_check.resolve_symbol) and the ABI is
the same.

Census (game module, round 450A, scratch-archive/a450/census.txt): 7 member
symbols named by another class's FUN_ address (6 overrides of 0x137ba50's and
0x137ba70's slots, and hkTransform::FUN_00010a70, a class guess); 21 symbols
whose own row is not at their FUN_ address (overrides of 0x137ba50, 0x4340,
0x1af750 and others); none referenced by a claimed row, so no claimed row
passed against a wrong address (no gate hole). They blocked the thunks
0x9643d0, 0x9667c0, 0x96a480 and 0xb41630.

## D91. The Sony SDK objects at the head of the game region, [0x1a3a70, 0x1afa60), are separate objects outside the game module: src/sce/ (2026-11-22)

**Question.** The base CALLS the 13-byte FUN_001a44c0 (24 sites), FUN_001a6f10 (37 sites), FUN_001af030 (4 sites in
UpdateSubresource and its siblings) and the 0x1a7180 group (24 sites each for 0x1a7180 and 0x1a72f0) where the tree's
link stage (D83, inliner at 175, D85) would inline them. Are the functions at the start of the game region separate input
objects that the game's link stage never saw?

**Evidence (scratch b454/).**
- .eh_frame, re-walked from the eh_frame_hdr table (eh1.py, step1_runs.txt, step1_funcs.tsv): the single game CIE
  (0x15ef858, 16,223 FDEs) begins at 0x1afa60. Below it, six CIEs cover [0x1a3a70, 0x1afa10), one object each (D44):
  0x15ee984 0x1a3a70-0x1a3a9d (2 functions: the GNF container's texture size readers, tlg_sce_gnf.h);
  0x15ee9c4 0x1a3ac0-0x1a6edd (29: surface tiling, the 0x80d30000 codes; it STRADDLES 0x1a3e00: five of its functions,
  0x1a3ac0 to 0x1a3c50, lie below the D6 split);
  0x15eed3c 0x1a6ee0-0x1a705d (11: power-of-two and bits-per-element helpers, table 0x14d2e20);
  0x15eee34 0x1a7060-0x1a740f (10: the data-format table 0x14d2e60 and the element-size table 0x14d2ee0);
  0x15eef4c 0x1a7410-0x1af730 (69: tilers/detilers through a table of its own functions, surface copies, 0x80d3000x);
  0x15ef7bc 0x1af730-0x1afa10 (5: the shader binary reader, messages "Error: shaderBinarySize %u is not equal to
  Program size %ld", "Error: shaderBinary is NULL.").
  The error-code family 0x80d3xxxx is Sony's GpuAddress library's (round 451C's reading); 0x80d30000/0x80d30001 occur
  at 172 sites, all inside these objects, none elsewhere in the executable (immg.py).
- Never inlined above the boundary (calls.py over every function, callsum.py, refs.py): every use of a range function
  from the game object is a direct call (45 game callers, 0 with a row); the data the range's functions read (its 22
  tables) is read by no function outside the range (refs.py: the only shared address is the stack canary's GOT slot);
  its error codes appear nowhere else. Calls cross between the SDK objects too and stay calls (0x1a6f10 is called from
  0x15ee9c4 and 0x15eef4c, 37 sites).
- Inlined inside one object: 0x1a6f70 holds 0x1a7000's body (the same range check `cmp 0xc` and table 0x14d2e20, read
  by those two functions alone), while 0x1a7000 is called from 9 sites of the OTHER objects: each object was compiled
  at -O2 as a unit; there was no link-time inlining across objects.
- The compiler: every one of the 49 rows of the range is equal compiled ALONE by the game line (3.7.1, the src/game/
  flags, no link stage), and equal with each base object's units linked into one module and optimised once
  (score_range_{base,grp,alone}.txt: 49/49 each). FUN_001a3a80 (src/libs/, NONMATCHING under the 3.3 line since round 25,
  "3.6.2 to 3.9.1 compile this file to the base's bytes") is EQUAL under the game line alone; FUN_001a3a70 equal under it
  too (lib3a/).

**Measurement (build_var.py; control: full/module.o == build/base/game/module.o, 0 functions differ).** The game module
without the 36 range units (rest/module.o): every function other than the 52 removed is byte-identical (objcmp; the 85
`__cxx_global_array_dtor.N` bodies identical as a multiset, 6 renumbered); match_check of the other game rows against it:
7,357 of 7,400 at 1.0 with right targets; the other 43 are compiler-local `__cxx_global_array_dtor` rows that score the same on the baseline module_0.o (the scratch scorer has not the gate's alias proof): 0 rows lost. Rows inside the range: 49/49 equal alone and per object. Drafts: 0x1a3a80 becomes equal (+1 row);
0x1aac10, 0x1aac50, 0x1af9d0 unchanged (scheduling and LSR residuals, not the module). The witnesses' callers have no
source in the tree (0x12fd790 group, 0x1307080 etc. were not taken because of the inlining); 0x13121f0's draft (c451)
needs a header diff that no longer applies to main and was not rebuilt: c451's probe, which keeps FUN_001af030 out of
line, is the same codegen fact (133/145, a store-order residual of its own).

**Proposed rule.** A prefix `src/sce/` (Sony SDK objects linked into the game executable, built with the game's
compiler): its own line in config/flags.base.txt, the game line's compiler and flags verbatim; outside tools/game_module.py's
MODULE_PREFIX, so tools/gen_ninja.py gives each unit its own object as for src/libs/ (no rule in the tools beyond the
prefix). Membership by the base object: a unit goes there when its functions' FDEs name one of the six CIEs above;
the range is [0x1a3a70, 0x1afa60). The D6 compiler split is then by object, not 0x1a3e00: the objects of 0x15ee984 and
0x15ee9c4 move to the game compiler with the rest of the stretch (0x1a3a70 and 0x1a3a80 move from src/libs/unknown/).
Rows are re-pointed (TU column), never removed. A unit of src/sce/ holds the functions of one base object only; two
functions of one object that inline each other (0x1a6f70 and 0x1a7000) are one file.

**What it excludes.** A third compiler for the stretch (the game line holds all 51 functions measured); the stretch as
part of the game's link (four call witnesses at 89 sites, and the 0x1a7000 body inlined within its object but called
across objects); a per-function attribute or noinline (banned, and the bytes show object boundaries, not attributes).

**What would refute it.** A function of [0x1a3a70, 0x1afa60) that only matches inside the game module; a game function
that holds an inlined body of one of these objects; a row of the range whose data reference needs the module's
stand-in form (direct to a game object) rather than its own object's definition or the GOT.

### D82 addendum 3 (2026-11-22): a lookup table the compiler leaves in read-only data is compared whole

**Question.** SimplifyCFG turns a switch or a compare against a constant table into a lookup table in the module's plain read-only data, with no symbol of its own; the function reaches it with `lea r, [rip + table]`. The layout step could not place such a function: it searched the base for the constant by its bytes and found a short literal thousands of times (round 462E: FUN_012fd020 and the 61-entry table at 0x15252d0).

**Decision.** `tools/layout_link.py` `rodata_table_access`: for a `lea` of the module's read-only data, the table's extent runs from the address taken to the next offset of that section any PC-relative relocation of the object reaches (or the section's end), and the WHOLE extent must equal the base's bytes where the base's `lea` points; otherwise the row is refused, as `rodata_constant` refuses a read. The comparison is exact: it adds a case the step could not judge and loosens none.

**Evidence.** FUN_012fd020 equal with the table at 0x15252d0 compared in full; the gate passes with every other row unchanged (round 462E, scratch e462/commit1.log).

## D92. The unit pipeline's LoopUnswitch unswitches a loop on a branch whose whole condition is invariant: unswitch-01 (2026-11-24)

**Question.** The base splits loops on a count being 0 in a form only a non-trivial LoopUnswitch gives: group R
(FUN_013e5560 and five copies, `sets.at(i).frames.resize(count)` over each key's frame set) has the resize's shift
hoisted above the test (LICM before the clone) and the zero copy specialised (GVN after it), 425 bytes where the plain
loop gives 288; the slot 3 resizes of the track classes (441 and 457 bytes against 304) are the same. LLVM 3.7.1's -O2
builds the unit pipeline's LoopUnswitch with OptimizeForSize (PassManagerBuilder.cpp:247,
`createLoopUnswitchPass(SizeLevel || OptLevel < 3)`), and UnswitchIfProfitable refuses every non-trivial condition under
it (LoopUnswitch.cpp:691, after the cost test at :681). Today the game's unit pipeline performs no unswitch of any kind
(round 544D, variant notriv: with trivial unswitching off too, 0 of 6,568 units change). Which state of the pass did
the base's compiler have?

**Evidence (scratch d544/, d547/, d548/).**
- Mechanism (d544 step1_mechanism.txt): the link pipeline (addLTOOptimizationPasses) has no LoopUnswitch; the order the
  bytes show (LICM before, GVN after) is the unit pipeline's (:246, :247, :263). The function attribute optsize is never
  set in the game (no -Os, no cold attribute).
- Method (d544 step3_variants.txt): stage 1 of every unit by the line's own opt with clang's exact -O2 pass list
  (`-mllvm -debug-pass=Arguments`), the pass replaced by a loadable copy of 3.7.1's LoopUnswitch.cpp with switches for
  each candidate kind; the module by the gate's own two-stage form. Controls: 6,568 (d544) and 6,569 (d547) unit
  bitcode files byte-identical to the tree's, 0 functions differ.
- The stock -O3 argument alone (the -O2 pass without OptimizeForSize): 5 rows lost, each a candidate kind:
  0x968550, 0x9685a0, 0x9685f0 (a select on a bool argument: `if (enable) f |= 4; else f &= ~4` in a loop; stage 1's
  SimplifyCFG has made it a select; the base keeps `test sil, sil; cmove` inside the loop, 0x96857c); 0xed1fc0 (a
  switch, sndx); 0xefae90 (the invariant part of `ids && i < idCount`, sndx).
- No loop-size threshold separates them: the per-unit sweep (d544 sweep_un.txt) puts the lost loops at sizes 9 to 12
  and the won ones at 17 to 58; the base unswitched larger loops than it refused.
- The rule (a branch on a whole invariant condition only, every prefix): 0 rows lost; 12 functions equal: group R x6
  (0x13e5560, 0x13fae50, 0x141ce50, 0x143d9c0, 0x1449480, 0x14677a0, 425 bytes), the slot 3 resizes x3 (0x13f0770,
  0x13f5e70, 0x14873b0, 441) and the same with a third value x3 (0x13f0fa0, 0x13f66a0, 0x1487be0, 457); 3 toward the
  base: 0x113f570 0.35 to 0.97 (last difference the latch's predicate form, `cmp r9d, 2; jge` against `cmp r9d, 1;
  jg`), 0xa70ec0 0.11 to 0.31 (the base's empty copy appears; not in the tree), 0xabbfd0 0.27 to 0.05 (the count test
  hoisted as the base; the entry's load order differs).
- Installed and gated (round 548D, d548/): tools/build_llvm.sh 3.7.1 with the patch (clang-3.7 sha256 4d0a07ca..., opt
  87f8d8ff...; before: 70083202..., ec9164d0...). `tools/build.sh gate-all` on 638fa731 with the new compiler (gate1.log):
  OK, 10,945 claimed functions equal, every row computed (cache 0 reused), .text .relro .data identical to the base.
  Merged with origin/main e926f2c5, the 11 functions equal in the merged module (match_check --obj), the 11 rows
  claimed (0 symbols change in the module from removing the notes); gate-all (gate2.log) and the hook's gate: OK,
  10,982 functions. Commit 11a642a5.

**The rule.** `tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch`, the thirteenth patch of the game line:
1. PassManagerBuilder.cpp:247: `createLoopUnswitchPass(SizeLevel || OptLevel < 2)`: from -O2 the pass is built without
   OptimizeForSize (nothing else of -O3: not the 275 inliner, not ArgumentPromotion).
2. LoopUnswitch.cpp, UnswitchIfProfitable, before the size refusal: a non-trivial unswitch is refused unless the
   candidate is a conditional branch (TI given) and the invariant found is its whole condition.
Unchanged: trivial unswitches, the cost test and its threshold (100), the second instance under
-extra-vectorizer-passes (off), the link stage. -O1 keeps the size flag; at -O3 the refusal of switches, selects and parts applies too (nothing is built at -O3
with this compiler). The library line (3.3) is another compiler. src/sce/ and src/game/sndx/
are built by this compiler at -O2 and take the rule: every src/sce/ and sndx row equal in both gates.

**Sites for and against.** For: the 12 equal and the 3 moved above. Against: none among the 14 base functions with two
loop copies whose drafts the rule does not give (d547 step4_fourteen.txt: each a developer's two loops over different
data, fields, strides or callees, or one helper called twice; seven of them are not drafts). The three exclusions rest
on matched rows: the select on 0x968550 x3, the switch on 0xed1fc0, the and-part on 0xefae90.

**Source forms the bytes exclude.** The loop unswitched by hand (group R: 440 bytes against the base's 425, round
514E); the plain loop under the stock pass (288 and 304 bytes against 425, 441 and 457).

**No public state.** Every release from 3.3 to 4.0.0 takes branches, switches, selects and and/or parts alike and builds
the -O2 pass with OptimizeForSize (d547 step1_public_form.txt; 4.0.0 moves the size refusal into processCurrentLoop).
The rule is a local rule like ltopre-01 and lxadd-01; Sony's authorship of it is not shown.

**What would refute it.** One matched row whose base bytes keep a branch on a whole loop-invariant condition inside a
loop that the cost test would allow (at most 100 instructions in 3.7.1's measure, not a copy of an unswitched loop).

**What it predicts.** Base functions whose loop is split on a value defined before it, the two copies sharing every
operand and one specialised by the folded test, come out of the plain loop with no source change. The two-copy census
(d544 step2_census.txt, detect.py) cannot count them: it finds 1,689 unwritten game functions with two similar loop
copies and a choosing test, an upper bound, since 435 matched rows hold the same shape from their source with no
unswitch (variant notriv) and the 14 drafts examined in d547 were all developer splits. The census's similarity does
not separate the families either (group R's copies score 0.63, 0x113f570 0.80, against 1.00 for 391 of the rows),
because GVN specialises the zero copy. The prediction is therefore per function: a loop over a count with an invariant
`if` inside that the base shows split is written as the plain loop.

**Against.** Two exclusions (switch, and-part) rest on one sndx row each, the select on one family of three. The rule
has three parts with no public state, where the evidence for each part is the row it saves. The cost threshold is the
stock 100 and the base's own budget is not measured beyond the sweep's window (lost 9 to 12, won 17 to 58).

**Trigger to revisit.** A matched row as above (refutes); a base loop unswitched on a select, a switch or a part of an
and/or (the exclusions are then too wide: narrow them to what the rows show); a base unswitch above the threshold's
reach.

**The decision and its bar.** Adopted. The bar set for it when it was held (round 544D) was ten functions equal with
none against AND a public form of the rule. The first leg is met (12 equal, 3 moved, 0 against, 0 rows lost in three
full gates); the second is not, and cannot be: no release in the tree has this state of the pass. It is adopted on the
first leg alone, on the footing of the line's other local rules (D83, D86, D87): the developers' compiler was a public
release with private changes, and the record of a local rule is its evidence, the source forms the bytes exclude and
the test that would refute it.

**What would refute it.** One matched row whose base bytes show a conditional branch on a whole loop-invariant
condition left INSIDE a loop that the cost test (threshold 100) would allow to be unswitched; or a second kind of
candidate (a select, a switch, an invariant part) shown unswitched in the base. Either removes the rule or changes its
exclusions, with the gate rerun.

**A cost of the method, recorded.** The line's compiler install is one directory shared by every worktree. The rebuild
of round 548D replaced it under two running workers and one landing, which failed in the hook mid-rebuild; nothing was
committed wrongly, and the workers rebuilt their controls. A compiler rebuild is run with no other worker and no
landing in flight, or into a scratch prefix (round 554E's way) until the gate has passed.

## D93. An ordered atomic does not modify a frame object that nothing before it captured or was handed to write: atomic-01 (2026-11-24)

**Question.** The base keeps a frame Name's index in a register across the Name's own seq_cst `lock xadd`, where
3.7.1 reloads it for the free: FUN_00489c30's one divergence (`mov edi, r14d` in the base, `mov edi, [rbp-0xb8]` in
the build; rounds 549E, 553E). The base also reloads at other sites. Which state of the compiler gives both?

**Evidence (scratch e553/, e554/, e557/, e561/).**
- Base census (e553/relscan4.txt): 2,878 sites in 314 functions keep the index across a call taking the slot's
  address and then across the xadd; 1,675 sites in 158 functions reload after the call and after the xadd (1,572
  after an indirect call, 97 after a direct one, 6 after a call through memory). No site keeps across one and
  reloads across the other.
- Mechanism (llvm-3.7.1.src, read): AliasAnalysis.cpp:335-346 answers ModRef for an atomicrmw ordered above
  monotonic (the cmpxchg form likewise, above it); MemoryDependenceAnalysis.cpp:619-621 then asks
  callCapturesBefore, which answers ModRef for anything that is not a call. Cut from the module (e553/f0.ll), the
  one load after the xadd replaced by the stored value gives the base's 73 instructions; the opt of every release
  from 3.7.1 to 9.0.0 keeps the load (round 553E).
- All 103 direct and memory reload sites read (round 557E, e557/s1/step1_table.txt): in 101 the value got into the
  slot through a call taking its address that the base reloads after (an out-parameter writer such as FUN_00c91140,
  or a call the base treats as writing it); in 2 (0x4c1050) by the caller's store, the address stored to memory.
  Every one loads the slot between that write and the xadd (the index for the table's address), so the reload after
  the xadd is never a first load.
- A sample of 60 keep sites, one function each, evenly over the 314 (e557/s1/K60b.txt, K60c.txt): 59 are the
  Name's own slot (one is a Name held in a register). In all 59 the value got into the slot by the caller's own
  store (57 of a lookup's result, 2 of a load), never by a callee; every later call taking the address is one the
  base keeps across (FUN_00d0c810, FUN_00cbc5a0, FUN_008ab9e0, ...). Kept across the Name's own xadd only at 54,
  across other objects' atomics too at 5 (counted pointers' releases with their calls).
- The property that separates them with none against: a reload follows a call the base reloads after (or a
  capture), a keep only calls the base keeps across. Forms that do not separate them: store-to-load only (MemDep's
  non-local scan has no place to carry "the definition is a store" across blocks); only the Name's own atomic
  (against at 5 of the 59 keeps); no call at all between the store and the atomic (against at 4 of the 59).
- Keep sites with an earlier capturing use of the same frame slot (round 561E, e561/ka.py, ka.txt, ksample.txt):
  406 of the 2,878 (174 in a text-level loop with it; 0xe10cd0 93, 0x88b4e0 77, 0x5ccd60 56, 0x2370b0 43,
  0x1bd010 37, sixteen other functions 100). Each one's latest earlier capture belongs to a different object: in
  323 it is an earlier Name temporary passed to a virtual call (`call r15` or `call rbx`, the slot's address in rsi),
  released and its slot zeroed right after that call (the `lock xadd` 0x1d or 0x1e bytes after it, `mov dword
  [rbp-slot], 0` 0x33 or 0x34 bytes after it), before the kept Name is built from another lookup (one statement's
  temporary after another: e.g. 0x86104f, 0x86106d, 0x861083, then 0x862987); in 83 the slot holds another type
  when it is captured: 77 in 0x88b4e0 (a std::function's buffer at rbp-0x170, its vtable pointer stored there at
  0x8906d4 and its address at rbp-0x150, 0x8906e1, 40 sites; a bool at rbp-0x170 or rbp-0x1a0 captured by
  reference into a lambda's heap closure, 0x898855, 0x897f7c, 0x89503e, 37 sites), 16-byte vectors whose addresses
  go into a record (0xa4a635, 0xa4a639), a 16-byte record passed to a virtual call (0xc73acc, 2 sites) and a
  pointer to a 16-byte vector spilled (0xffcc77, 0x1269347). A sample of thirty (four from each of the five large
  functions, one from each of ten others) and the nine takers of the 83 read by hand: none the same object.
  Different objects are different allocas, which CaptureTracking does not join;
  stack colouring shares their slot after the IR passes. 0 against.
- Array05943280<Element008a9550>::push (FUN_008a9550, a matched row) and its callers FUN_00885840 and
  FUN_00886300 (round 561E): the base's push only loads through its argument (`[r14]` twice, `[r14+4]`,
  `[r14+8]`; no store through it, the pointer neither stored nor passed on), so the build's nocapture readonly is
  the base body's, and the tree's push is not a source difference. The reload after it comes from the caller: the
  frame element's counted reference is exchanged in place by the reference's CAS loop (`lea r14, [rbp-0x58]` at
  0x88585e, `lock cmpxchg qword ptr [r14], rcx` at 0x885aa7; 0x88631e and 0x886567 in the twin), and 3.7.1's
  CaptureTracking takes a cmpxchg's pointer as a capture (CaptureTracking.cpp, the default case, "be conservative
  and say it is captured"), so the element is captured before the Name's xadd in every iteration. A probe of the
  loop's shape (e561/probe/p885.cpp: {Name, int, AtomicRef0045c470} filled in place, the reference set(), push
  out of line) compiled with the rule reloads the index after the xadd (`mov edi, [rbp-0x40]`), as the base at
  0x885ca3, and equals the installed compiler's object. The base's reloads of the reference's slot after each store
  through the reference (0x885bd5 to 0x885beb) show the same escaped element. These two sites and 0x885a37 (a
  just-stored 0 reloaded across another Name's `lock inc`), counted against the rule's first form in rounds 554E
  and 557E, are for both forms.
- The rule built (e557/: the installed line, its host patch and thirteen patches, plus this one, both stages; the control, the same script
  with the installed compiler, equal to the tree's module in every symbol): 14 symbols change, 0 matched rows
  change (none lost); FUN_00489c30, FUN_005fb120, FUN_008af940 and Object016abc00's C2 become equal; FUN_008acb00
  0.07 to 0.69. The five setText lambdas of FUN_0088b4e0 lose their reload after the xadd as in the base and score
  lower on register names and the counter's decrement. Every symbol is as under round 554E's first form except
  FUN_00ed7980 (sndx, a spill reused across a cmpxchg), which stays as the control.

**The rule.** `tools/patches/llvm-3.7.1-atomic-01-ordered-rmw-uncaptured-local.patch`, the fourteenth patch of the
game line: in AliasAnalysis::callCapturesBefore, an atomicrmw or cmpxchg answers NoModRef for an identified local
object when it is not captured before the atomic (PointerMayBeCapturedBefore, the call's own test), no call that may
reach the atomic is given a pointer based on it for an argument it may write through (not an intrinsic, the
parameter neither readonly nor readnone, the call not onlyReadsMemory), and the atomic's own pointer is NoAlias with
the object. Unchanged: every answer for a call; getModRefInfo of an atomic itself (a client that asks it directly, such as
LICM's alias sets, sees the ordered atomic as before; memory dependence's users, GVN and DSE, take the rule); a
monotonic atomic; fences; the library line (3.3). src/sce/ and src/game/sndx/ are built by this compiler and take
it.

**Sites for and against.** For: 103 of 103 reload sites read, 59 of 59 sampled keeps, 406 of 406 keeps with an
earlier capture of the slot (all different objects), the 4 drafts made equal and the one moved. Against: none. The
second clause (a call that may write through the object) rests on three reload sites: 0x5f2490 and 0x1348360
(FUN_00c91140 writes the index through a nocapture out-parameter) and 0x614fb0; FUN_00ed7980 moves away without
it.

**Source forms the bytes exclude (rounds 551E, 553E).** The drop relaxed (110 to 1,253 rows lost); release()
reading the index once (the rowed Name::~Name at 0x1331800 reloads `this->index`, 13/21); the Name passed by value
(the caller's IR is the same under the Itanium ABI: no change); the index copied to a second slot (the base has one
slot, its address passed and zeroed after the release).

**No public state.** Every release from 3.7.1 to 9.0.0 answers ModRef for an ordered atomic at this query and keeps
the reload (round 553E). The rule is a local rule like ltopre-01, lxadd-01 and unswitch-01; Sony's authorship of it
is not shown.

**What it predicts.** A frame Name whose index the caller stored and whose address went only to calls the base keeps
it across is held in a register across its release's xadd; one captured (a stored address, an indirect call, a
cmpxchg on any of its fields, a compare of its address) or handed to a call that may write it is reloaded.

**Against.** The rule has two clauses with no public state, and the second rests on three sites. The 2,878 keeps
are checked at 59 sampled sites and at the 406 with an earlier capture, not one by one; the 1,572 reloads after an
indirect call are taken as captures without reading each.

**Trigger to revisit.** A matched row, or a base site read in full, where a frame object reaches an ordered atomic
on another address having been passed only to calls the base keeps it across, and is reloaded after the atomic; or
one kept across the atomic after a call the base reloads it after (refutes); a frame object kept across an ordered
atomic after a cmpxchg on one of its fields (CaptureTracking's default case would then be too wide in the base).

**The decision and its bar.** Adopted on rounds 553E, 554E and 557E's evidence and round 561E's two open points
(406 of 406 different objects; push's reload explained by the caller's capture), UNDER THE CONDITION that the whole
gate passes with every existing row equal after the compiler is rebuilt with it. The patch and the two lists are in
the tree from round 561E; the install (tools/build_llvm.sh 3.7.1, the shared directory every worktree uses) is run
in a round of its own with no other worker and no landing in flight, and the four drafts are claimed after its gate.

**What would refute it.** As the trigger above: one site either way. Either removes the rule or narrows it, with the
gate rerun.

**The condition met (round 562E).** The game line's compiler was rebuilt with the fourteen patches and the host patch
(`tools/build_llvm.sh 3.7.1`; clang-3.7 sha256 4d0a07ca... to 8fcbd02a..., opt 87f8d8ff... to d495267e..., llvm-link
eede060a... to c4639283...), with no other worker running and no landing in flight. `tools/build.sh gate-all` under
it: 11,009 claimed functions equal, the whole tree rebuilt, .text .relro .data identical to the base. Old install
against new over the whole module: 14 symbols change, no matched row among them. Four rows claimed (FUN_00489c30,
FUN_005fb120, FUN_008af940, Object016abc00's C2); the gate again and the hook's gate: OK, 11,013. Seven drafts change
score without becoming equal (two better, five worse by position: the five lose their reload as the base does and
differ elsewhere). Like D92 it is adopted without a public form, on the footing of the line's other local rules.

**The second clause dropped (round 596D, scratch d596/).** The clause (a call that may write through the object) is
refuted by the base: FUN_00c91760's 13 callers keep the property handle's name index across the empty name's
`lock inc` and its release at 20 of 20 raises, the handle passed only to FUN_00c91760 (nocapture, writing the kept
field at 0xc91a6b) and FUN_00cb7e20 (nocapture readonly); FUN_00c91140, the clause's own writer, is followed by a
keep at 67 of 70 releases of the slot it wrote (0x293f30: 0x2948ac..0x2948dc); 0x1348360 reloads on the path that
also passes the slot to FUN_013493e0 (0x1348549) and keeps on the path that passes it to Array<Name>::add instead
(0x13486a1), same slot and writer; FUN_00ed7980 keeps `instance` after FUN_00ed88e0 wrote it. The separating fact
is capture: 20 of 20 sampled reload sites captured, 20 of 20 keeps not. The clause's three sites (0x5f2490,
0x1348360, 0x614fb0) are explained by their other taker (FUN_00be0220, FUN_013493e0, FUN_00613910), which the base
treats as capturing although its bytes only read through the pointer (open). The rule without it
(tools/patches/llvm-3.7.1-atomic-02-ordered-rmw-uncaptured-local-no-writer-clause.patch, replacing
atomic-01 in the list from round 598C) over the whole module against a control equal to the tree's: 6 symbols change, 0 matched rows, no draft
equal; the five readers and FUN_00ed7980 keep where the base keeps (FUN_00e79280 0.52 to 0.96, one scheduling
difference left; FUN_00e77790 and FUN_00ed7980 lower by position); the 103 reload sites: the 9 in the module
unchanged, the others captured or passed to a call the module does not mark nocapture. The rule as adopted reads:
NoModRef for an identified local object not captured before the atomic, the atomic's pointer NoAlias with it.
Built with D97's two patches from the pristine sources in round 598C (one install, one measure: D97's evidence,
c598/rows_at_install.txt). INSTALLED: pending.

## D94. JumpThreading does not duplicate a block that holds an atomic read-modify-write: jumpthread-01 (2026-11-24)

**Question.** The base leaves the reader count's release (the `lock dec` of the count FUN_01331c10 took) as one block
before a branch on the pointer a search found, where 3.7.1 copies it into each predecessor that brings a constant null:
the release block {phi, atomicrmw sub, icmp, br} costs 2 against JumpThreading's threshold of 6
(JumpThreading.cpp:239, :1383). Rounds 372B and 426C to 430C found no source form that keeps it whole (FUN_0046f3d0
20/91, FUN_0061bf20 2/45 in the tree), and a global threshold is excluded by matched rows (round 426C: below 2, three
rows change at the link). Which state of the pass did the base's compiler have?

**Evidence (scratch d566/, d567/).**
- Base census (d566/sites.py, sites.txt, step1_table.txt): 1,579 release sites in 673 functions. 832 sites in 441
  functions are followed by a branch on the found pointer with one or more predecessors bringing a constant and are
  not copied. 8 functions copy their release (0x4ba970, 0x7b2d50, 0x9f6bc0, 0x9f8a90, 0xb88680, 0xc1efc0, 0xc8b960,
  0xcefda0), all with one signature: the copy left tests the pointer and never uses it, an i1 phi with one use, which
  SimplifyCFG's FoldCondBranchOnPHI (SimplifyCFG.cpp:1680) copies one predecessor at a time. 0x9f6bc0's second search
  shows it: three releases (0x9f6c73, 0x9f6c7e, 0x9f6c8b) for three predecessors, where ThreadEdge factors the
  predecessors of one value into one copy (JumpThreading.cpp:1177-1198, :1397).
- Mechanism (llvm-3.7.1.src, read): getJumpThreadDuplicationCost charges an atomicrmw 1 like any instruction and
  refuses only a call that cannot be duplicated (:271-274); the X and Y release blocks are the same block in the tree's
  stage-1 IR, and only what reaches the branch differs (a pointer phi with other uses, which only JumpThreading can
  thread, against an i1 phi with one use, which SimplifyCFG threads too).
- Method (d566 step3_variants.txt): the tree's JumpThreading.cpp with switches linked into a copy of the installed
  opt from its own objects (a loadable pass cannot reproduce -std-link-opts: ltopre-01's link GVN has no option);
  control: 6,580 of 6,580 unit bitcode files and the link stage's module byte-identical to the tree's, 0 functions
  differ.
- The rule at both stages (variant a1): 22 symbols change, 0 matched rows change; FUN_0046a860 equal; 11 closer
  (FUN_00ad11a0 and its three copies 0.62 to 0.89, FUN_0046f770 and FUN_0046f980 0.20 to 0.39, FUN_00857df0 and
  FUN_00857f80 0.26 to 0.46, FUN_005065f0 0.07 to 0.42, FUN_008b1d60 and FUN_008b2280 0.06 to 0.12); FUN_00765280
  lower by score only (0.78 to 0.72: now the base's structure, one release, the test after it, the loop rotated; its
  registers shift by the count's address kept in a register, round 429C's class (c)). Six lower by alignment below
  0.21 (FUN_0083c7f0 x3, FUN_00905ee0, FUN_009060e0, FUN_00645500), each now with the base's count of releases.
  Single drafts (d566 step 2): 0x61bf20 is the base from the count's load on but for that address; 0x46f3d0 20/91 to
  68/88 at the base's 308 bytes.
- A second kind of site: FUN_0133fb30's unlock cmpxchg before a `test dl, dl` (block cost 1) is copied into both arms
  by 3.7.1 and is one block in the base (0x133fc4c); the rule gives the base's one.
- The rule at stage 1 only (variant s1): the link's JumpThreading copies all but 3 functions again. The rule is the
  pass's own, at the unit pipeline's two runs and the link's two (PassManagerBuilder.cpp:477, :524).
- The 8 copying functions are unchanged under the rule (SimplifyCFG copies them).
- The first search of 0x9f6bc0, 0x9f8a90 and 0xb88680, and the last of 0xa2fca0's four (round 567D): each keeps
  the search's bool (`test rdi, rdi; sete al` in the found block, `mov al, 1` on the others, one `lock dec` of the
  same reader count, `test al, al` after it; 0xa2fca0 at 0xa302b5 to 0xa302c4 with `xor ecx, ecx` before the
  release for the counter's store). The block holds the same atomicrmw as the 832, no other kind, so the rule refuses
  JumpThreading there. What keeps SimplifyCFG off is the bool's second use: a probe of 0x9f6bc0 (d567/probe/
  p9f6bc0.cpp, the module of the unit and func_00503fb0.cpp, both stages) with the bool held in a variable the return
  also reads (`bool r = !node->findComponent(A); if (r) ...; return r;`) gives the base's first search instruction for
  instruction under the rule but for the release's address operand (`[r14]` for `[r15+0x30]`, class (c)), and copies
  it under 3.7.1 (two releases: a phi with two uses, which FoldCondBranchOnPHI refuses, SimplifyCFG.cpp:1686, and
  JumpThreading threads). The tree's form, `!find(A) && !find(B)`, and eight close forms (an if per search, `!(a || b)`, a
  bool return, ...) give the reverse of the base under both compilers (the first search copied by SimplifyCFG, the second merged). No form of the twenty tried
  gives both of the base's searches at once (the second's three copies); that is the function's source, not the rule.

**The rule.** `tools/patches/llvm-3.7.1-jumpthread-01-atomic-block-not-duplicated.patch`, the fifteenth patch of the
game line: in JumpThreading's getJumpThreadDuplicationCost a block that holds an atomicrmw or a cmpxchg costs ~0U, as a
block holding a call that cannot be duplicated does, so ThreadEdge and DuplicateCondBranchOnPHIIntoPred never copy it.
Unchanged: every other cost and the threshold (6); SimplifyCFG's FoldCondBranchOnPHI, which still copies such a block
per predecessor on an i1 phi with one use; fences and atomic loads and stores; the library line (3.3). src/sce/ and
src/game/sndx/ are built by this compiler and take it.

**Sites for and against.** For: 832 of 832 uncopied releases before a pointer branch, the 8 copying functions (by
SimplifyCFG), FUN_0133fb30's unlock, the first searches of 0x9f6bc0, 0x9f8a90, 0xb88680 and 0xa2fca0 (the probe), the
draft made equal and the 11 moved. Against: none.

**Source forms the bytes exclude (rounds 372B, 426C to 430C).** Seventeen source forms of the release and its branch
(among them the found pointer carried in the loop's condition, the release written on each return, a scoped guard,
the release defined once out of line, a release ordering for the fall) and the release written as asm in four operand
forms (430C): each gives the copy.

**Rules the bytes exclude (round 566D).** A cost for each atomic (+5): FUN_0133fb30's block costs 6 and is still
copied, against any cost form at or below the threshold. A compare of a phi evaluated per predecessor only when the
phi has one use: 229 rows lost. The rule at stage 1 only: the link copies again.

**Not settled by the bytes.** Whether a fence and an atomic load or store are refused too, or only an atomic whose
result is unused: all three give the same functions over the module. The rule takes the two the sites show.

**No public state.** No release of JumpThreading from 3.3 to 4.0.0 refuses an atomic: only a call that cannot be
duplicated (and, from 4.0.0, a convergent one) (d566 STATE.txt, read). The rule is a local rule like ltopre-01,
lxadd-01, unswitch-01 and atomic-01; Sony's authorship of it is not shown.

**What it predicts.** A release (or any atomic read-modify-write) before a branch on a value that reaches it as a
constant from some predecessors stays one block, unless the branch is on an i1 phi with one use and the block's
values are not used after it, where it is copied once per constant predecessor. A search whose bool the source also
returns keeps it in a register across one release.

**Against.** The rule has no public form, and the 832 sites are read by a scanner over the base (656 of them with the
pointer's use found within eight instructions, the rest sampled), not one by one. The second kind (a cmpxchg) rests on
one function. The scope (fences, atomic loads and stores) is not settled by the module. 0x9f6bc0's second search is
not given by any source form tried.

**Trigger to revisit.** A base site where a block holding an atomicrmw or a cmpxchg is copied by a jump thread (a
branch on a pointer, an integer compare or a phi with other uses, the predecessors of one value factored into one
copy), not by SimplifyCFG's fold of an i1 phi with one use (refutes); a base site where a fence or an atomic load or
store is or is not copied (settles the scope).

**The decision and its bar.** Adopted on round 566D's evidence and round 567D's open point (the four first searches
hold the same release and are kept whole by the rule together with a source that also returns the bool), UNDER THE
CONDITION that the whole gate passes with every existing row equal after the compiler is rebuilt with it. The patch
and the two lists are in the tree from round 567D; the install (tools/build_llvm.sh 3.7.1, the shared directory
every worktree uses) is run in a round of its own with no other worker and no landing in flight, and FUN_0046a860 is
claimed after its gate.

**What would refute it.** As the trigger above: one site. It removes the rule or narrows it, with the gate rerun.

**The condition met (round 568D).** The game line's compiler was rebuilt with the fifteen patches and the host patch
(`tools/build_llvm.sh 3.7.1`; clang-3.7 sha256 8fcbd02a... to 721d5f4c..., opt d495267e... to 017f91f0..., llvm-link
c4639283... to 814947d1...), with no other worker running and no landing in flight. `tools/build.sh gate-all` under
it: 11,017 claimed functions equal, .text .relro .data identical to the base. Old install against new over the whole
module: 22 symbols change, no matched row among them, as round 566D's variant predicted. One row claimed
(FUN_0046a860); the gate again and the hook's gate: OK, 11,018. Sixty-eight draft pairs whose notes name the reader
count were measured: eleven move closer by more than 0.05, one away by position (FUN_00765280, its structure now the
base's). Like D92 and D93 it is adopted without a public form, on the footing of the line's other local rules.

## D95. A one-use float load converted to double is the memory form of vcvtss2sd over a zero of the block: cvtzero-01 (2026-11-27)

**Question.** The base converts a loaded float to double with `vcvtss2sd x, z, [mem]` after a `vxorps z, z, z` at 258
sites in 55 functions of the game region, where 3.7.1 gives `vmovss y, [mem]; vcvtss2sd x, u, y` with an undefined
pass-through u (rounds 260A, 575E, 578E). No matched row holds the form; 13 written functions do, all drafts. Which
state of the compiler gives the base's zero?

**Evidence (scratch e575/, e578/, d585/).**
- Mechanism (llvm-3.7.1.src, read): DAGCombiner::visitFP_EXTEND makes a one-use float load an extending load
  (DAGCombiner.cpp:8741-8755); X86InstrSSE.td:1908-1910 (UseAVX, OptForSpeed) selects VMOVSSrm, IMPLICIT_DEF,
  VCVTSS2SDrr. ProcessImplicitDefs makes the IMPLICIT_DEF an undef read with an empty live interval, which the
  allocator gives the first register of the order (xmm0) whatever is live. ExecutionDepsFix breaks an undef read only
  when the register was written in the last 16 instructions (X86InstrInfo.cpp:5118-5201, ExecutionDepsFix.cpp:373 and
  :474-497) and puts its xor directly before the instruction (:551-580). Neither gives a shared register other than
  xmm0 nor a xor away from its conversion.
- Base census (e578 census.py, groups.py): 258 of 258 memory-form sites have as the pass-through's last write a
  zeroing xor of it in the same straight run (no call, no branch target, no other reader); 122 xors feed them (81
  one conversion, 41 two to eighteen: 0x731bf7 one `vxorpd xmm0` for eighteen, 0x2ee06b one `vxorps xmm5` for six);
  in 110 of the 122 groups the last conversion writes the zero's register; the xor stands 1 to 11 instructions before
  its first conversion (82 at 1) and is made again after every call (0x201b70: three calls, three xors). That is a
  value with a live range at allocation: a zero made at selection, one per block (the DAG's CSE), rematerialised
  across a call. The 218 register-form sites are all `vcvtss2sd x, y, y` (:1900), 3.7.1's form; 36 of them follow a
  one-use vmovss whose value comes from a stack slot stored earlier or another block. The base's 3,279 vcvtsi2ss/sd
  keep 3.7.1's undefined pass-through and ExecutionDepsFix's clearance (round 260A): the base's ExecutionDepsFix is
  not what differs.
- The rule built into a copy of the installed compiler's X86 selection (e578 sc/vB; control sc/v0, the unchanged td:
  clang byte-identical to the installed 721d5f4c, 0 functions of the module differ): 13 functions change, the 13
  written functions with the memory form, 0 matched rows; 9 equal.
- The two install candidates built together from the pristine 3.7.1 sources with the host patch and all seventeen
  patches (round 585D, d585/build_cc.sh, prefix d585/install: clang-3.7 8aa9824e..., opt 8f280da4..., llvm-link
  a93b6461...; each patch applies clean in the glob's order), the whole game module from source (d585/var585.py;
  control: the installed compiler through the same script equals the tree's module, 0 symbols): 30 symbols change,
  0 matched rows among them, all 8,143 module rows measured (the 60 `__cxx_global_array_dtor` rows that the
  measurement script cannot pair measure the same under the installed module, bytes unchanged). Equal by this rule:
  FUN_00201b70, FUN_003deb20, FUN_006423c0, FUN_006424c0, FUN_00c65ce0, FUN_00c8ada0, VectorToString (0xe7e520),
  VectorToString2 (0xe7e670), QuatToString (0xe803e0), VectorV3 (0xe804a0): ten. Closer: FUN_00d96ff0 0.436 to
  0.491, FUN_01327170 0.12 to 0.18. Level or lower with every conversion the base's: FUN_004eafd0, FUN_0058fc10,
  FUN_00645010, FUN_013272c0, FUN_013280e0, FUN_00d0cc60 (0.14 to 0.11: its loop setup and frame differ, round 581E).
  Module conversions (e578, objdump of 4b8ec52b's module): installed 0 memory form and 63 register form; under the rule 42 memory form over a
  zero and 21 register form, all `x, y, y`: no shape the base lacks.

**The rule.** `tools/patches/llvm-3.7.1-cvtzero-01-extload-cvtss2sd-zero-passthrough.patch`, the second patch of the
game line in the glob's order: X86InstrSSE.td's AVX pattern of `(extloadf32 addr)` under OptForSpeed selects
`VCVTSS2SDrm (FsFLD0SS), addr` where 3.7.1 selects `VCVTSS2SDrr (IMPLICIT_DEF), (VMOVSSrm addr)`. Unchanged: the
register form `(fextend FR32)`, the OptForSize pattern and `(fextend (loadf32))`, the SSE forms, every other
conversion (vcvtsi2ss/sd), the library line (3.3). src/sce/ and src/game/sndx/ are built by this compiler and take it.

**Sites for and against.** For: 258 of 258 memory-form sites (the pass-through a zero of the block), 218 of 218
register-form sites (`x, y, y`, the rule leaves them), the ten drafts made equal, the two moved closer. Against: none
found (the 36 one-use vmovss register sites read by the linear scan, four by eye: 0x594873, 0x52b7a8, 0xbb47eb,
0x36603a: each a value from a stack slot or another block, which the extending load does not reach).

**Source forms the bytes exclude (rounds 260A, 575E).** A one-use float load in the conversion's block is always
made an extending load at -O2 (DAGCombiner.cpp:8741) and selected as load plus register form; a float with another
use or from another block gives `x, y, y`; optsize on the function gives the memory form with an undefined
pass-through and no xor. No source form gives a zero.

**Rules the bytes exclude.** r244577 (D11591, 3.8.0: the peephole folds a load across an IMPLICIT_DEF;
tools/patches/proposed/llvm-3.7.1-peephole-01-implicit-def-keeps-load-candidates.patch): alone it changes the same
13 functions and makes none equal (the folded form keeps the undefined pass-through, xmm0 or the destination, no
xor); added to this rule it changes 0 functions (e578 sc/vBc). It is not needed and is not installed. Selecting
`VCVTSS2SDrr (FsFLD0SS), (VMOVSSrm addr)` instead (sc/vA) gives the same module function for function (3.7.1's
peephole folds the load when no IMPLICIT_DEF stands between, PeepholeOptimizer.cpp:1102): the bytes do not choose
between the two; the rule takes the one-line form.

**No public state.** The prebuilt 3.8.1, 3.9.1 and 4.0.0 give the memory form of VectorToString2's bitcode with an
undefined pass-through and no xor (4.0.0 re-points it to the destination, r278321); 5.0.2 to 9.0.0 the register form,
and with optsize the memory form, no xor (e578 oracle/). No release from 3.7.1 to 9.0.0 selects a zero there: there
is no public revision to bisect to, and Sony's authorship of the rule is not shown.

**Against.** The rule has no public form in 3.8.1 to 9.0.0. It rests on one pattern and on the census's reading of
a live range (the shared zero, its rematerialisation after calls), not on a source the developers' compiler is known
to have had. Eight written functions that hold the form stay unequal for residuals of their own.

**What would refute it.** A base memory-form vcvtss2sd whose pass-through is not a zero of its block (an undefined
register, a zero from another block, or a xor directly before each conversion when another conversion of the block
reads the same register); or a base register-form `vcvtss2sd x, y, y` after a one-use vmovss of the same block with
no other use of the loaded value. Either removes the rule or narrows it, with the gate rerun. A zero shared with a
float constant 0.0 of the same block would be consistent (it would settle that the zero is FsFLD0SS).

**The decision and its bar.** Adopted by the supervisor after round 582D, prepared and measured with D96 in round
585D, UNDER THE CONDITION that the whole gate passes with every existing row equal after the compiler is rebuilt
with it. The two lists name it from round 585D; the rows the rule makes equal are claimed after that gate
(d585/rows_at_install.txt, with d585/notes_at_install.patch for their notes).

INSTALLED: 2026-11-27 (round 585D's build, swapped into the shared install by the supervisor with no worker running; clang-3.7 8aa9824e..., opt 8f280da4..., llvm-link a93b6461...; the gate in full under it: OK; the previous binaries in scratch d585/backup).

## D96. An atomic read-modify-write of 32 bits or less ends a common tail and is not tail-duplicated: tailmerge-01 (2026-11-27)

**Question.** The base keeps two identical dword atomic read-modify-writes apart before one successor where 3.7.1's
BranchFolding merges them: 0x857df0's two reader-count drops (`lock dec dword ptr [r15]`, one falling into the
loop's test, one jumping to it), 0x52d3e0's and 0xd8feb0's two takes (`lock xadd dword`, the result read by the
shared `test eax, eax`); while it merges a whole arm holding a `lock xadd qword` whose result is read (0xccadb0,
~Object016b9280, a matched row: the arms of `test al, 0x10` merged, the test left with no branch at 0xccaeb2). Which
state of the code generator gives both (rounds 372B, 569D, 576D, 579D)?

**Evidence (scratch d579/, d582/, d585/).**
- Mechanism (llvm-3.7.1.src, read): ComputeCommonTailLength stops only at a difference or inline asm
  (BranchFolding.cpp:319-365, the FIXME at :354-360); MachineInstr::isIdenticalTo compares opcode and operands only
  (MachineInstr.cpp:211-219); a one-instruction tail with a fall-through predecessor is merged (:567-573) or made one
  by OptimizeBlock (:1508-1524); the pre-RA TailDuplication copies 0x857df0's second drop block into both exits of
  its search (:551-605).
- Base census, game region (d579 tails3.py, census.txt): 675 pairs of predecessors of one block whose common tail
  holds a lock instruction, in 127 functions, ALL dword: xadd 199 (56 functions), cmpxchg 395 (41), dec 70 (32), inc
  11 (7); 481 of them pairs 3.7.1's own profitability would merge as laid out. 0 qword pairs (qword lock instructions
  in the region: cmpxchg 3,329, xadd 869, inc 362, dec 4; at a block's end only 223 qword inc, against 4,835 dword
  ends). Merged sites read from the one signature a merge leaves (a flag test whose branch was removed when both
  successors merged): 2 with a lock instruction, 0xccadb0 and 0xbb7bc0, both `lock xadd qword` releases of the same
  64-bit count (SharedRef00901550's); no dword one. No matched row holds an APART pair.
- Module census (d579 -tail-merge-log): 3.7.1 merges 12 tails holding an atomic in the game module: one matched row
  (~Object016b9280, LXADD64, the base's merge) and eleven drafts (ten dword or a plain volatile DEC32m, one
  LCMPXCHG64, Object016b4ce0::find, whose loop is one block in the base too).
- The rule in a copy of the installed compiler (d579 pf/, the patch's two files; control with the switches off: the
  module byte-identical, 0 symbols): 10 symbols change, 0 matched rows; 7 drafts equal.
- Built from the pristine sources with all seventeen patches (round 585D, as D95; the same module measure, 0 rows
  lost): equal by this rule: FUN_0046f770, FUN_0046f980, FUN_004ba970, FUN_0052d3e0, FUN_00857df0, FUN_00857f80,
  FUN_00d8feb0: seven. Lower by score only, each explained by the base's bytes: FUN_002e1b30 0.070 to 0.059 (now the
  base's four `lock inc` and two `lock xadd`; its registers differ), FUN_00e5c690 0.048 to 0.038 (the draft's plain
  volatile `dec dword` has no counterpart in the base), FUN_00e70cc0 0.418 to 0.343 (the draft holds a Name release
  after its call that the base lacks; 3.7.1 merged its two copies), FUN_01003640 and FUN_0126eb60 0.037 to 0.036.
  The seven other drafts whose base bytes hold an APART pair do not change (their atomics are not merged by 3.7.1
  either).

**The rule.** `tools/patches/llvm-3.7.1-tailmerge-01-narrow-atomic-ends-tail.patch`, the fourteenth patch of the
game line in the glob's order (after structor-01, before tlsprot-01), two changes: in BranchFolding's
ComputeCommonTailLength the comparison stops at an instruction that loads and stores through a volatile memory
operand of at most 4 bytes, as it stops at inline asm (SelectionDAG::getAtomic marks every atomic's memory operand
volatile, so on x86 these are the locked xadd, cmpxchg, inc, dec, add, sub, or and and of a dword or narrower);
instructions after it in the tail still merge (0x52d3e0's test and branch after two takes are one block). In
TailDuplication's shouldTailDuplicate a block holding such an instruction is not duplicated (both runs). Unchanged:
every other instruction, the tail-merge size (3), the fall-through and adjacent-block rules, a qword atomic (merged as
in 3.7.1), JumpThreading's rule (D94), SimplifyCFG, the library line (3.3). src/sce/ and src/game/sndx/ take it.

**Sites for and against.** For: 675 of 675 APART pairs (all dword), the 2 merged sites (both qword), the module's
twelve merges (the qword row kept merged, the dword drafts made apart), the seven drafts made equal. Against: none.

**Source forms the bytes exclude (rounds 569D, 576D).** The base's two drops are one machine instruction (`lock dec
dword ptr [r15]`, both through the call's kept address), so any source that gives the base's bytes gives two
identical instructions at BranchFolding, which 3.7.1 merges. Compiled: the loop rotated (u85), unrotated (v85) and
with the test last (w85): each merged; the `while` form gives one find (300 bytes against the base's 395). A source
that differs at the instruction (a folded drop for one find) gives a byte the base does not have.

**Rules the bytes exclude.** Each candidate with its failing site (d579 STATE.txt, notes.md):
- an atomic ends a tail whatever its width (round 576D v2/v3): loses 0xccadb0, the qword row;
- only an atomic whose result is unused (v5): 0x52d3e0 and 0xd8feb0 stay merged (their xadd's result is read);
- the atomic as the tail's only common instruction: 0xd8feb0 (the base keeps {mov eax, -1; mov rcx; lock xadd}
  apart, three common) and 0x3fd0a0 ({lock dec; mov dword store; jmp} twice, apart);
- only as the tail's last instruction (mode 4): 0x3fd0a0, and the 61 {cmpxchg; pushfq; pop rax} pairs kept apart;
  measured with the duplication rule, only FUN_004ba970 equal;
- unless the tail holds a branch (mode 5): at BranchFolding 0x52d3e0's and the 0x857df0 class's tails are {atomic;
  test; jcc}, kept apart by the base; only FUN_004ba970 equal;
- the pseudo's kind (LOCK_DEC against LXADD): 0x52d3e0's LXADD32 apart against 0xccadb0's LXADD64 merged;
- a stop at any volatile memory operand (round 576D v1): 9 matched rows lost; on IR volatility: only the nine i64
  subs of SharedRef00901550's count are `atomicrmw volatile`, the merged one, so the rule would be the inverse of a
  natural one;
- the implicit EFLAGS definition live: dead in both 0xccadb0's and 0x52d3e0's xadd;
- the merge rule alone, without the duplication rule: 3 drafts equal (0x4ba970, 0x52d3e0, 0xd8feb0), the 0x857df0
  class stays at 0.64 (TailDuplication copies the second find's drop).
- The 32-bit atomics as inline asm primitives, the FreeBSD-style headers' form (round 582D, d582/: 55 sites of 41
  sources rewritten to one asm body each, four operand forms, the whole module from source under the compiler before
  D93 and D94). Score in the module (1.000 equal; m0 the installed tree, B0 the baseline compiler, F1 to F4 the forms):

  | function | m0 | B0 | F1/F4 | F2 | F3 |
  |---|---|---|---|---|---|
  | FUN_00489c30 (D93) | 1.000 | 0.932 | 1.000 | 0.676 | 1.000 |
  | FUN_005fb120 (D93) | 1.000 | 0.940 | 1.000 | 0.569 | 1.000 |
  | FUN_008af940 (D93) | 1.000 | 0.051 | 1.000 | 0.341 | 1.000 |
  | Object016abc00 C2 (D93) | 1.000 | 0.991 | 0.500 | 0.810 | 0.491 |
  | FUN_00caaf40 (reload row) | 1.000 | 1.000 | 0.531 | 0.520 | 0.520 |
  | FUN_0046a860 (D94) | 1.000 | 0.722 | 0.722 | 0.722 | 0.722 |
  | FUN_0046f770/0046f980 | 0.386 | 0.200 | 0.200 | 0.220 | 0.200 |
  | FUN_004ba970 | 0.345 | 0.345 | 0.345 | 0.345 | 0.345 |
  | FUN_0052d3e0 | 0.488 | 0.488 | 1.000 | 1.000 | 1.000 |
  | FUN_00857df0/00857f80 | 0.460 | 0.257 | 0.257 | 0.257 | 0.257 |
  | FUN_00d8feb0 | 0.226 | 0.226 | 1.000 | 1.000 | 1.000 |
  | FUN_00ccadb0 (qword row) | 1.000 | 1.000 | 1.000 | 1.000 | 1.000 |
  | FUN_00882dd0 (wait loop) | 0.141 | 0.141 | 0.026 | 0.128 | 0.026 |

  Matched rows lost against m0: F1 1,073 (the best form; 758 by the inliner's cost of an asm call,
  InlineCost.cpp:813-819, five per argument where an atomicrmw costs five in all), F2 1,796, F3 1,073, F4 1,073. The
  asm bodies give the two xadd tails and nothing of D94, the base's `cmove` after an exchange (11,917 sites), its two
  address forms (folded for the Name table, formed in a register for a counted reference) or the wait loop's flags
  copy (`lock cmpxchg; pushfq`: 0 in every variant). The base's atomics are compiler-generated; the hypothesis is
  refuted, and the tail rule is the code generator's.

**No public state.** No release of BranchFolding or TailDuplication from 3.3 to 4.0.0 stops at an atomic or at a
memory width. Sony's authorship of the rule is not shown.

**Against.** The qword side rests on one count type (SharedRef00901550's 64-bit count) and two sites (0xccadb0,
0xbb7bc0), and on the absence of qword APART pairs where qword atomics rarely end a block (223 qword ends against
4,835 dword). The width is what the sites separate, not a known mechanism. The duplication rule's width is not told
by the module (any atomic, or only one with an unused result, gives the same objects); it takes the merge rule's.

**What would refute it.** One base site where two identical dword atomic read-modify-writes are merged by a tail
merge (a dword lock instruction in a block that a flag test left without its branch, or a draft whose 3.7.1-merged
dword atomic is one block in the base with no other difference), or one where two identical qword ones are kept apart
before one successor. Either removes the rule or changes its width, with the gate rerun.

**The decision and its bar.** Adopted by the supervisor after round 582D refuted the asm-primitives hypothesis,
prepared and measured with D95 in round 585D, UNDER THE CONDITION that the whole gate passes with every existing row
equal after the compiler is rebuilt with it. The two lists name it from round 585D; the rows are claimed after that
gate (d585/rows_at_install.txt).

INSTALLED: 2026-11-27 (round 585D's build, swapped into the shared install by the supervisor with no worker running; clang-3.7 8aa9824e..., opt 8f280da4..., llvm-link a93b6461...; the gate in full under it: OK; the previous binaries in scratch d585/backup).

## D97. A locked decrement is one micro-op on btver2 and the post-RA list scheduler takes it after every other available node: lockdec-01, lockdec-02 (2026-11-27)

**Question.** The base places free register moves, extensions and an address before a `lock dec` that 3.7.1 places
after it: the eleven 0x9f54b0 twins (`movzx eax, al; lock dec dword ptr [r14 + 0x30]`, 35/37), 0x503710 (`mov r13,
rbx` before the first drop, 96/98), 0x7b2d50 (`mov rdi, r14`, `mov rsi, r15; mov rdx, r13`, 122/127), and the seven
slot-5 twins of 0xf1ae60 (`lea r15, [ctx+0x668]` above the reader count's drop and the store at +0x670, 59/93, the
node and the context in other registers). Round 590D found the twins' first difference in the pre-RA scheduler
(lock dec two micro-ops), round 592C the rest in the post-RA list scheduler (the drop ranked first by height). Both
say "the scheduler thinks a lock dec is cheap": is it one cause in the CPU's scheduling model (rounds 569D, 587C,
590D, 592C, 598C)?

**Evidence (scratch d590/, c592/, c598/).**
- Pre-RA (round 590D, trace d590/tw.trace.txt): bottom-up GenericScheduler over BtVer2Model; after the one-micro-op
  store, LOCK_DEC32m ([WriteALULd, WriteRMW], X86InstrCompiler.td:641-642, two micro-ops) is an issue-width hazard
  (MachineScheduler.cpp:1701-1702, 1 + 2 > 2), goes pending, and the lea is the only available node: lxadd-01's
  mechanism (D84).
- Post-RA (round 592C): the pass runs for btver2 (X86ScheduleBtVer2.td:24; PostRASchedulerList.cpp:253-262), top-down
  by latency_sort (LatencyPriorityQueue.cpp:23-51: height, nodes solely blocked, the lower NodeNum), no active hazard
  recognizer. A LOCK_DEC32m with no successor gets a live-out edge of its latency less one (ScheduleDAGInstrs.cpp:
  853-858: 3) and a copy or extension none, so the drop is taken first in any input order (the cut of 0x9f54b0's twin
  with the zext moved before the atomicrmw in the IR: the base's order before the pass, reversed by it). The pass runs
  in the base (off: 3,417 rows lost; 0x7b2d50's load order after the drop is the pass's).
- Census (c592/census.py, regions as PostRASchedulerList.cpp:323-344 cuts them; a move free when no register, flags or
  memory path joins it with the lock): 110,443 locked instructions in the game region. Over the drafts the base and
  the build disagree only at `lock dec`: base 25 free moves before and 0 after, build 0 before and 17 after; under the
  two patches the build has 17 before and 0 after (c598/census_drafts_rule.txt). Matched rows: no free move next to a
  `lock dec`, either side.
- One mechanism, the model alone (round 598C, scratch c598/x: the installed compiler's objects with the X86 tables
  regenerated from the .td files; control, the unchanged .td: the module byte-identical). Over the whole module:

  | candidate | symbols | rows lost | drafts equal | drafts lower |
  |---|---|---|---|---|
  | (m1) LOCK_DEC one SchedWrite, one micro-op, latency 1 | 16 | 0 | 1 (FUN_00503710) | 0 |
  | (m2) the same, latency 0 | m1's module byte for byte | | | |
  | (m3) the micro-op count alone (lockdec-01) | 7 | 0 | 0 (the seven twins 0.634 to 0.968) | 0 |
  | (m4) m1 for LOCK_DEC32m alone | m1's module byte for byte | | | |
  | (m5) m1 with LOCK_INC | 33 | 3 | 1 | 12 (FUN_008acb00 0.789 to 0.320) |
  | m3 + the post-RA rank (lockdec-01 + lockdec-02) | 28 | 0 | 20 | 0 |
  | m1 + the post-RA rank | m3 + rank's module byte for byte | | | |
  | the post-RA rank alone | 21 | 0 | 13 | 0 |

  No model-only form gives the result. The cut of 0x9f54b0's twin under m1, traced (c598/tw_m1.trace): with a latency
  of 1 or 0 the live-out edge goes (it needs a latency over 1) and the drop's height is 0, the movzx's too; the tie
  goes to the nodes solely blocked (0 and 0) and then to the lower NodeNum, the drop's (n0 against n1), because the
  order that reaches the pass, the IR's, has the atomicrmw first. A height cannot go below 0, so no latency in the
  model ranks the drop after a free node of height 0; only the priority can. The chain latency after the drop is the
  DAG builder's (TrueMemOrderLatency, :868), not the model's. Two mechanisms, two patches.
- The rule built from the pristine sources with the host patch and all nineteen patches, with atomic-02 (D93's
  addendum) in atomic-01's place (round 598C, c598/build_cc.sh, prefix c598/install: clang-3.7 1a22b652..., opt
  3be5498f..., llvm-link 8903262a...; each patch applies clean in the glob's order, lxadd-01 with an offset of 3 lines
  and structor-01 of 1), the whole game module from source (c598/var598.py; control, the installed compiler through
  the same script: 0 symbols differ from the tree's module). 34 symbols change, 0 matched rows among them: ROWS LOST
  0. The 28 of D97 are those of the scratch switch build (lockdec-02's LatencyPriorityQueue.cpp linked over the m3
  model gives the switch's module byte for byte); the other 6 are atomic-02's (round 596D's six). Drafts equal 20,
  all D97's (c598/rows_at_install.txt, each 1.0 in the module): FUN_00503710, FUN_007b2d50, FUN_009f54b0,
  FUN_00a035f0, FUN_00a07310, FUN_00b76fd0, FUN_00b7cbf0, FUN_00b7f820, FUN_00b83aa0, FUN_00b86870, FUN_00cf54b0,
  FUN_00d5f760, FUN_00e90330, FUN_00f1ae60, FUN_01068bc0, FUN_011ee4d0, FUN_0129a9e0, FUN_012aa6c0, FUN_012b4950,
  FUN_012f61e0. Closer: FUN_0046f3d0 0.773 to 0.795 (D97); FUN_00e79280 0.52 to 0.96, FUN_00e66e40 and FUN_00e67070
  0.68 to 0.72, FUN_00e678b0 0.72 to 0.75 (atomic-02). Lower: FUN_00e77790 0.26 to 0.04 and FUN_00ed7980 0.43 to
  0.22, atomic-02's two by position as round 596D measured; none by D97.

**The rule.** Two patches, ninth and tenth of the game line in the glob's order (after lcssa-01, before ltopre-01):
`tools/patches/llvm-3.7.1-lockdec-01-locked-dec-one-micro-op.patch`: one InstRW in X86ScheduleBtVer2.td gives
LOCK_DEC8m to LOCK_DEC64m [WriteALULd, a store write of zero micro-ops], lxadd-01's form (latency and resources
unchanged; lxadd-01 applies after it with an offset of 3 lines). `tools/patches/llvm-3.7.1-lockdec-02-postra-locked-
dec-last.patch`: in latency_sort, after the isScheduleHigh test, a node whose instruction is an x86 LOCK_DEC sorts
below every node that is not; between two such nodes, or two others, 3.7.1's order. Unchanged: the DAG, every latency
and edge, the region cuts, the anti-dependence breaker, every other locked instruction (inc, xadd, cmpxchg, add, sub,
and, or, xor), the library line (3.3). src/sce/ and src/game/sndx/ take it.

**Sites for and against.** For: the twenty drafts; the census's `lock dec` columns (base 25 before, 0 after). Against:
0x3ff7b3, in the unwritten FUN_003fd0a0: its region (0x3ff7a9 to the call at 0x3ff7c2) is `mov r15, rdx; mov r13,
[rbp - 0x598]; lock dec dword ptr [r13]; mov rdi, r13; mov rbx, [rip + GOT]; call`. The move and the drop both wait
on the load of r13 and the GOT load on nothing, and both come after the drop. The rule would place them before it;
3.7.1 would take the GOT load, free from the start with a live-out edge of its own, before the drop too. Neither
gives the region, so it does not separate the two; a written function there would.

**Source forms the bytes exclude.** None gives the order: the post-RA pass reverses the IR order (c592/twz.ll, the
zext before the atomicrmw: `lock dec; movzx` after the pass); 0x503710's and 0x7b2d50's moves are register allocator
copies with no source counterpart; the twins' lea is MachineSink's.

**Rules the bytes exclude.** Each over the whole module (c592 runs.log, runs3.log, runs4.log; c598 runs_m.log):
- the post-RA pass off (-post-RA-scheduler=false, -disable-post-ra): 3,417 rows lost; -misched-postra: 2,908;
  -break-anti-dependencies none / all: 549 / 1,018;
- a locked instruction a region boundary: 129 rows lost; 4 bytes or less: 87;
- latency_sort's NodeNum tie reversed: 3,697;
- no live-out edge for a lock: 4 lost, 1 equal; with its chain latency 0: 11 lost, 1 equal;
- every locked instruction ranked last: 12 lost (ten dword `lock xadd` destructors of the 0xf33190 family, 0x13224a0,
  0x1322510, JsDevice::AllocateOnionMemory); only one with dead results: 1; only 4 bytes or less: 9;
- dead results and 4 bytes or less: 0 lost, 20 equal, but FUN_00cb5f90 (0.959 to 0.949) and FUN_010f17f0 (0.214 to
  0.179) move away: the base has a `lock inc` first before a free lea or `mov r8d, imm`; the kind is what the sites
  separate;
- `lock inc` one micro-op too (m5): 3 rows lost, 12 drafts lower;
- a model-only form (m1 to m4): at most one draft equal, for the reason above.

**No public state.** No release from 3.3 to 4.0.0 ranks a locked instruction in latency_sort or PostRASchedulerList,
or gives LOCK_DEC one micro-op; upstream r343671 (8.0.0) sets WriteRMW to zero micro-ops for every read-modify-write,
which loses rows (D84). Sony's authorship of either rule is not shown.

**Against.** The two patches are local rules with no public form, and their single theme (a lock dec treated as
cheaper than 3.7.1's model says, in two passes) is shown by the bytes, not by a model the developers are known to
have had. The widths are not told by the module (no qword or narrow `lock dec` changes); they take LOCK_DEC's four.
The dec-against-inc split rests on the drafts FUN_008acb00, FUN_00cb5f90 and FUN_010f17f0 and three rows, not on a
known mechanism. 0x3ff7b3 is explained by neither 3.7.1 nor the rule.

**What would refute it.** A base region where a free move or extension ready with a `lock dec` comes after it, with a
written function to show the input order (0x3ff7b3 is the one candidate found); a base block where a `lock dec` with
an independent one-micro-op neighbour is scheduled as two micro-ops; or a matched row lost on a rebuild with the
rules. Any of them removes the rule or narrows it, with the gate rerun.

**The decision and its bar.** Adopted by the supervisor after rounds 590D and 592C, prepared and measured in round
598C, UNDER THE CONDITION that the whole gate passes with every existing row equal after the compiler is rebuilt with
it. The rows the rules make equal are claimed after that gate (c598/rows_at_install.txt, with
c598/notes_at_install.patch for their notes).

INSTALLED: 2026-11-27 (round 598C's build, swapped into the shared install by the supervisor with no worker running; clang-3.7 1a22b652..., opt 3be5498f..., llvm-link 8903262a...; the gate in full under it: OK; the previous binaries in scratch c598/backup).

## D98. A select on an inlined bool's phi of constants with a null false arm takes the null first, the constants inverted: selnull-01 (2026-12-04)

**Question.** Where a caller selects on isKindOf's inlined result (`object && object->isKindOf(T) ? object : 0` and
its spellings), the base sets the walk's flag on the ENDING edge (`mov sil, 1` before the end test, `xor esi, esi`
on each match edge, `test sil, sil; cmovne rax, rcx` with rcx 0) in 182 functions of the game region and on the
found edge in none; 3.7.1 gives the reverse (0 and 11). No source form reaches it (rounds 607E, 610E). Which rule of
the developers' compiler gives the ending flag (rounds 607E, 610E, 614E, 616E, 620E)?

**Evidence (scratch e607/, e610/, e614/, e616/, e620/).**
- The link IR decides: the build's final IR with the phi's constants inverted and the select's arms swapped by hand
  (e607/f466e40a.ll, f8d6590a.ll) is the base under code generation alone, 0 tokens differ.
- The pass and the line (round 614E, e614/pk1.all against e610/p0.all): at the first InstCombine after the link's
  inliner the select's condition is the inlined return phi, nested by the unit's LoopSimplify exit; 3.7.1 tries only
  the fold into the phi (InstCombineSelect.cpp:1122-1127), refused on a nested phi (InstructionCombining.cpp:788,
  "Itself a phi"); JumpThreading flattens the phi later and the next LoopSimplify nests it again before the late
  InstCombine, so no InstCombine sees it flat and the unit's polarity stays to the end.
- Census (e610/census.py, census_obj.py; e614/census_split.txt, irsel_m0.txt): the base's 182 are 0 rows, 16 drafts
  (14 of the select form), 76 unwritten next to a row and 90 other unwritten; the walk itself is the same in 141
  matched rows, none with a flag. In the build's final link IR 13 selects sit on an i1 phi of constants in 12
  functions: the 11 isKindOf drafts and two rows that agree with the base (FUN_00dbdc20: a two-use phi, null already
  in the true arm; FUN_0143f360: a three-use phi, no null).
- Candidates (round 614E: c602/build's objects relinked into a scratch opt and clang with InstCombineSelect.cpp
  switched, -e614-inv; control, switch off: the link module and all 6,641 stage-1 units byte-identical to the
  installed compiler's). Over the whole module:

  | candidate | symbols | rows lost | drafts equal |
  |---|---|---|---|
  | k1 select(C, X, null), C a one-use i1 phi tree of constants: inverted, arms swapped (the patch) | 10 | 0 | 4 |
  | k1 at both stages | k1's module | 0 | 4 |
  | k2 any constant false arm | k1's link module byte for byte | | |
  | k3 a one-use tree inverted when its trues outnumber its falses | k1's link module byte for byte | | |
  | k4 k3 with a several-use phi whose uses are all selects | 11 | 1 (FUN_00dbdc20, 0.49) | 4 |

- Held out (round 616E): the five ready unseen functions of the census, fixed from the base's bytes before any
  compile (H1 0x13937c0, H2 0x1380880, H3 0x13803d0, H4 0x1399ac0, H5 0x2210c0), written until the flag was the
  only difference: 5 of 5 equal under k1, none under the installed compiler, every prediction written before the
  compiles right; k1, k2 and k3 symbol-identical over them.
- Controls, a walk whose found pointer is tested after the loop with no flag in the base (a pointer phi): 0xcf5b00
  (616E), 0xb4c750 and 0x3d8aa0 (620E: Object016b6590::slot8's draft and leaf_003d8aa0.cpp, written against the
  installed compiler; the walk and the test of its found pointer the base's, the rest of each a residual of its
  own). Scored under the switch (e620/lnk.sh: control, switch off, equal to the tree's module in every symbol): k1
  changes 15 symbols, e614's 10 and H1 to H5, and none of the three controls.
- The rule built from the pristine sources with the host patch and all twenty patches (round 620E,
  e620/build_cc.sh, prefix e620/install: clang-3.7 2a0d0c6d..., opt c99bf6a4..., llvm-link ccfb736f...; each patch applies clean in the glob's order, lxadd-01 with
  an offset of 3 lines and structor-01 of 1), the whole game module from source, both stages (e620/var620.py;
  control, the installed compiler through the same script: 0 symbols differ from the tree's module but FUN_00466f20, new in this round). 16 symbols change, 0 matched rows among them: ROWS
  LOST 0. They are the switch build's 15 (e614's 10 and H1 to H5) and FUN_00466f20 (written in this round, the
  body of FUN_00466e40 for the condor's type); none of the three controls. Drafts equal 10, each with its targets
  verified (e620/rows_at_install.txt): FUN_00466e40, FUN_00466f20, FUN_008d6590, FUN_00968120, FUN_0137e190,
  FUN_013937c0, FUN_01380880, FUN_013803d0, FUN_01399ac0, FUN_002210c0. Closer: FUN_00b41780 0.05 to 0.98,
  FUN_00963260 0.15 to 0.83, FUN_009522e0 0.09 to 0.32, FUN_007d6930 and FUN_007d6f50 0.22 to 0.57, the 0x7d8be0
  family 0.32 to 0.49. Lower: none (one pairing of FUN_001a3e00 with FUN_00963260's symbol, 0.038 to 0.037, is not
  a draft of it).

**The rule.** `tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch`, the thirteenth of the game
line in the glob's order (after lxadd-01, before selsink-01): in visitSelectInst, before the fold into a phi,
select(C, X, null) with C a one-use i1 phi whose incoming values are constants or such phis and X not a constant
becomes select(C', null, X), every constant of the phis inverted. Unchanged: FoldOpIntoPhi and its bail; a phi with
more than one use; a non-null false arm; every other pass; the library line (3.3). At stage 1 it never fires (the
condition there is a call); it acts at the link.

**Sites for and against.** For: the drafts made equal (four of round 614E, five held out of round 616E); the census's
182 against 0. Against: none in the module or in the held-out set; the three controls unchanged.

**Source forms the bytes exclude.** Round 610E (diag/form.sh, diag/d1.cpp, d2.cpp): six forms of isKindOf (the
tree's; `while (t && t != type)`; `for (; t; t = t->parent)`; a bool local and break; the end test before the
compare; `return t == type`) give the found flag; an int result keeps an int phi (`mov esi, 1` on the matches); the
walk inline at the unit with ten caller spellings (with and without `!`, `?:`, `if`, the null test inside or
outside) is threaded by JumpThreading before any InstCombine and leaves no select.

**No public state.** No release from 3.6.2 to 4.0.0 inverts a phi's constants for a select or puts a null arm first
(InstCombineSelect.cpp of 3.6.2, 3.7.1 and 4.0.0 read: the `not` swap, :1169, and the phi fold, :1123, only); stock
opt 3.8.1, 3.9.1 and 4.0.0 fold the select into a pointer phi on the same cut. A local rule like D92 to D97; Sony's
authorship of it is not shown.

**Against.** The rule has no public form and is fitted to one shape, an inlined bool's walk under a select. k1, k2
and k3 are not separated: every one-use phi-of-constants select of the module and of the held-out set has a null
false arm and more trues than falses, so whether the base's rule is the null arm, any constant arm or the majority
of constants is not told; the patch takes the narrowest. The 166 unwritten sites of the census are read by a byte
scanner, not one by one. H6 (0x4593b0, the select's result null-tested after the walk, `test r13, r13; je`, where
the base still keeps the ending flag) is not written: the sharpest pair against the pointer-phi controls is
unscored.

**What would refute it.** A base site where a one-use i1 phi of constants feeds a select with a null false arm and
the found constant is kept (a `mov r8, 1` on the match edge before a `cmove` to null); a control (a walk whose found
pointer is null-tested with no flag in the base) that the rule gives a flag; a site with a non-null constant false
arm or a minority of trues that separates k1 from k2 or k3 against the patch; or a matched row lost on a rebuild
with the rule. Any of them removes the rule or narrows it, with the gate rerun.

**The decision and its bar.** Adopted by the supervisor after rounds 614E and 616E, prepared and measured in round
620E, UNDER THE CONDITION that the whole gate passes with every existing row equal after the compiler is rebuilt
with it. The rows the rule makes equal are claimed after that gate (e620/rows_at_install.txt, with
e620/notes_at_install.patch for their notes).

INSTALLED: 2026-12-04 (round 620E's build from the pristine sources with the host patch and all twenty, swapped into the shared install by the supervisor with no worker running; clang-3.7 2a0d0c6d..., opt c99bf6a4..., llvm-link ccfb736f...; the gate in full under it at this commit; the previous binaries, clang-3.7 1a22b652..., opt 3be5498f..., llvm-link 8903262a..., in scratch e620/backup).

**Limit found, round 631E.** The select whose result is null-tested (0x82fb30 and 0x4593b0: `test dl, dl; cmovne
rsi, rax; test rsi, rsi; je`, the ending flag kept in the base) never reaches the link as a select, so the rule never
sees it: the unit stage's JumpThreading unfolds it into branches before the link (TryToUnfoldSelect, a phi of the
cast's select whose null arm folds the null test; scratch e631/s1_82f.fn, pass 492), and with the cast's null test
written outside the cast (an `if`) InstCombine folds the test instead, with the same bytes (both forms compiled,
e631/notes.md item 3; FUN_0082fb30 20/50 either way). From the base's bytes only (e632/selnull_count.py,
selnull_count.txt): of the 182, 5 null-test the flag's select at the next instruction (0x4593b0, 0x82fb30, 0xb07b90,
0xb47ac0, 0x136fe70) and 36 in all null-test it in straight line before any dereference (conditional branches
falling through and register copies followed); 62 dereference it first and 84 store, pass or merge it. Round 632E
compiled three of the 36: FUN_00a7a570 (both casts null-tested by `if (!from || !to)`) is unfolded the same way, while
FUN_003319f0 and FUN_00331db0 (the second cast's result tested after a merge with the search's null) are equal under
the rule. No compiler change: whether the developers' unit stage kept the select or a source form keeps it is open
(cookbook 13301).

## D99. The library region's second generation is LLVM 3.4 with the library line's three PS4 items: cxx=3.4-src (2026-12-05)

**Question.** D22's first stretch, [0xaeb20, 0xc4990) since D22's addendum (round 711S, docs/DECISIONS-D1-D44.md),
compiles under no installed compiler: stock 3.4 gives its register assignment, cdqe and 8-bit zero, but lacks the
nop after __stack_chk_fail, the strong protector and the unrotated folded-latch scan. Does upstream 3.4 with the three
items the library line's 3.3 already carries (D20 sspstrong, D26 sspnop, D36 looprotate) reproduce the stretch, and
on what held-out functions (rounds 711S, 715S, 732S)?

**Evidence (scratch s711/, s715/, s732/).**
- The build (s715/llvm-3.4-src, s715/patches/): upstream 3.4 sources (llvm-3.4.src.tar.gz sha256
  25a5612d692c48481b9b397e2b55f4870e447966d66c96d655241702d44a2628, clang-3.4.src.tar.gz sha256
  22a9780db3b85a7f2eb9ea1f7f6e00da0249e3d12851e8dea0f62f1783242b1b, releases.llvm.org; signatures fetched, key
  55F5CD70BB5A0569 not in the local keyring, not checked) and four patches, now
  `tools/patches/llvm-3.4-host-01-llvm-build-python3` (build tooling only), `llvm-3.4-sspstrong-01-fstack-protector-strong`
  (the 3.3 port; CodeGenModule's line in 3.4's AttrBuilder form), `llvm-3.4-sspnop-01-stack-chk-fail-nop` (3.4 calls
  the failure as a libcall, an external symbol, from its SelectionDAG check, r188766: the 3.3 test of a global alone
  gave no nop, measured on 0xb8c80; the test takes either, as 3.7.1's) and
  `llvm-3.4-looprotate-01-no-rotation-after-latch-fold` (the 3.3 hunk unchanged). Host flags as 3.3's
  (`-std=gnu++98 -fno-lifetime-dse -fno-delete-null-pointer-checks`). The four patches applied to the pristine tarballs
  give the built tree exactly (diff -r).
- The script reproduces it (round 732S): `TLG_CC_DIR=s732/dry/cc1 JOBS=2 nice -n 15 tools/build_llvm.sh 3.4` fetched
  both tarballs by the pins, applied the four patches and installed in 120 minutes. Its bin/clang (raw sha256
  c2317ec0...) is 715S's (7a26925f...) byte for byte but for what the build writes into the driver: the install prefix
  (two 16-byte pieces of an inlined copy; the dry prefix was chosen the same length as 715S's), the build's __TIME__
  (twice) and the GNU build-id; with those three swapped the sha256 is 7a26925f... (s732/dry/normalise.py,
  normalise.out). A real install's prefix is another length, so its binary will not hash 7a26925f...: it is checked
  by the code it produces (the install steps below).
- Held out (s715/heldout.md; library flags with -fstack-protector-strong, tools/match_check.py --obj):

  | function | shape | 3.4-src | stock 3.4 (-fstack-protector) |
  | --- | --- | --- | --- |
  | 0xb8c80 | protector, HK_ERROR report (named by 711S) | = | nop missing |
  | 0xb10c0 | three folded-latch scans (named by 711S) | = | 271 bytes, scans rotated |
  | 0xbc910 | local hkArray whose address is passed, no char array (named by 711S) | = | no protector |
  | 0xbc840 | float arithmetic: int coords to float, mul, add (chosen before compiling) | = | (data load order needed one source fix, same under both) |
  | 0xbcdc0 | hkArray grown by 0xa70, counted copy loop (chosen before compiling) | = | = |
  | 0xbca50 | protector, 0x200 buffer and a stream in one frame (chosen before compiling) | = | nop missing |

  0xb10c0 was 32/70 with 711S's source under 3.4-src (scans already the base's); the residual, the base's reload of
  the start vertex before the if's re-scan, is a source property (a memberwise operator= of the edge, cookbook 13640;
  IR dumps s715/obj/b10c0.all.ll). 0xbc840: the data pointer read first (cookbook 13641).
- Regression (s711's stock-3.4 results under 3.4-src): 0xbc7d0, 0xb35d0 (D0), 0xb3670 (D1), 0xb0dc0, 0xb3440 stay
  equal; 0xbce90 stays 9/11 (a source question). 0xc6420 (a 3.3-generation object) is not equal under 3.4-src
  (18/22), as it must not be.
- Rows already claimed: 0xb6bf0, 0xb6d00, 0xb6d10, 0xb6d20, 0xb8a80, 0xc0af0 equal under 3.4-src (again in round 732S
  with the dry run's clang); so is 0x18ce10. 0x18ce30 (21/25: `xor al, al` before the varargs call, 3.3's MOV8r0) and
  0x18ce80 D1/D0 (scheduling) are NOT: the object [0x18ce10, 0x18e1e0) (tools/eh_objects.py) is the 3.3 generation,
  and its rows stay under src/libs/.
- Against the prebuilt 3.4 (-fstack-protector, where sspstrong is inert): 290 compiles (tools/probe/batch*.cpp and
  every eighth file of src/libs/, library flags, -g), 274 identical in disassembly and relocations; 13 differ by one
  nop after each __stack_chk_fail call and nothing else (sspnop); 3 (hkResourceHandle.cpp, func_00006480,
  func_0013cf50) differ in loop shape and registers, attributed to looprotate by their scans' form, NOT proved (no
  host-patch-only 3.4 build was made; the install's `--verify` of such a build is that proof).

**Finding.** The stretch's compiler is upstream LLVM 3.4 with sspstrong, sspnop and looprotate, the library line's
own PS4 items, and without D27's single store merge (0xb3440 merges both runs, round 711S). With them, 6 of 6
held-out bodies and every probe that stock 3.4 already matched compile equal.

**Excluded.** 3.3 (8-bit zero, cdqe, register assignment: D22's addendum), 3.5.2 (LSR pointer induction variables in
0xb0dc0), 3.6.2 and later (the btver2 machine model's order), stock 3.4 (the three items above).

**Against.** Not measured: ssplayout. 3.4 carries r191570 and r193653 (the protector's layout analysis) but not
r197653, r200601 or r199684, so a protected frame is laid out by MayNeedStackProtector; the two protected frames
tested (0xbca50: one large array and a stream; 0xbc910: one address-taken array) are equal, and a frame with a small
array or an address-taken scalar beside a large array is the first test of it. The looprotate attribution of the
three prebuilt differences is not proved. The second stretch [0x18adc0, 0x18ce10) is one object (eh_objects: 0x18adc0,
0x18bf80, 0x18c930) with two cdqe and the nop after both its __stack_chk_fail calls; no body of it was compiled.

**What would refute it.** A function of the stretch that 3.4-src cannot reach where 3.3-src or another release does
by the same source; a held-out protected frame laid out otherwise than the base (the ssplayout question); a row of
the stretch lost when its file moves under the line; or a host-patch-only 3.4 build that does not compile every
probe and source to the prebuilt release's code.

**Flags line.** `src/libs/havok/Common/Internal/GeometryProcessing/ cxx=3.4-src` followed by the `src/libs/` line's
flags unchanged (`-target x86_64-pc-freebsd9 ... -fstack-protector-strong ... -Isrc/include -g`). It moves
hkgpConvexHull.cpp's four rows (equal under both lines) to 3.4-src. The stretch's rows in src/libs/unknown/
(leaf_000b6d00.cpp, func_000c0af0.cpp) compile equal under both lines and move under the prefix when homed. The
second stretch needs a home (not geometry processing by its neighbours: hknp broad phase) and then a line of its own
with the same flags.

**The decision and its bar.** Proposed by rounds 711S and 715S, the tooling made by round 732S, UNDER THE CONDITION
that no line selects 3.4-src before the compiler is installed in the shared tools/cc and that the whole gate passes,
every existing row equal, once the line is in. Until then main builds without it: `tools/compile_cpp.sh` and
`tools/gen_ninja.py` stop with the command that installs a compiler a line names and tools/cc lacks.

**Install steps (supervisor, no worker running).**
1. `JOBS=2 nice -n 15 tools/build_llvm.sh 3.4` (about two hours on 2 jobs): fetches the two pinned tarballs into
   tools/cc/src, applies the host patch and the three PS4 items, installs tools/cc/llvm-3.4-src (bin/clang the
   binary, lib/clang/3.4/include) and writes its .build-stamp.
2. The pristine proof, optional but owed: the same with the three PS4 items moved aside (a host-patch-only build)
   and `tools/build_llvm.sh 3.4 --verify` against the prebuilt tools/cc/llvm-3.4; then rebuild with the four.
3. `s732/units/after_install.sh <tree>`: applies s732/units/tree.patch (the hull's vertex, triangle and data fields
   and the members the bodies call; the reset FUN_000aeb20's two pointers at +0x130 become the vector the
   position decode multiplies by), adds the two new units under GeometryProcessing/unknown/, inserts the flags line
   and its comment and appends nine rows (0xb3440, 0xbc7d0, 0xb8c80, 0xbca50, 0xbc840, 0xbcdc0, 0xbc910, 0xb10c0,
   0xb0dc0, each equal under the dry run's clang with its targets checked, s732/units/probe_results.txt), then
   regen, and prints the quick_diff commands. 0xb3670 and 0xb35d0 are equal too but held back: the destructor
   stores the vtable at 0x16a3bd0, which no row of config/vtables names (a D12/D14 ruling for _ZTV14hkgpConvexHull,
   whose constructor _ZN14hkgpConvexHullC1Ev is 0xb3490), and calls the data's destructor 0xb2ff0, which no claimed
   unit defines (s732/units/pending/).
4. tools/setup.sh learns `bash tools/build_llvm.sh 3.4` beside 3.3 and 3.7.1, docs/BUILDING.md's row says so, and the
   gate runs in full.

**Claimable.** 60 unrowed functions in [0xaeb20, 0xc4990) and 3 in [0x18adc0, 0x18ce10): 63; 9 of them ready
(above), 2 more after the vtable ruling and 0xb2ff0. 0xbce90 is 9/11 (source order).

INSTALLED: pending.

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

