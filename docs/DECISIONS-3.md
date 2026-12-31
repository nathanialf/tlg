# Decisions, D157 onward

The record continues from docs/DECISIONS-2.md (D100 to D156), in the same form.

## D157. NOT TAKEN: a field at offset 8 of a struct declared with an alignment keeps the struct's: fieldalign-01 stays as installed (2026-12-23)

**The question.** FUN_00463a90 reads `z` and `w` of an `alignas(16)` position with two 4-byte loads (0x463e37, 0x463e3b); this build makes one 8-byte load and a shift (tree b, round 2286B). Is the struct's alignment given to too many fields, and should `fieldalign-01` (D81) act on the member at offset 0 alone?

**The mechanism (LLVM 3.7.1).** GVN widens an integer load up to its alignment when that covers the next load (MemoryDependenceAnalysis::getLoadLoadClobberFullWidthSize, lib/Analysis/MemoryDependenceAnalysis.cpp:282-351). The rule reads the float at offset 8 with `align 8`; the field's own alignment, 4, would stop it.

**What the base shows: against the narrowing.**
- **A row:** FUN_00371830 (CondorAi2SlideController3add, two aligned points by reference). The base reads each with two 8-byte loads and splits all four by a shift of 32: 0x371844 and 0x37184b at offset 0, **0x371847 and 0x37184e at offset 8**. The installed rule gives it; the narrowed one reads `z` and `w` apart (`mov r8d, [rsi+8]; mov r10d, [rsi+0xc]`, 40 bytes of frame for 56) and the row is lost.
- 0xf3f886 and 0xf3f9f4 (FUN_00f3e070): the rotation at +0x740 (and +0xce0) of a lazily made pose, its `z` and `w` read by ONE 8-byte load of +0x748 and stored as `esi` and `esi >> 32`, while the position's `w` and the rotation's `y` are read alone. The same idiom in the tree's own words (tlg_game_fadeframe013eb270.h; `x1992/v/pr98/p.cpp`) gives that load with the installed rule and two 4-byte loads with the narrowed one.
- **The whole module with the narrowed rule** (a445417bb with the open text patches; 749 units differ from the front end, 485 after the unit stage, 23 functions after the link; `x1992/log/fa2.out`): **5 rows lost** (FUN_00371830, FUN_00ff6260, FUN_01262930, FUN_01409390, FUN_0148e320), none gained; drafts 3 toward, 3 away, 9 the same. The rule's six witness rows hold under both.

**The twelve sites of the census that were not traced.** Two are the counter-examples above. Three split a 64-bit address (0x131516d, 0x131bf9c, 0x131bfdf). Seven stand in a run of 8-byte loads of one 16- or 32-byte record (0x4367d1, 0xe9a111, 0xebc459, 0xf8efaa, 0x1145599 and its copy 0x12e3bc9, 0x12952a6). The draft's reading of such pairs as "a record copied in two halves, no widening" is withdrawn: an integer copy is not split by a shift, and two widened pairs look the same.

**What 0x463e37 is.** A question of our text, open: the copy there is made of loads GVN did not see as neighbouring integers at an alignment of 8. The position itself is aligned (`vmovaps` of it in FUN_00430580, a row). Read at a float's alignment the four values come out in the base's form (a diagnostic with a cast, `x1992/v/i5/diag463.cpp`), so the point is made through something that takes the position as a four-byte aligned Float4; which helper is not known.

**Not measured.** The narrowed rule on the text of 5c93dd79b (FUN_00463a90 as a single unit only: 501 to 502 aligned instructions of 884).

## D158. NOT TAKEN: the pass's own threshold of 0 on src/sce, where three drafts keep a loop the rule splits (2026-12-23)

**The question.** `unswitch-01` lets the units' LoopUnswitch split a loop on a branch whose whole condition is invariant. It was taken for the game's prefix; `src/sce` (D91) compiles with the same binary. Does the base show it there?

**What the base shows (`x1992/w/invbr.py`, `loops.py`, `br.py`).** Three sites against, none for:

| site | the base | with the rule | without |
|---|---|---|---|
| 0x1ae76c, FUN_001ae620 | `cmp dword [rbp-0x6c], 0; jne` inside its one loop, 690 bytes | two copies of the loop, 930 | one loop, 677 |
| 0x1ac083, FUN_001abaf0 | the x loop's guard `cmp r14d, ecx; jne` inside the y loop, 1,660 bytes | the guard outside the y loop, 1,684 | inside, 1,663 |
| 0x1ac763, FUN_001ac1d0 (its twin) | the same, 1,660 | outside, 1,676 | inside, 1,660 |

All three are drafts; no row of src/sce moves either way. FUN_001ad2b0 and FUN_001ad690 have the same loops under both.

**The game still needs the rule.** In a mini of nine units through both stages (`v/nu98.json`) 14 rows are lost without it (0x13e5560, 0x13fae50, 0x141ce50, 0x143d9c0, 0x1449480, 0x14677a0, 0x13f0fa0, 0x13f0770, 0x13f66a0, 0x13f5e70, 0x1404480, 0x1471260, 0x1487be0, 0x14873b0): the link has no LoopUnswitch. So, unlike `lcssa-01` (D156), one released pass list does not explain both kinds of object.

**The decision.** Not taken. The option proposed was `-mllvm -loop-unswitch-threshold=0` on the `src/sce/` line of config/flags.base.txt, the released pass's own option (lib/Transforms/Scalar/LoopUnswitch.cpp, default 100). It gains no row: all three sites are drafts, and a flag goes onto a prefix with a row that needs it, not ahead of one. The same holds for `src/game/sndx/`, where D159's second arm measured it (0 rows lost, 7 drafts nearer, none equal).

**Measured.** 90 of 90 rows of src/sce equal (88 and D156's two) with the landing's compiler; the objects of the four functions' units byte-identical to those of a compiler without the patch.

Of the 84 units only two objects change by the option: leaf_001aaaf0.cpp and leaf_001ae3f0.cpp, which hold the five drafts named here.

**What is not excluded.** That the original had this option: nothing shows it. The option only takes the project's own rule off a prefix where the base refuses it; the released pass at -O2 refuses these loops by itself.

**Trigger to revisit.** One of the three drafts, or a sndx draft of D159's list, equal with the option and not without it: then the option goes onto that prefix with that row. Against it: a src/sce or sndx function with a loop split on an invariant branch.

## D159. LoopUnswitch counts an atomic as three instructions: unswitch-03 replaces unswitch-01 (2026-12-23)

**The question.** `unswitch-01` lets the units' LoopUnswitch split a loop on a branch whose whole condition is invariant. Written functions keep such a branch in the base and this build splits it out: FUN_00c1c9f0, FUN_00efac60, FUN_008113a0 and others. unswitch-01's text named that as its refutation, for a row; a function the rule breaks never becomes a row. What tells the split loops from the kept ones?

**The mechanism (LLVM 3.7.1, lib/Transforms/Scalar/LoopUnswitch.cpp).** countLoop (:240-286) takes the loop's size from CodeMetrics and refuses the split over a budget of 100 (:70). An atomicrmw or cmpxchg is 1 there (getOperationCost's default). With 2 more for each, three loops go over the budget and none that the base splits does.

**The value (sizes as the pass logs them on the text of 998703dad, `x1992/w/ulsum04.py`).** S + kA against 100:

| function | S | A | the base | so |
|---|---|---|---|---|
| FUN_00efac60 (sndx) | 97 | 2 | kept | k >= 2 |
| FUN_00c1c9f0 | 94 | 5 | kept | k >= 2 |
| FUN_008113a0 | 95 | 7 | kept | k >= 1 |
| FUN_00726360, a draft | 94 | 3 | split | k <= 2 |
| FUN_00e6f120, a row | 60 | 3 | split | k <= 13 |

k = 2 alone. The upper bound stands on a draft, whose size is our text's and not the base's; with 3 its split is gone in a mini (512 bytes for 842; 830 with 2). The unroller's count (D103, unrollcost-01: 3 more) was fitted to 2 or 3 and is not changed here.
Two empty statements beside each atomic would cost 2 (TargetTransformInfo getCallCost, 1 for a call without arguments): round 1960X read the same number from the unroller. That the original's source had them is INFERRED and has not been shown; the whole-module form of that reading lost 20 rows then.

**The decision (proposed).** `tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch` in unswitch-01's place: its two changes, and the count.

**Refused on the way.**
| candidate | refuted by |
|---|---|
| the pass at the link and not in the units (unswitch-02) | whole module: 20 rows lost, FUN_0113f570 and FUN_00e6f120 among them |
| integer compares only (`patches_final02/`) | FUN_00de11d0: its base loop is split on a pointer's null test (0xde1285) |
| only the guard of an inner loop | FUN_00e6f120, a row: split on an int that guards no loop |
| those files at -O3 by the released compiler | 190 of 359 rows lost in 28 files |
| +3 per atomic, the unroller's | FUN_00726360 |
| the budget of a whole file, as up to 3.6.2: forgetLoop did not give back the quota of a loop that was split (LoopUnswitch.cpp:284 there, :296 in 3.7.1) | FUN_01448740, a row with two splits (66 and 58) in one function; 25 of 145 rows of a mini lost |

The last one matters for the trees: with 3.7.1's forgetLoop the order of a file's functions does not change what is split. The library line (3.3) is the other way (cookbook 830, 840).

**Measured over the whole module (998703dad; `x1992/w/arms04.sh`, `log/arms04.out`).** Control: every unit, the link and the code by tools/compile_cpp.sh and tools/game_module.py with the installed compiler, no option of a study build: 12,911 game rows, 0 not equal. The candidate by the same tools:

| units whose bitcode changes | functions changed | rows lost of 12,911 | newly equal |
|---|---|---|---|
| 3 of 9,692 | 3, all drafts | 0 | FUN_00c1c9f0 (140 of 140, 515 bytes), FUN_00efac60 (159 of 159, 545 bytes) |

The third is FUN_008113a0, 1,325 to 905 bytes, the base's size, not equal (36 of 238 in place). src/sce: 84 of 84 objects byte-identical.
How the candidate was built: the six source files that differ from an older whole build of the same settings were compiled from the patched tree with that build's own command lines and linked with its other objects. The same recipe with the installed patches gives the installed compiler's output byte for byte: 9,692 of 9,692 units, the link and the code. The whole build by tools/build_llvm.sh is the landing's.

**sndx with the pass switched off** (a second arm, `-mllvm -loop-unswitch-threshold=0` on that prefix, D158's option for src/sce; NOT part of this decision): 0 rows lost, 7 drafts change and none is equal. Bytes, before / with it / base: FUN_00ed2db0 559 / 527 / 495, FUN_00ed8280 744 / 680 / 664, FUN_00edd7f0 1,178 / 719 / 715, FUN_00ee0d50 903 / 872 / 885, FUN_00f05a70 621 / 580 / 596, FUN_00f0eab0 1,140 / 736 / 720, FUN_00f171c0 2,422 / 1,985 / 1,968. No written sndx function speaks for a split and seven against it.

**What it does not explain.** Drafts that keep a branch and hold too few atomics:
- FUN_00c2edd0 and its twin FUN_00d87fd0 (72, one atomic: 74). Last round expected the count to keep them; it cannot.
- FUN_01331500 (37, no atomic).
- sndx: FUN_00ed2db0, FUN_00ed8280, FUN_00edd7f0, FUN_00ee0d50, FUN_00f05a70, FUN_00f0eab0 (94, 2 atomics: 98), FUN_00f171c0. No sndx function is known that the base splits. A pass that does not split at all fits every one of them, FUN_00efac60 included, so FUN_00efac60 is a witness for the count only if sndx has the game's pass.
- src/sce: 0x1ae76c, 0x1ac083, 0x1ac763, and the first such loop of leaf_001aaaf0.cpp (FUN_001aace0, size 55, kept in the base). No atomic in any (D158).

**What is not excluded.** That sizes differ for another reason: the three kept loops stand at 94 to 97 of 100, so any 4 to 7 instructions more in the units' form of these loops (a helper with more in it, taken in line) would keep them under unswitch-01. FUN_00c1c9f0 and FUN_00efac60 are equal without such a change, but the final bytes do not show the units' size. The rule acts at three sites of our module and rests on them, one draft for the upper bound, and no row against.

**Trigger to revisit.** A row whose base splits a loop with S + 2A over 100, or keeps a whole invariant branch in one of 100 or less.

## D160. The link's GVN without scalar PRE stays: ltopre-01 measured again (2026-12-23)

**The question.** ltopre-01 (D83) is a local rule. Two rules beside it were withdrawn (D152, D156). Does any row still need it, on today's compiler and text?

**Measured (round 2002X, the whole module of fa7bfc587; control 12,901 rows, 0 not equal; the same units, the link's GVN with the released scalar PRE; the study's build of the installed patches, whose link is the installed one's byte for byte with the option off).**
9 rows lost: FUN_00236a70, FUN_00307330, FUN_00402110, FUN_00471a40, FUN_00537730, FUN_00537910, FUN_00d68b80, FUN_00db01b0, FUN_00dce910. 2 drafts are newly equal without it (`x1992/t/cmp_pre.txt`).

**The decision.** ltopre-01 stays. No change of the compiler.

**What is not excluded.** The two drafts that are nearer without it have not been read. FUN_00decbe0 was named against the rule and does not depend on it any more.

**Trigger to revisit.** A row that needs the scalar PRE at the link.

## D161. NOT TAKEN YET: after allocation the reload of a locked increment's or decrement's address is taken after the constants: lockreload-03 waits for a row (2026-12-23)

**The question.** At 0xe952a0 (FUN_00e95140) the base has `mov r14d, 1; mov rax, [rbp - 0x98]; lock inc [rax]`. This build takes the reload first. D146 settled the same order for LCMPXCHG and left the increment out: 23 nodes stand between a reload and its `lock inc`.

**The mechanism.** The post-RA list scheduler takes the highest node (`latency_sort`, lib/CodeGen/LatencyPriorityQueue.cpp). The reload has height 4, the increment 3, a free constant 0 (tree e's trace, `x1992/in/for_study_e2280_lock_order.md`). No order of the source's statements turns it.

**What the base shows (`x1992/w/recon02.py`, the whole game text; a lock fed by a frame reload with one reader; free constants only).**
| lock | constants above the reload | between | below |
|---|---|---|---|
| inc | 55 | 0 | 0 |
| dec | 6 | 0 | 0 |
| xadd | 2 | 1 (0x8a7916) | 0 |
| cmpxchg (D146) | 54 | 1 (0xed7a14) | 1 (0xeb5457) |

The 23 between are copies and arithmetic: they refute "the reload last of all" and not this. xadd is left alone.

**The decision.** Not taken yet: the rule loses no row and gains none (its one witness in written code, FUN_00e95140, goes from 532 to 534 of 546), and a rule goes in with a row. The patch is kept outside the tree (the study's `patches_final04/`). It is taken when FUN_00e95140 or another function is equal with it and not without it. **The rule as proposed.** `tools/patches/llvm-3.7.1-lockreload-03-inc-dec-reload-after-constants.patch`: in LatencyPriorityQueue::pop, when the best node is such a reload and the queue holds MOV32ri, MOV64ri, MOV32ri64, MOV64ri32 or `xor r, r`, the best of those is taken.
Round 2002X's first form asked MachineInstr::isMoveImmediate, which no X86 instruction of 3.7.1 answers (lib/Target/X86/*.td sets no isMoveImm): it did nothing.

**In a mini (20 units).** FUN_00e95140: 532 to 534 of 546, 0xe952a0 the base's. The spills at 0xe95211 and 0xe9521d do not move.

**Measured over the whole module (998703dad, code generation of the control's linked module; control as in D159).** 2 of 16,659 functions change: FUN_00e95140 (532 to 534 of 546) and FUN_0088b4e0 (a partial text, 18,026 bytes of 102,307: no witness). 0 of 12,911 rows lost, none newly equal. The rule has one witness in written code; the census carries it.

**What is not excluded.** That the original's order comes from something the block holds and we do not (tree e's reading of a statement without bytes in front of the decrement).

**Trigger to revisit.** A base site with a free constant between such a reload and its lock.

## D162. src/sce/ compiles with LoopUnswitch's own threshold at 0: FUN_001ae620 is the row that needs it (2026-12-23)

**The question.** D158 left the option untaken for want of a row: three drafts of src/sce keep a loop the project's `unswitch-03` splits. Its trigger was one of them equal with the option and not without it.

**The row.** FUN_001ae620 (690 bytes, 187 instructions), one object, one stage, no link. The base tests three things that do not change in its one loop: the flag at 0x1ae76c, the bits at 0x1ae7a0 and the compressed byte at 0x1ae794. With one text (`x1992/patches_src12/01_FUN_001ae3f0_FUN_001ae620.patch`):

| flags | bytes | instructions equal in place | |
|---|---|---|---|
| the gate's | 916 | 23 of 187 | the loop in two copies |
| `-mllvm -loop-unswitch-threshold=0` | 690 | 187 of 187, every target right | EQUAL |

Its sibling FUN_001ae3f0 (549 bytes, 140 instructions) becomes equal by the same patch under both flags.

**The decision (proposed).** `-mllvm -loop-unswitch-threshold=0` on the `src/sce/` line of config/flags.base.txt. It is the released pass's option (lib/Transforms/Scalar/LoopUnswitch.cpp, default 100), for the whole prefix, with no compiler change. The prefix is Sony's SDK objects (D91): compiled apart from the game and never seen by its link.

**Measured (285293e46, the installed pair db9d4a86 / fcb07930; both arms by tools/compile_cpp.sh, the second with that one line changed).** 84 units. Control: 90 of 90 rows of src/sce equal. With the option: 90 of 90, and FUN_001ae620. On the text of 285293e46 the option changes two objects of 84, leaf_001aaaf0.cpp and leaf_001ae3f0.cpp. The game module does not contain these units and is not affected.

**The base, against and for (0x1a3a70 to 0x1afa60, all 126 functions, written or not; 30 have a loop).**
- Kept in the loop, whole condition invariant (`x1992/w/invbr04.py`): 18 sites in 4 functions: FUN_001a44e0 (11), FUN_001ae620 (5), FUN_001aace0 and FUN_001ab100 (1 each). D158's 0x1ac083 and 0x1ac763 (FUN_001abaf0, FUN_001ac1d0) are loop guards and come on top. FUN_001a44e0's loops may be over the budget of 100 in any case and are not counted as evidence.
- Split (`x1992/n12/twins.py`: two loops of one function, neither in the other, with like bodies): none. Six pairs came up, all in FUN_001a44e0, and were read: 0x1a535b and 0x1a5a46 are one helper in line twice, each behind its own two divisions; the other five pairs are searches with different bodies. On three functions known to be split the script finds two (FUN_00e6f120, FUN_013e5560) and misses FUN_00de11d0, so "none" is what this search sees, not a proof.

**What the source reading rests on.** 0x1ae772 `test cl, cl` on a `setne` made above the flag's test: selection exports a branch leaf so only when it is not a compare (EmitBranchForMergedCondition, SelectionDAGBuilder.cpp), which is the inverse of a `depth == 1` used twice: in the check and at the loop's end. The level's test stands ahead of the two `or` and behind the three `setne` (0x1ae87c to 0x1ae899; 0x1ae5bb to 0x1ae5e6 in the sibling): the three tests are all made, without a short circuit, and the loop's header asks the level and the result.

**What is not excluded.**
- Another text that keeps the loop whole under the gate's flags (more instructions in the loop at the unit stage, over the budget of 100). None is known; this one has the base's bytes.
- Three other product orders were compiled for FUN_001ae620; two are equal too. The bytes do not tell which was written.
- That Sony's objects came from a compiler without the project's rule, rather than with an option: the option only gives the released pass's result here.

**Not decided here.**
- `src/game/sndx/`: 135 units, 8 change at the unit stage, one draft in each (D159's seven and FUN_00ec9010). In a mini of 50 units (every unit that changes, its callers and callees) 102 of 104 rows are equal in both arms, the other two have no symbol there in either. 0 rows lost, none gained: not proposed.
- `src/game/`: needs the rule (14 rows, D158). `src/game/anzu/external/ps4/src/gnmx/` is -O0.
- FUN_01331500 has no prefix of its own.

**Trigger to revisit.** A src/sce function whose base splits a loop on an invariant branch.

## D148 addendum 2 (the decision is in docs/DECISIONS-2.md)

**Addendum 2 (2026-12-23, rounds 2312F and 2314F): the kept cursor reads are no mark of an optimised function; FUN_0132f5c0 and FUN_0132e330 are unoptimised, FUN_0132f4f0 and FUN_01330140 are undecided.** The Evidence above classed four functions of the stretch as optimised because a packet's cursor is read once in each arm of the reservation's test (`je J .. mov rax, [rbx+0x10] .. J: mov rax, [rbx+0x10]`). Round 2254F traced why an unoptimised text of the packet cannot give that (the link's InstCombine widens both loads, its GVN puts one in each arm, the late SimplifyCFG hoists the pair). That holds for the PACKET'S text and not for the function around it: a packet writer built in the command buffer's own optimised unit (`src/game/command_buffer.cpp`) and in line at the link keeps both reads in an unoptimised caller.

*What the correction rests on.* FUN_0132f5c0 is equal (983 B, 235 of 235) in the -O0 prefix with its first three packets as such members, and carries two marks that an -O2 unit cannot give, each measured in a compile that failed for it: float sums in source order (`left + width * 0.5` at 0x132f624 and 0x132f628, the guard band's sums at 0x132f925 and 0x132f957; an -O2 unit's Reassociate, which the link's pipeline does not have, reorders both), and the cursor reloaded behind a ternary (0x132f83e, 0x132f8a8), which an -O2 unit has made a select of and carries over.

*The other three, read again.*
- FUN_0132e330 (2,014 B, not written): unoptimised by its own mark: the bool at +0xe55c is tested as bit 0 (`test byte [rdi + 0xe55c], 1`, 0x132ea69), as at FUN_0132eb10's 0x132ee57, where -O2 gave `cmp byte, 0` and -O0 the base. Its vectorised copy is writeDataL2 (addendum 1). Against it, not explained: three loops are entered without a test at the top (the input table's at 0x132e470 with its count tested before it at 0x132e3f9, the search in it at 0x132e47b to 0x132e4a3, the stages' at 0x132e720), where the unoptimised functions keep a header's test even for a constant start (FUN_01330010, 0x1330042). A `do .. while` in the text and an optimised function in line both give that form; neither is measured.
- FUN_0132f4f0 (196 B, a row) and FUN_01330140 (367 B, a row): NO mark of either kind. Neither holds a float sum, a reload behind a ternary, a bool, a loop or a call in tail position. The kept reads (0x132f520 and 0x132f566; 0x1330240 and 0x133025f) were the whole evidence. Both rows are equal in `src/game/unknown/` at -O2; with the packets written in place at -O0 they were not (rounds 2250F and 2252F). They stay where they are: the measured text is equal, and the bytes show no reason to move it.

*Not excluded.* That FUN_0132f4f0 and FUN_01330140 are unoptimised callers of optimised writers, as FUN_0132f5c0 is: the bytes would then be the same by the mechanism above (not compiled). That the interleaving of the two populations by address is only apparent: with this addendum no function of 0x1329f80 to 0x133013d is SHOWN to be optimised.

*The three writers' witness.* setViewport, setViewportTransformControl and setScissor (names derived) stand at no address and have no second site: of the 18 functions of the executable that hold a set-context-register header, none but FUN_0132f5c0 writes the registers 0xb4, 0x10f, 0x206, 0xc, 0x8d or 0x2fa (scan of dword and quadword immediates and of the data segments; a register worked out at run time would not be seen). Their witness stays the kept reads at 0x132f66d/0x132f6fa and 0x132f735/0x132f761.

## D163. An inline definition the libraries' objects hold is a declaration in the game's module: hkSlot's vtable (2026-12-23)

**The question.** FUN_013cc8a0 (81 bytes, the deleting destructor of FunctionSlot00ea8520, over hkSlot) reads hkSlot's vtable as an object of another module: `lea rax, [0x1698ee0]; add rax, 0x10` (0x13cc8a6, 0x13cc8b0), a GOT load the linker relaxed. hkSlot has no key function, so our unit carries a copy of its vtable and destructors, and step 3a of tools/game_module.py made it local with every other used inline definition: one `lea` with the 0x10 folded in, 77 bytes.

**What the base shows (`x1992/n18/census18.py`; all code from 0x1afa60, the 284 vtables of config/vtables*.base.txt that lie in a `lib` range).**

| form | sites | vtables |
|---|---|---|
| the vtable's own address, then `add 0x10` (outside) | 23, in 13 functions | 8: hkArrayStreamWriter, hknpClosestHitCollector, hknpAllHitsCollector, hknpRefMassDistribution, hkSlot, hknpShapeMassProperties, hkGeometry, hkpVelocityConstraintMotor |
| the address plus 0x10 in one `lea` (own) | 0 | 0 |

D50's census had read three library vtables this way. The libraries' objects stand first in the executable, so the link met their definition first and took it.

**The mechanism.** A link that takes a definition from a regular object drops the copies in the bitcode before it links and optimises them. LLVM 3.7.1's own plugin does it in each unit's module: tools/gold/gold-plugin.cpp:469 `drop()` (body or initialiser gone, external linkage), called for LDPR_PREEMPTED_REG (:683). Sony's linker is not available; that it does the same is INFERRED from the base's form.
The form needs DEFAULT visibility: X86Subtarget::ClassifyGlobalReference (:89) gives the GOT form to nothing else on ELF. clang gives a declaration default visibility under -fvisibility=protected; `drop()` keeps the definition's, which would be `protected` and one `lea`. So the copy becomes what a unit that only declares the class would hold.

**The rule.** tools/game_module.py step 3a, "the library's copies": a linkonce_odr or weak_odr definition of a unit whose exact symbol the base holds in the libraries' part is a declaration in the module:
- a function whose row, or name in config/functions.base.txt, is below 0x1a3e00 (a D2 by its D1's);
- a vtable of config/vtables*.base.txt, proven as the gate proves it, in a `lib` range of config/modules.base.txt.
A name that only its FUN_ part places is left alone: an override carries its base virtual's name (`FunctionSlot00ea8520::FUN_00047d60` is at 0x13cc850).

**The means.** In the stage 1 bitcode of a unit that holds one, through text (llvm-dis and llvm-as of the release, use-list order kept): `linkonce_odr protected` becomes `available_externally`, the comdat goes, nothing else. The text read back must be the text written, or the build stops. The `opt` run of step 3a then drops bodies and initialisers (`-elim-avail-extern`, lib/Transforms/IPO/ElimAvailExtern.cpp).
Refused by reading:
- `llvm-extract -delete`: it makes every local definition of the module external and hidden and every linkonce weak (ExtractGV.cpp, makeVisible), and strips dead prototypes and debug info.
- `llvm-link -override` with a declaration: the result keeps the stricter visibility (LinkModules.cpp:1069).

**Measured.** the whole module (round 2022X; `x1992/w/arms18.sh`, done 12:11:55), on mir18: 378593316 with patches_src16/01 to 05 and tree s's 54; the installed pair db9d4a86 / fcb07930 in both arms, the control by the gate's own tools.

| | control | rule |
|---|---|---|
| game rows checked, targets included (`n18/eqh18.py`) | 12,934 | 12,934 |
| not equal | 1: FUN_013cc8a0 | 0 |

- Rows lost: 0. The one row that differs: FUN_013cc8a0, 77 bytes to 81, equal; with the gate's relocation step (`n18/rel18.py`) its resolved bytes are the base's, and so are its unit's other two rows, FUN_013cc850 (25) and FUN_013cc870 (12).
- Definitions the rule touched (the log's LIBRARY lines), all in leaf_013cc850.cpp: `_ZTV6hkSlot` 0x1698ee0, `_ZN6hkSlotD1Ev` 0x47cb0, `_ZN6hkSlotD0Ev` 0x47cc0.
- The linked IR before the pipeline (`n18/irdis.sh`): those three entries differ, nothing else, and the order of the names is the same.
- Machine code (`n22/names22.py`): 16,666 functions common; TWO change: FUN_013cc8a0 and `_ZN20FunctionSlot00ea8520D1Ev`, 11 bytes to 15. The second is no row and no function of the base.
- src/libs and src/sce are not in the module and were not rebuilt.

**What is not excluded.**
- That hkSlot's vtable had default visibility in the original's headers and its linkage was left alone by the link: the same bytes at these sites.
- The functions' half of the rule rests on the mechanism and not on a site: no base code from 0x1afa60 is known that would have inlined, or not, a library copy at the link.
- FunctionSlot00ea8520's complete destructor. The base's vtable (0x16d3520) holds 0x47cb0, hkSlot's own D1, in that slot; our module makes a body for it (11 bytes before the rule, 15 with it). The rule neither causes nor cures it, and no check stands on it: open.
- Other odr objects (a static inside an inline library function, its guard) are not covered: none is known.
- A library vtable the tables do not name is still made local. The gate would refuse the row, not pass it.

**Trigger to revisit.** A game function that folds a library vtable's 0x10, or one that holds in line, from the link stage, a library function's body.

## D164. A spilled vector's lane is read from its slot by vinsertps: insertfold-01, a forward port from upstream r252074, narrowed (2026-12-23)

**The question.** FUN_013d9730 (round 2252S) is equal but for two sites: the base has `vinsertps xmm1, xmm1, dword [rbp-0xb0], 0x10` (0x13d992e, 0x13d9938), the slot stored whole at 0x13d98f2; this build reloads the vector and inserts from the register.

**The mechanism.** The spiller asks the target to fold a reload into its reader. LLVM 3.7.1 has INSERTPSrr in no fold table (lib/Target/X86/X86InstrInfo.cpp, no occurrence). Public r252074 (2015-11-04, review D13988, https://lists.llvm.org/pipermail/llvm-commits/Week-of-Mon-20151102/310210.html) adds foldMemoryOperandCustom; 4.0.0 has it at X86InstrInfo.cpp:6945 (read in llvm-4.0.0.src.tar.xz). Its conditions: operand 2 alone, slot size at most 16, alignment 4 or more; the address moves on by 4 * the source lane, the immediate keeps the destination lane and the zero mask. 3.7.1's source does not have it and 4.0.0's does; that 3.8 is the first release with it is INFERRED from the date, the 3.8 source was not read.

**What the base shows (`x1992/n22/insw2.py`: 0x1a3a70 to 0x14b0000, a reload at any distance back in its block, its other readers followed through all successors).**

| | sites | functions | rows |
|---|---|---|---|
| folded, the slot touched by whole vector accesses and the folds alone | 89 | 32 | 0 |
| apart, the register read again before the insert | 262 | 31 | FUN_01142240 |
| apart, read again after it | 137 | 29 | FUN_01142240 |
| apart, the register is both operands of the insert | 51 | 15 | 0 |
| **apart and read once** | **1** | 1 | 0 |
| whole loads from ordinary memory feeding an insert | 0 | | |

The 89 are lane 0 at 87 sites and lanes 1 and 2 at one each: 0x5167aa and 0x5167b5 (FUN_00516610), which read [rbp-0x5c] and [rbp-0x58] of the slot stored whole at 0x5166bd (`x1992/n24/recon24.py`; insw2.py compared the displacement as text and missed them). Bits 7:6 of the immediate are 0 at every one.

Tree s counted 114 folded in 46 functions (`r2252/insfold.py`), and 214 apart within four instructions, none read once. Reconciled (`x1992/n24/recon24b.py`): 114 = 87 + 27, none in the 87 alone. Each of the 27 slots has another access: a scalar read of its lane 0 (vmulss, vaddss), a qword, a ymmword or a lea. Those slots are shared or are named locals; the 27 are not shown to be spills, and not shown not to be.

**The release's own combine, and why the 89 are not its work.** 3.7.1 folds a LOAD NODE into the insert at selection: PerformINSERTPSCombine (lib/Target/X86/X86ISelLowering.cpp:24957-24983) narrows a whole v4f32 load with one use to the f32 at 4 * (imm >> 6). It needs a load in the IR; a spill's reload is made by the allocator, after it. A slot stored whole and read by inserts alone is not a local the IR still holds (SROA promotes it: INFERRED, not compiled). The combine leaves bits 7:6 as they were, the custom fold clears them (4.0.0 X86InstrInfo.cpp:6945 on): at 0x5167aa and 0x5167b5 the address has moved on and the bits are clear, the custom fold's form. The combine stays as it is: upstream's removal of it is not taken, and no site asks for it.

**For.** No fold table of 3.7.1 can make the 87. "Both operands" (51) fits: the spiller then offers two operands, which both releases refuse.

**Against, or not explained.** 0xd0c0d0 (FUN_00d0b820): the slot [rbp-0xc0] is written whole at 0xd0ba95 and 0xd0bb1b and read once, at 0xd0c073, 21 instructions ahead of its only reader, the insert at 0xd0c0d0; its neighbour 0xd0c0d6 has a dword operand. By hand, 4.0.0's conditions all HOLD there: operand 2, slot stored whole (16 bytes, aligned), source lane 0. The fold would take it if the spiller offered it. The earlier reading here, "a split range's copy, so no fold reaches it", is WITHDRAWN as it stood: a copy into a range with one reader in one block is a snippet, spilled with its source and offered the fold (3.7.1 InlineSpiller.cpp:226, 268). What can be said: the same straight run holds a control. 0xd0c05b reloads [rbp-0xd0] whole into xmm4, whose one reader is 0xd0c087 `vunpcklps xmm3, xmm3, xmm4`, and 3.7.1's own table folds that (X86InstrInfo.cpp:1412, no alignment asked); it is apart too. So what keeps these reloads apart is not a condition of the insert's. The cause is NOT FOUND, and whether the patched compiler leaves 0xd0c0d0 apart is not shown.
The 399 with another reader: 4.0.0's conditions do NOT by themselves leave them apart. They look at one instruction; a register spilled over several readers would be folded into each insert. That a reload is shared is the splitter's doing. So the census does not contradict the fold, and does not prove it at those sites.

**The decision.** insertfold-01 on the game line: the spiller's fold only (the frame-index overload of X86InstrInfo::foldMemoryOperandImpl), operand 2 of (V)INSERTPSrr, a slot of 16 bytes, alignment 4 or more.

**What is not excluded.** A DAG-stage narrowing of the load (3.7.1 has one for loads in the IR; a spill does not exist there yet). Upstream's wider placement (the peephole's load fold): no site either way. A slot narrower than 16 bytes or a source lane of 3 (lanes 0, 1 and 2 have sites).

**Measured (rounds 2026X and 2028X; the text of 378593316 with patches_src16/01 to 05 and tree s's 54; control = the installed pair db9d4a86 / fcb07930 by the gate's own tools/game_module.py; candidate = the same 37 patches of 5e9fe8d4f with insertfold-01 on top, `x1992/inst26`, clang 545679aa723a06d5, opt 8bd0c2b65280018c, by the same line).**

| | control | insertfold-01 |
|---|---|---|
| game rows checked, targets included (`n18/eqh18.py`) | 12,934 | 12,934 |
| not equal | 1: FUN_013cc8a0 (D163's rule is in neither arm) | the same 1 |
| functions compared (`n18/cmph18.py`) | 16,668 | 10 changed, every one a draft; none in one module alone |
| src/sce, the 64 units of the mirror | | 64 of 64 objects byte-identical |

Rows lost: 0. Rows gained in the module: 0 (FUN_013d9730 is not in it, below).

The ten (`n28/am28.py`, `n28/mask28.py`). "Folded" and "apart" count the vinsertps that read a frame slot themselves and those whose register was reloaded whole just before. "Aligned" is with registers and slots exact, "masked" without them.

| function | bytes: base, before, after | folded: base, before, after | apart: base, before, after | aligned | masked |
|---|---|---|---|---|---|
| FUN_0102ff00, FUN_01165d40, FUN_011b1830, FUN_012805f0, FUN_012cf740 | 1472, 1452, 1444 | 2, 0, 2 | 0, 2, 0 | 152 to 151 of 296 | 252 to 252 |
| FUN_010c38d0, FUN_0113e970 | 1472, 1439, 1431 | 2, 0, 2 | 0, 2, 0 | 154 to 153 of 296 | 253 to 253 |
| FUN_013f3850 | 760, 763, 751 | 3, 0, 3 | 0, 3, 0 | 65 to 70 of 166 | 125 to 130 |
| FUN_01436470 | 1364, 1363, 1339 | 6, 0, 6 | 2, 8, 2 | 87 to 93 of 249 | 132 to 138 |
| FUN_01445ff0 | 1364, 1382, 1358 | 6, 0, 6 | 2, 8, 2 | 151 to 157 of 249 | 202 to 208 |

- By SIZE nine of the ten move away from the base (FUN_01445ff0 goes from 18 over to 6 under). By FORM all ten reach the base's: the same number of inserts from the slot, and the two that stay apart in FUN_01436470 and FUN_01445ff0 are apart in the base too. The drafts are short of instructions for other reasons (290 to 292 of 296 in the seven twins); FUN_01436470's 1,363 bytes of 1,364 were an accident of two errors, not a near match (87 of 249 aligned).
- Over all 47 drafts of the module with an insert in the base or in either build: folded sites 31 in the base, 1 before, 30 after. No draft folds more than the base. One folds fewer: FUN_00338b10 (1 in the base, 0; the draft is 1,116 bytes of 926).
- FUN_013d9730 (tree s's patch 56, its unit alone, tools/compile_cpp.sh): 620 bytes and 106 of 131 instructions with the installed pair; 612 bytes and 131 of 131 with the candidate, no bad target. Outside its relocation fields 0 bytes differ. The gate's relocation step on that lone object resolves all but six fields: they name VECTOR_ZERO and VECTOR_ONE, header statics that are zero in an object of their own. The base's operands there name 0x5acec60 and 0x5aceca0, the rows config/header_statics.base.txt has for func_00f84b30.cpp (`n28/rel18` and `n28/rel28b.py`).
- FUN_01142240 (a row whose reloads are read again) stays equal: the splitter's shared reload is not broken up.

**Not measured.**
- FUN_013d9730 INSIDE the module: the mirror does not hold patch 56. The landing's gate is the first run that shows it.
- The 12 game rows of origin/main (ac1a2b9c2) newer than the mirror: none holds a vinsertps in the base (`n28/new28.py`), so the fold has nothing to act on there. D163's rule and this patch have not run together; the one works on the units' bitcode and the other in the register allocator.
- src/libs: built by other compilers (3.3 and 3.4), not touched.
- 0xd0c0d0: FUN_00d0b820 is not written.

**Trigger to revisit.** A function whose base reloads a spilled vector whole for one insert that alone reads it, in a text equal but for that (0xd0c0d0 is the one candidate known); an insert that reads lane 3 of a slot, or a slot narrower than 16 bytes.

## D165. The scheduler's register limit is the file's first function's: the tiling kernels share a file with the format readers ahead of them (2026-12-23)

**The question.** FUN_001a82f0 and FUN_001a9e10 (src/sce/) differed from the base by the place of one product, 24 * pitch. The scheduler takes it where the base has it only if the register pressure is above the limit at that pick; ours stood exactly at the limit (15 values, 30 units of 30: `x1992/n40/press.py`, 39 picks, 0 disagreements with the log). The base's bytes hold no further value there (`n40/live.py`).

**The mechanism (LLVM 3.7.1, as released).** `RegisterClassInfo::getRegPressureSetLimit` computes a set's limit once and keeps it (RegisterClassInfo.h:134-138). `runOnMachineFunction` empties that cache only for a new TargetRegisterInfo (RegisterClassInfo.cpp:40-47), not when the reserved registers change (:64-73). The object belongs to the scheduler's pass and lives for the module (MachineScheduler.cpp:92, 333). So every function of a file is scheduled with the limit of the first one that tracks pressure: 28 for GR64 if that one keeps a frame pointer (X86RegisterInfo.cpp:358-363), else 30.

**The base.** The four functions directly ahead of the kernels (0x1a7180, 0x1a71f0, 0x1a72f0, 0x1a7360) keep a frame pointer; the kernels, 0x1a7410 to 0x1aa350, are leaves without one (`n40/fp.txt`). They stood in a file of their own here, and the kernels' file began with a leaf.

**The decision.** The four functions stand at the head of the kernels' file, in the base's address order. No statement, flag or compiler change.

**Measured (origin/main 00bc5340, clang 545679aa723a06d5, tools/compile_cpp.sh in the mirror; then tools/quick_diff.sh on the landed tree: both equal; the gate holds their rows).**

| file | GR64 limit printed (debug llc, 14 regions) | FUN_001a82f0 | FUN_001a9e10 | the file's other functions |
|---|---|---|---|---|
| kernels first | 30 | 1,263 B of 1,247 | 187 of 198 | equal but FUN_001a9ad0 |
| format readers first | 28 | 186 of 186 | 198 of 198 | unchanged; the four equal |

**The file, read later (round 2046X, D44's map).** The unwind entries put the four format readers and the kernels in two objects: 0x1a7060 to 0x1a7360 share one CIE, and the kernels, 0x1a7410 to 0x1aa350, share the next with 0x1aaad0 to 0x1af4a0, whose entries stand ahead of theirs. The first function there that tracks pressure is FUN_001aaaf0, which keeps a frame pointer: the limit is 28 for that reason and not for the readers'. So the join above is withdrawn: the readers stand in leaf_001a72a0.cpp with the rest of their object, the kernels at the end of leaf_001aaaf0.cpp, which begins at 0x1aaad0. Measured: 40 of 40 and 10 of 10 functions equal, FUN_001a82f0, FUN_001a9e10 and FUN_001a9ad0 among them. **What is not excluded.** The limit was not printed for the new file; 28 is read from the equal kernels. An object can hold several source files (D44's addendum).
**What follows, not measured.** A unit compiled alone and the same unit in the game module can be scheduled with different limits (28 or 30). A function that is equal in one and one pick away in the other should be tried in both before its text is changed.

## D166. src/sce/ compiles with the inliner at 175, as the game's link does (D85): two callees of cost 210 are calls in their own object (2026-12-23)

**The question.** FUN_001a6c50 calls FUN_001a6b50 and FUN_001a6d80 calls FUN_001a6a60 (0x1a6c94, 0x1a6dec). The four functions share one CIE, so they came from one object (D44), and in one file our compiler takes both callees in line: cost 210 of the stock 225 (round 2044X, both rows lost, 292 B of 86 and 356 B of 134). What does the base's object say of the threshold?

**Not the call sites.** Neither call passes a constant (0x1a6c64 to 0x1a6c94, 0x1a6da4 to 0x1a6dec), so no argument lowers the cost at ours that could not at theirs. The callees are equal rows.

**What the base shows (n46/calls.py: every direct call or jump between functions of one of the six objects; n46/costs.py: the inliner's own remarks).** In the object of 0x1aaad0, whose 40 written functions are all equal as one file, the dearest callee in line costs 155 (FUN_001aaaf0 in FUN_001aed80, FUN_001af110 and FUN_001af4a0) and the cheapest that is called costs 240 (the same function in FUN_001aaae0). FUN_001adf20 and FUN_001ae0b0, called, cost 580 and 565. With the two callees at 210, called, the threshold lies in (155, 210]. LLVM inlines when cost < threshold. 225 is outside. D85 read (130, 175] for the game's link stage; 175 is in both windows. -Os (75) is excluded by the callees at 155.

**The option.** `-mllvm -inline-threshold=175` on the src/sce/ line of config/flags.base.txt: the released pass's own option (lib/Transforms/IPO/Inliner.cpp), for the whole prefix.

**Measured (origin/main 4d704db03 with patches_src42/01, 44/01 and 46/01; installed clang 545679aa723a06d5; the prefix's flags in a scratch mirror; then tools/quick_diff.sh on the landed tree with the option: FUN_001a6c50, FUN_001a6d80 and their callees equal in one file; the gate holds the prefix's rows).**

| arm | units | functions compared | equal | rows lost | functions whose bytes change |
|---|---|---|---|---|---|
| stock 225 | 57 | 122 | 109 | 0 | |
| 175 | 57 | 122 | 109 | 0 | 0 |
| 175, the two callers in their callees' file | 1 | 7 | 7 | 0 | the two are lost at 225 |

FUN_001af750 (a destructor's symbol, not in the comparison by name): its object is the same in both arms.

**What is not excluded.** The upper edge rests on two callees that are twins, both at 210. Three more instructions in each at the time of the inliner, which leave no byte, would explain them at 225; none is known. Any value from 156 to 210 gives the same objects; 175 is chosen because D85 has it, not because these objects select it. That one compiler driver set both is an inference.

## D167. src/game/sndx/ compiles without -fno-strict-aliasing: three functions keep a value over a store through another struct's member (2026-12-23)

**The question.** The sound runtime's line took `-fno-strict-aliasing` from the game line (D3: a reload after a store through another type, 0x12120 and 0x79a5d0, neither in the runtime). Under it FUN_00ec3870 stood at 932 B of 905, FUN_00ec6590 and FUN_00eddac0 unequal, each at places where the base KEEPS a member's value in a register over a store to a member of another struct and reads it again only behind a call: 0xec3a03 to 0xec3a3a and 0xec3aa0; 0xec6657 (a u8 member kept over a u32 member's store), 0xec67b6, 0xec68c6, 0xec69d6; 0xeddc15 and 0xeddcd4. Which line built the runtime?

**Why no source text answers it under the flag.** With the flag every store may change every load, so the compiler reloads behind each store. A local that holds the value keeps it over the stores, but it also keeps it over the call, and the base reads the member again there. One text gives both only when the compiler itself knows the store cannot reach the member, which is what type-based aliasing says of members of two unrelated structs (llvm-3.7.1 lib/Analysis/TypeBasedAliasAnalysis.cpp:395; the struct-path tags from clang lib/CodeGen/CGExpr.cpp:2726-2785).

**The measurement (tree s, rounds 2282S and 2284S; s2284/r2284/main_patch/probe_sndx_aliasing_3.md; every unit of src/game/sndx/ and every unit outside it that reaches a changed header, 996 functions compared).**

| arm | texts | equal | of the 176 rows lost | FUN_00ec3870 | FUN_00ec6590 | FUN_00eddac0 |
|---|---|---|---|---|---|---|
| flag on (control) | main | 990 of 993 | 0 | 932 B | unequal | unequal |
| flag off | the landing's | 993 of 996 | 0 | EQUAL | EQUAL | EQUAL |
| flag on (mirror) | the landing's, less FUN_00eddac0's getter order | 990 of 996 | 0 | 948 B | 414 of 429 | 1,263 B of 1,254 |

The relocation step on the flag-off object is identical for the three new rows.

**The reloads the base does have, each by a rule of the language and not by the flag.** 0xefc5b7: the store ahead is a union's pointer member and the member read is a pointer (it is also passed on as one). 0xf0df24, 0xf0df2a, 0xf0df68: four floats copied one at a time (an array's elements; inferred, no lane is indexed by a variable). 0xf058f7: the lock word at +0x17dc, volatile. 0xf0d41a and 0xf0ad0e: the free lists' count at +0x14, volatile: it is written under the lock and FUN_00ebbba0 reads it with no lock (0xebce2b, 0xebce0e).

**Decision.** `-fno-strict-aliasing` leaves the `src/game/sndx/` line of `config/flags.base.txt`. The game line and the library line keep it (D3's evidence is theirs). The runtime is a C library of its own files (sndx_buss_fx.c to sndx_xfader.c by its assert strings, one directory), already a line of its own for `-ffast-math`.

**What is not excluded.** One reload in an unmatched function stands against: 0xf0c263 in FUN_00f0bff0, a u8 member read again behind a u32 store. It comes without the flag if the track's two bytes are an array; no access witnessing that is found yet. Two kept values first read as proof (0xecc28e, 0xf02c44) are globals local to the linked module and are kept either way (D102); they are not part of the case. The split of the runtime in two by address, the supervisor's first hypothesis, is refuted: sites of both kinds lie in one function (FUN_00f02670).

**Trigger to revisit.** A function of the runtime that matches only with the flag.

**Addendum (2026-12-23): the reload at 0xf0c263 comes without the flag.** FUN_00f0bff0 is EQUAL (1,142 B, 281 of 281; relocation step identical) with `-fno-strict-aliasing` off (tree s, round 2290S). The reload is not an aliasing effect: the search loop of the other formats holds a track's channels as the 8-bit value they are (`const u8 count`), its two range tests stay two branches, and the total that starts from the found track (0xf0c263 on) reads that track again.
The track's two bytes stay two u8 members; no array is needed. So the one site named under "What is not excluded" no longer stands against the decision.

## D168. slerp() carries the developers' force-inline mark: its body of plain floats stands in line at every site, above the file stage's limit (2026-12-23)

**The question.** FUN_0136b280 and FUN_013e4e30 hold the rotation blend `slerp<T,U>()` (tlg_game_vector.h) in line with its operands read as four floats each: beside a unit rotation's two words the dot product has `from` first in z and w and `to` first in x and y (0x60f968 to 0x60f983), and the arc reads `from` again lane by lane from four kept addresses (0xf401b5 to 0xf40211). Written so, the body costs the file stage's inliner 495 to 555 against 325 (the remarks, tree d round 2328D), and every unit with a second use keeps it a call: 17 established rows are lost (the 16 two-slot blends and FUN_013df3c0, round 2326D). Main's body of whole-vector reads passes at 560 against 568 by the vector bonus alone. What did the developers write?

**Excluded by the base's bytes.**
- Whole-vector reads: the arc's four lane loads (0xf401b5 to 0xf40211), and the dot's order above.
- The lanes read through the vector type (an element extracted from a whole load, which would keep the bonus): one load gives its four lanes one rank in Reassociate, and no order of three loads gives x and y one way and z and w the other; DAGCombiner narrows an extract only of a load with one use (DAGCombiner.cpp:11763) and InstCombine has no such case (InstCombineVectorOps.cpp:132-277) (round 2330D).
- One unmarked instance called where it is too dear: the only called function with this body, FUN_00f6ee70 (14 calls from eight functions), is another file's function reached by its own name: it reads that file's VECTOR_W (0x5ace8f0) while FUN_00fac240 and FUN_0123ed80 hold the body in line four times each, with their own file's constant, beside four calls of it (round 2332D).
- A unit-stage rule that takes this cost: slerp() is the only callee of the vector, matrix and quaternion headers the file stage refuses; of 222 callees it refuses over 201 units, 162 stay calls in the base as in ours (128 from equal rows) and 58 have one site (D117).

**What the base shows.** The body in line at every site read (349 by the scan for its arc, 276 with the 0.95 compare in the window), in files with up to 18 sites (nine functions about 0x5ad7990).

**The measurement (round 2332D; 201 units, every unit that names slerp() among them).** With the mark: 827 of 834 against the control's 825 of 833: no row lost, FUN_0136b280 (131 of 131) and FUN_013e4e30 (214 of 214) equal; the relocation step identical for all 302 functions of the 20 units that call slerp(); the front-end sieve over 10,260 including units changes functions in those 20 alone. FUN_0144f1b0, an open draft, goes from 226 to 289 of 295 instructions aligned, its arc and blend without a differing instruction.

**Decision.** `FORCEINLINE` (`inline __attribute__((always_inline))`, a derived name) is defined in tlg_types.h beside D106's `NOINLINE` and stands on slerp() alone; `tools/dev_native_allow.txt` allows that one line. D117 refused the attribute for the type registrars because a narrower rule of the compiler gave the same bytes with no source mark; here no rule of the compiler and no body without a mark gives the base, and a force-inline mark on a math helper is ordinary text for an engine's developers, as D106 found their never-inline mark. No other function takes the mark without a decision of its own.

**What is not excluded.** A macro holding the body's text: no byte tells it from an inline function taken at every site. A cheaper body of plain floats: the nearest found costs 335 against 325 (tree c, not re-measured on this text). That the mark stood on every helper of those headers: no other helper is over the limit, so it would show on slerp() alone.

**Trigger to revisit.** A site in the base where a function with slerp()'s body is called from a unit whose text gives it the inline template; or a body under the limit that reads the lanes as the base does.

## D169. An empty Name member is written `Name::intern("")` where the constructor's stores are counted and show it (2026-12-23)

**Question.** Several registered classes' constructors came out shorter than the base by exactly the stores of their Name members when those members were left to their default. May the member's initialiser be written as the interning call on an empty string?

**Evidence.** `Object016a8650`'s constructor (src/game/unknown/leaf_0032ed50.cpp, row `_ZN14Object016a8650C1ERK4Name`): with its two Name members initialised by `Name::intern("")` the function is equal in the whole module (the gate of commit 93917e10b). `Object016a7978`'s constructor (FUN_0022f260, a draft): the base's run of parameter stores opens a 16-store window at +0x5e8 (0x22f425) and the next at +0x628 (0x22f49f), so sixteen counted stores stand ahead of it; the text without the three names gave twelve (round 2196B), and the three names at +0x24, +0x28, +0x2c with the int at +0x30 are the missing four (round 2378B: no difference left at those cuts). A third constructor written the same way (`Object016a8830`) was refused by the gate for another cause (its header edit changed what the module inlines) and is not evidence either way.

**Decision.** Where a constructor is short of the base by exactly its Name members' stores, and the base's stores are counted and cited in the comment, the member is initialised with `Name::intern("")`. A developer who wants a name to start as the empty name writes that call; it emits the store the base has. It is not a general spelling: a Name member whose store the base does not show keeps its default.

**What is not excluded.** A named constant for the empty name (a static `Name` or a getter) that the link folds to the same store: no byte found tells it from the call. If one is found in the base (a data object holding the empty name's index read by many units), the members take it.

**Trigger to revisit.** A constructor where the count fits but the store's place or its value differs from what the call gives; or the constant above.

## D171. In the libraries a single-use load the base does not fold into its compare shows a named value: the local is written (2026-12-23)

**Question.** FUN_00196720 (src/libs/unknown/func_00195ee0.cpp) stood one instruction from the base: the base loads the chosen extent into `eax` (0x1969bd) and compares the register (0x1969c1); ours compared the member in memory. `eax` is overwritten on both ways (0x1969ca, 0x196ee9) before any read, so the value has no second use. MATCH.md and the worker rules refuse a local that only carries a value with no witness in the base. May the value be a named local here?

**Evidence (round 2160X, the gate's LLVM 3.3 and the libraries' flags, which carry `-g`).**
- Our optimised IR has the load directly before its compare, one use, 32 bits, not volatile, nothing between: foldable on every count.
- One `llvm.dbg.value` on that load, added in a scratch copy of the IR and nothing else changed, gives the function equal to the base (788 instructions, 3,822 bytes). The same IR without the line gives ours. The two objects differ in this function only.
- LLVM 3.3 `lib/CodeGen/PeepholeOptimizer.cpp:431` asks `hasOneUse`, which counts debug uses, and lines 517 to 520 drop the load-fold candidate at a debug value.
- The front end makes a debug value only for a named variable or an inlined function's parameter.
- As source (round 2162X): `const u32 longest = extent[axis];` then `if (longest >= 2)` gives FUN_00196720 equal, 788 of 788, with the file's other rows equal. The same witness at 0x13dc30 took the draft FUN_0013db00 from 199 to 234 of 243.

**Decision.** In `src/libs/`, where the base holds a load into a register directly followed by a compare or test of that register, and the register is dead after it, the value is written as a named local (or as the parameter of the inline function the site shows). The line's comment cites the base's address. The name is derived and marked so.

**Limits, measured.**
- Any debug value after the load drops the fold: the site shows that a named value stood there, not which name or which variable.
- Byte loads are not covered: of three rowed sites sampled, FUN_00072dc0 (0x72de5) is equal with nothing named. A byte-load site is not a witness until that is read.
- The game region compiles with another compiler and without this path measured: the decision does not reach `src/game/`.
- A free of the thread stack whose size is in a register and whose buffer's pointer lives in the frame gives the loaded form from the header's text as it stands (round 2166X, a scratch unit with the gate's compile script): the sites 0x140856, 0x1408a5, 0x1645dc and 0x6aaac are not witnesses. A free with a constant size compares in memory from that text, also behind a loop and behind an early return, so the seven constant-size sites that load first stay witnesses.
- Census (n162/unfolded_loads.md of the study's scratch): 35 such sites with a constant or self test in unwritten library functions, 8 in rows, none in drafts; with another register 5, 10 and 3.

**What is not excluded.** An inline function whose parameter carries the debug value: no byte tells it from a local.

**Trigger to revisit.** A rowed library function with a 32-bit or 64-bit site of this shape and no named value in its source; or a named value in a row where the base folds the load.

## D172. The capture analysis's use limit stays at 20: raising it to 24 makes one parked function equal and breaks ten rows (2026-12-24)

**Question.** FUN_00334c40 stops being equal when tree c's held text of FUN_0029e940 and its lists is laid (rounds 2414C to 2430C): a local in FUN_0134c2c0 has 21 uses in our bitcode where the base's code shows 19, and LLVM 3.7.1 treats a pointer as captured past 20 uses (`lib/Analysis/CaptureTracking.cpp:262`, `static int const Threshold = 20;`). The same limit decides the five three-field registrations of FUN_001bd010 (round 2394E: the base's pattern needs 21 uses). Was the developers' compiler built with a higher limit?

**Measurement.** A measuring compiler was built on the build host in a folder of its own (the gate's compiler untouched): the game line's sources and patches with the one constant raised to 24. The whole gate was run against it over main at f4c4e2632 with the held patches 112 to 117 laid (one call renamed to main's `resize()`).

**Result.**
- FUN_00334c40: equal.
- Ten established rows differ, none of them near the held text: FUN_00490100, FUN_0050cb90, FUN_007da900, FUN_00824120, FUN_00b7d280, FUN_00bdc120, FUN_00bf9780, FUN_00cab230, FUN_00ccdee0, FUN_00cd1910. Each loses its function-static name table's guard form. 16,052 rows stay equal.
- Five further rows report a missing symbol; those follow from the held patches' renames with no config laid, and say nothing about the compiler.

**Decision.** The limit is not changed. The condition set before the run was that every row stay equal; ten do not. The limit of 20 is a fact of the developers' compiler as far as the rows show, and the two open functions are answered in their source: a text whose use count falls on the base's side of 20.

**Trigger to revisit.** None for the constant. A source form for FUN_0134c2c0's callers that gives 19 uses; for FUN_001bd010, the registration helpers' place of definition with the array's destructor in line.

## D173. D42's unswitch line is studied over the whole gate and not adopted: one row needs budget spent ahead of it that our text does not spend (2026-12-24)

**Question.** D42 records that the library compiler unswitches loops at -O2 under LoopUnswitch's budget. Four library functions (0x14ce0, 0x17ff90, 0xab150, 0xab4f0) are equal only with D42's one-line unswitch change. Does the line hold over every row?

**Measurement.** A release build of LLVM 3.3 with the one line was made on the build host in a folder of its own (the gate's compiler untouched), and the whole gate was run against it over main.

**Result.**
- 16,074 of 16,075 rows equal.
- One row breaks: FUN_001985d0 (`src/libs/unknown/func_00195ee0.cpp`), 889 bytes for the base's 597: a loop is unswitched that the base does not unswitch.
- The line makes 0x14ce0, 0x17ff90, 0xab150 and 0xab4f0 equal. It does not make 0x605b0, 0x72c10, 0x92040 or 0x183c0 equal.

**Mechanism, read in the source** (`lib/Transforms/Scalar/LoopUnswitch.cpp`, LLVM 3.3): the threshold is 100 (:66); a loop's size is the lesser of its instructions and five times its blocks (:250); the budget is set only in the cache's constructor (:98-101); the cache is a member of the pass (:133) and is not reset per function, so the budget carries over a unit's functions; each loop debits it (:250-252), a forgotten loop gives its size back (:284) and each unswitch lowers the quota (:316).

**What makes the row equal.** With `-loop-unswitch-threshold=69` FUN_001985d0 and the unit's ten other rows are equal. A scratch function with a cheap unswitchable loop placed ahead of the row has the same effect. So the developers' unit spent 31 of the budget ahead of this function. Our texts spend 0 of it, and no bytes of the base show the spender. Inferred, not measured: an inline function, or a function the linker dropped, in the developers' unit.

**Decision.** Not adopted. The condition is that every row stay equal; one does not. The line is not wrong by the four functions it explains, so the question is parked on evidence, not closed: the four functions stay drafts with their notes.

**Trigger to revisit.** A function of the base that belongs ahead of FUN_001985d0 in its unit and holds an unswitchable loop of that size (found by the unit's neighbours in address order, or by an inline function the unit's other rows call); then the gate is run again with the line.

## D174. In the libraries a callee the base holds in line above the inliner's limits carries the developers' mark: `inline` between 225 and 325, the force-inline mark at 325 and over (2026-12-24)

**The question.** Eight functions of the collision query layer (0x53000, 0x533c0, 0x54750, 0x57e10, 0x581c0, 0x58920, 0x58d00, 0x594a0) hold the dispatcher's two dispatches in line, the same code the rowed members FUN_00070ae0 and FUN_00070d20 hold behind their store of the dispatcher into the context (0x70d68). The library compiler prices each dispatch at 325 at all 14 calls and leaves it a call. A ninth, 0x10fc90, holds the mesh tree's next-key walk in line three times (0x10fcd4, 0x10fe1e, 0x10feef) at a price of 255. What did the developers write?

**The compiler's rule (LLVM 3.3, read and cited by tree x, rounds 2244X to 2250X).** The inliner's limit is 225, and 325 for a callee that carries the inline hint (Inliner.cpp 50, 249 to 255); a callee goes in line only when its cost is under the limit (InlineCost.cpp 1132). So 255 goes in line with the hint and not without it, and 325 goes in line with neither.

**The price by term (round 2246X, the assertions build's own figure, 325; the table sums to it).** Eleven arguments -55, two allocas 10, the filter's read, test and branch 15, a split edge's branch 5, the question 185, the tail 165. No argument is constant at any call. Every load, store, clear, compare and call of our body stands in the base's bodies (0x531be to 0x5338d, 0x57fb3 to 0x58186); the base reads the field GVN splits the edge for at both places (0x70e0c, 0x70ea6), so reading it once is refuted.

**Source forms excluded by measurement.** The keyword on the two rowed members: both dispatches stay calls (2244X, run i1). The dispatch without the context's store: a call (j1), priced 325 (i2). No text of the body found under 325 (2246X).

**The measurement (round 2250X; the gate's compiler and command, no threshold option).** With the force-inline mark on the two dispatches: FUN_00053000 (958 B), FUN_00057e10 (932 B), FUN_000581c0 (868 B) and FUN_000533c0 (900 B) equal; FUN_00070ae0 (561 B) and FUN_00070d20 (557 B) stay equal. The header compared old against new over all 2,217 library units that reach it, every generated table made first: 2,213 the same, the four that differ are the four new rows' units and one draft's, and none holds an established row. The gate of the landing that carries this decision is the proof over the game's 946 includers. Rounds 2252X to 2256X then wrote fourteen more of the layer's functions with the dispatch in line, all equal (FUN_00058920, FUN_00058d00, FUN_00054750, FUN_000594a0, FUN_00058530, FUN_000590e0, FUN_00053750, FUN_00053b60, FUN_00053f60, FUN_00054370, FUN_00054b10, FUN_00054f90, FUN_00059830, FUN_00059c80): eighteen witnesses in all. For the next-key walk: 255 measured (run n1), in line three times with the keyword (n2); no equal witness yet, its function is a draft.

**Decision.** (I) In the libraries, a function the base holds in line at a measured cost over 225 and under 325 is written with `inline`, the cost and the base's in-line sites cited in its comment; at 225 or under no keyword is written. (II) `FORCEINLINE` (tlg_types.h, D168) stands on `hknpCollisionQueryDispatcher`'s two dispatches (derived names) beside slerp(); `tools/dev_native_allow.txt` allows the line. Neither is a mark chosen for a price: the base's bytes show the function in line, and the compiler's rule leaves the mark as the only text that puts it there. A vendor library's force-inline and inline marks on its query helpers are ordinary text for its developers. No other function takes the force-inline mark without a decision of its own; a function under (I) needs its cost measured, not estimated.

**What is not excluded.** A cheaper body of the dispatch: one term of the 325, the 5 for the branch of the edge GVN splits, has no instruction in the base; a body without that split would cost 320 and go in line with the plain keyword. None was found and none was compiled. The two functions that read a key back from memory (0x54750, 0x594a0) came equal in round 2254X by one count that fits all ten functions read: the key path's default constructor (witnesses 0x17362d, 0x1736bc, 0x16a0c6, 0x16a0d0; that it runs in these copies is inferred, its two stores are dead there), the info's copy by member assignment, and the dispatches taking the typed query and collectors; the typed-collector casts of round 2250X were withdrawn for it. That model adds instructions to the dispatch's callers, not to its body. The 325 was measured in rounds 2244X and 2246X and not again on the final header. The reverse cases, functions this compiler takes in line and the base calls (0x175160 at 230 against 225, 0x4b80, 0x29f00), are not explained by this decision and were not read for it.

**Trigger to revisit.** A body of the dispatch that prices under 325 with every instruction the base shows; a site in the base where one of the two dispatches is a call from a unit whose text gives it the marked member; or a (I) function whose measured cost turns out at or under 225.

## D175. A constant the link renames is no unit's copy: the gate places it by its bytes (2026-12-24)

**Context.** `tools/match_check.py` takes an internal data object for a header static when two or more game files define it under one name (the link renames all but one), and asks for a unit's proof of each copy: the unit's initializer stores the copy, and a row of `config/header_statics.base.txt` gives its address. A draft of `leaf_013398d0.cpp` calls `inverse(const Matrix01343890 &)` (tlg_game_transform00c587f0.h), an inline function with function-local `static const` axes. Before it, `leaf_00e6bc60.cpp` alone kept that function, the link renamed nothing, and five rows of other units (`_ZN14Object016b8208C1ERK4Name`, FUN_00c1f3b0, `_ZN14Object016b85e0C2ERK4Name`, `_ZN14Object016b91f0C1ERK4Name`, FUN_00d0b590) referred to the axes' names, placed by their bytes. With a second keeper the link renames the axes, the tool takes them for header statics, and the gate refuses the five rows: "a header static no unit's proof places" (landing 2246's gate log; measured again by two workers on minis of 405 units with the tree's own tool, rounds 2414E and 2438D).

**Evidence.** The axes are constants: in the linked module object they lie in `.rodata.cst16`, a section the program cannot write (read with readelf on the gate's host). They have no initializer, so no unit's proof can place them, and rows of `config/header_statics.base.txt` place nothing (round 2414E tried them). The base holds one copy: (0, 1, 0, 0) at 0x1557390 and (0, 0, 1, 0) at 0x15573b0, the addresses the five rows' fields point at (round 2438D). The base's FUN_013398d0 holds the inverse in line from 0x133bdaf to 0x133c108 and reads none of those addresses, so the draft's text is not refuted by the bytes.

**Decision.** `header_static_names` leaves out a renamed local object whose every spelling lies in an allocated section that is not writable (`read_only_objects`). A reference to it is then placed as any local constant is: its bytes must stand at the address the base's field points to (`layout_link.resolve_symbol_address`). The proof is not widened: a writable object two files define is still a header static and still needs its unit's proof and its row; a constant whose bytes are not at the base's address still fails.

**What is not excluded.** A read-only object the developers defined at namespace scope in a header and that the base keeps as separate copies per unit at different addresses with equal bytes: each reference is checked against the base's own field, so a wrong copy fails only where the bytes differ.

**Trigger to revisit.** A row that passes with a reference to a renamed constant whose address in the base is another object's with the same bytes.

### Addendum to D174 (II): the event dispatch 0x6b820 carries the force-inline mark (2026-12-24)

**The function.** `RefArrays0005a230::dispatchEvent` (derived names), slot 5 of the class with the vtable 0x169ab10: an event fired to the signals of every body, then to those of its own bodies, then the runs put off given back. `FORCEINLINE` stands at its definition in tlg_lib_unknown.h, spelled as on the query dispatcher's two dispatches.

**Its cost.** 1240 against 325 at the call in FUN_0005a3a0 (the assertions build's figure, round 2260X, on a probe of the caller; not measured again on the final text). The cost at the two calls in FUN_0005a9b0 was NOT measured.

**The body's places in the base.**

| Place | Form | Measured |
|---|---|---|
| 0x5a535 to 0x5a979 | in line in FUN_0005a3a0, slot 5 of the derived class (vtable 0x1699260) | 1550 of 1550 B, rc 0 |
| 0x5aa1b to 0x5add1 | in line in FUN_0005a9b0, its slot 7, once for each kept trigger event | 2180 of 2180 B, rc 0 (one function, |
| 0x5ae2e to 0x5b1f1 | the same function, once for each kept activation event | both copies) |
| 0x6b820 | the function's own copy, for the vtable's slot | 1064 of 1064 B, rc 0 |

All with the gate's compiler and command and no option. No direct call or jump to 0x6b820 stands in the base's code (round 2262X): it is reached through the vtable alone.

**FUN_0006bd90** is in line in the function's own copy (0x6bbdd) and a call from the three in-line copies (0x5a96b, 0x5adbb, 0x5b1db). The text gives both: its definition stands in the file that holds the class's vtable, and not in the header.

**The wide count.** The headers old against new over all 2,220 library units that reach them, twice (after patch 105 and after 106): 2,217 the same. The three that differ are the new row's unit, the unit that now holds the vtable, and the one joined with it. No unit takes the body in line where the base calls it. The 948 game files that reach the headers were not compiled: the gate of the landing is the proof over them.

**What is not excluded.** A macro, or the body written out at the three places: no byte tells them from a marked function. The body as a separate marked function that the slot calls: the same bytes. A body under 325 with the base's instructions: none is known, none was compiled.

**Trigger to revisit.** A direct call of 0x6b820's body from a unit whose text sees the marked member, or a body under 325.

### Addendum to D174 (I): a cost of exactly 225 takes the keyword (2026-12-24)

**The case (D174's own trigger: a (I) function whose measured cost is at or under 225).** `CvxCvxTimers::addToStream` (derived names; tlg_lib_unknown.h), the writer of the convex pair's timers with its GSK query, costs exactly 225 at its calls in FUN_0017a3c0 and FUN_0017a680 (round 2340X, the assertions build of the library compiler; round 2342X, the same sum from the gate compiler's own IR). The base holds the body in line at 0x17a4f3 and 0x17a761.

**The compiler's rule.** A callee goes in line only when its cost is under the limit (LLVM 3.3 InlineCost.cpp 1132, as D174 cites it). 225 is not under 225, so without the hint the writer is a call, and both functions came out with it as a call (round 2340X: 489 B for 686, 528 B for 742).

**The price by term (round 2342X; InlineCost.cpp 303 to 313, 727 to 730, 828 to 831, 950, 1066 to 1069).** 41 instructions 205, six block ends that join the next block 30, two arguments -10. Two terms have no instruction in the base's in-line bodies: the read of the stream's end at the head (the caller holds it in a register) and the six joins (each block falls through); neither is a statement of the source that could be removed. Every other term stands in both bodies.

**Source forms not written.** An argument added, a static copy, the writer moved out of its class: each would be chosen for the price and none has a witness (round 2340X wrote none of them).

**Decision.** D174 (I) reads: a function the base holds in line at a measured cost of 225 or over and under 325 is written with `inline`, the cost and the base's in-line sites cited in its comment; under 225 no keyword is written. The keyword stands on `CvxCvxTimers::addToStream`.

**The measurement (round 2342X, the gate's compiler and command).** FUN_0017a3c0 equal (686 B, 179 of 179 lines) and FUN_0017a680 equal (742 B, 190 of 190 lines), each on its first run; the family's other rows (FUN_0017aeb0, FUN_0017a970, FUN_0017abe0) stay equal. The header compared old against new over its 3,195 includers (2,222 library, 973 game): 3,095 the same IR, 94 the same assembly, 4 that need the new header and the 2 new rows' units. The gate of the landing that carries this addendum is the proof.

**What is not excluded.** A body that prices 220 or less with every instruction the base shows; none was found.

**Trigger to revisit.** A (I) function measured under 225 that the base holds in line and that no text puts there.

## D176. A compiler-named local is also proven through a header function's static that its unit alone defines (2026-12-25)
`compiler_local_aliases` in `tools/match_check.py` proves which module function is a unit's
`__cxx_global_array_dtor` by the unit's own names it reaches: internal objects (D56), then external `D_<hex>` objects
(D143). A static array of a member function that is written in its class in a header (`slot 23` of `Object016af2d8`,
`src/include/tlg_game_object016af2d8.h`) has link-once linkage (`_ZZ<owner>E9D_<hex>`), so the eight destroy helpers of
`leaf_00880310.cpp` reached nothing the check counted and had no name, although the function and its arrays are
emitted by that one unit.

**The decision.** A third pass counts a link-once OBJECT of the form `_ZZ<owner>E9D_<hex>` as the unit's own when
`build/<slug>/game/symbols.txt` shows that this unit alone defines it and alone defines its owner function: no other
file holds a copy the link could choose, so the name is the unit's alone, as an internal or a strong external name is.
It runs last, only on what the first two passes leave unproven, and an earlier pass's proof stands over a later one's,
so a proof that held before holds on the same terms. A link-once object two units define stays out.

**Measured.** On the build host over main `ddb98ead2`, the installed proof against the three-pass one for every game
unit with a compiler-given name: 1,000 units, 21,745 names, none differs. Landing 2284 brings the first user (the
eight destroy rows FUN_008ad9f0 to FUN_008add30 re-pointed to `leaf_00880310.cpp`); the gate over the whole tree
compares each at its address and is the proof.

**Trigger to revisit.** A unit whose two compiler-named helpers reach the same link-once static, or a header function
with a static array that a second unit comes to emit.

## D177. `MarkedBodyUpdater::flush()` carries the force-inline mark: its body stands in line twice in the base at a cost the inliner refuses with and without the keyword (2026-12-25)

**The question.** FUN_00141500 (5,427 B, 980 instructions; it takes marked bodies out of their trees into their layers' trees, 256 at a time) holds one body twice in line. Written as a member `flush()` (derived name) of the updater, the library compiler leaves it a call at both places. D174 (II) asks a decision of its own for every further force-inline mark.

**The base (read with `tools/base_elf.py` and capstone, 2026-12-25).** The first copy runs from 0x1416eb (`mov rax, fs:[0]`) to 0x141ff6 (`xor r13d, r13d`): 402 instructions, 2,318 B, 21 calls. The second runs from 0x142046 (`mov rax, fs:[0]`) to 0x142968 (`jmp 0x142971`): 408 instructions, 2,340 B, 21 calls. Tree x read them side by side (round 2368X): the same statements in the same order, the 21 calls in the same order, 387 instructions the same with registers and frame places masked; the places that differ are the count (0x100 against r13d), the spilled bodies pointer, one `lea r8`, paddings, where two registers are zeroed, and the ends.

**The compiler's rule (LLVM 3.3, read and cited by tree x, round 2364X).** The limit is 225, and 325 with the inline hint (Inliner.cpp 46, 50, 249 to 255); a callee goes in line only when its cost is under the limit (InlineCost.cpp 978, 1132).

**The measurement (round 2368X, the gate's compiler, on the text kept: patch 181).** `flush()` defined in its class with no mark: cost 230 against 225, refused at both sites. With `inline`: cost 330 against 325, refused at both sites. The analysis stops once over the limit, so both figures are lower bounds; the body mover that `flush()` holds goes into it at 2,505 before the only-call bonus. Without the mark the object holds `flush()` as a function of 2,406 B and FUN_00141500 is 753 B with two calls of it. With the mark FUN_00141500 is 5,427 B, the base's size, with 967 of 980 instructions the same text; the unit's fourteen rows stay equal, and FUN_00142bb0 and FUN_0018d050, which the header's change reaches, stay equal. The same two figures (230, 330) were measured in round 2364X on an earlier text of the body.

**Source forms excluded.** The in-class definition and the keyword, by the two measurements. The body written twice by hand, by the base: two copies of the same statements in the same order are one function's text.

**Decision.** `FORCEINLINE` stands on `MarkedBodyUpdater::flush()` under D174 (II): the base's bytes show the body in line twice, and at a cost of about ten times the limit the mark is the only text that puts it there. `tools/dev_native_allow.txt` allows the line. This is a vendor library's helper, where such marks are ordinary text.

**What is not excluded.** FUN_00141500 is a draft, not a row: one instruction (`lea r8, [rbp - 0x1230]` at 0x142072, ahead of the branch at 0x14208b in the base, behind it in ours) is out of place. The mark's witness is the two in-line bodies and the same-text count, not an equal function.

**Trigger to revisit.** FUN_00141500 equal without the mark; or a site in the base where this body is a call.

**Addendum (2026-12-25, round 2376X).** The figures 230 and 330 above are floors, not prices: the analysis returns once the cost is over the limit (InlineCost.cpp 853, 978, 1041), so the trace of a refused call prints where the count stopped. The two refusals stand as measured. Counted to its end with the assertions build and the limit raised for the count alone, `flush()` costs 2,540 at a site; that count also took in four `LocalBuffer<u32>` destructor calls, and whether one of them stands inside `flush()` was not read.

## D178. The broad phase's `collectBuckets()` carries the force-inline mark: its body stands in line in two functions of one object at a cost the inliner refuses with and without the keyword (2026-12-25)

**The question.** FUN_00143550 (999 B) and FUN_00143940 (1,347 B), slots 11 and 12 of `BroadPhaseLayers00142a40`, each hold in line the walk that gathers the buckets of the tree's leaves whose boxes meet a box. Written once as a static function, `collectBuckets()` (derived name), the library compiler leaves it a call in both. FUN_00143550's row was first equal in a unit of its own (patch 184), where the walk has one site and takes the inliner's bonus for a static function's last call. The base has no such unit: 0x13b5a0 to 0x146da0 is one object (`tools/eh_objects.py`). D174 (II) asks a decision of its own for every further force-inline mark.

**The base (read by tree x in round 2376X, and again with `tools/base_elf.py` and capstone, 2026-12-25).** The first copy runs from 0x1435fc to 0x14379b: 86 instructions as decoded, alignment padding included, 422 B through the last one. The second runs from 0x143a40 to 0x143bdb: 87 instructions, 418 B. Each holds three calls. With registers and frame places masked they are the same instructions in the same order; the second has one more, a reload of the tree's pointer from the frame (0x143aa7). Both keep their stack at rbp - 0x240, above the caller's list at rbp - 0x450. No third copy was found in the object's 37 functions (0x13b5a0 to 0x146da0): of the 62 runs of five instructions the two copies share, no other function holds more than 11. FUN_00144170, FUN_00144c30, FUN_00145ad0 and FUN_001462a0 hold a walk with a stack at the same two frame places, sharing 10 or 11 of those runs.

**The compiler's rule (LLVM 3.3, read and cited by tree x, rounds 2364X and 2374X).** The limit is 225, and 325 with the inline hint (Inliner.cpp 46, 50, 249 to 255); a callee goes in line only when its cost is under the limit (InlineCost.cpp 978, 1132). The analysis returns as soon as the cost is over the limit (InlineCost.cpp 853, 978, 1041), so the figure printed for a refused call is a floor and not its price.

**The measurement (round 2376X; origin/main c276a4d99 with patches 179 to 184, both functions in `func_0013cf50.cpp`).**
- The price: 530 a site, counted to its end (the assertions build, the hinted limit raised to 20,000 for the count alone).
- No mark: refused at both sites (the count stops at 230 over 225). `collectBuckets()` is a function of 456 B, FUN_00143550 is 633 B, FUN_00143940 1,007 B.
- `inline`: refused at both sites (the count stops at 330 over 325); the same three sizes.
- The mark (the gate's compiler and command): FUN_00143550 999 B, equal; FUN_00143940 1,347 B, the base's size, 264 of 292 lines equal and 286 of 292 with registers and frame places masked. The unit's sixteen rows are equal and laid at their addresses.
- The header's change (FUN_00143940's declaration): the front end's output is the same in every unit that reaches it but this one (1,147 of 1,148).

**Source forms excluded.** No mark and the keyword, by the two measurements. A unit of its own for FUN_00143550, by the base's one object. The body written twice by hand, by the base: two copies of the same statements in the same order are one function's text.

**Decision.** `FORCEINLINE` stands on `collectBuckets()` under D174 (II), and FUN_00143550's row moves to the object's unit. `tools/dev_native_allow.txt` names it. This is a vendor library's helper, where such marks are ordinary text.

**What is not shown.**
- FUN_00143940 is a draft, not a row: registers differ between 0x143c74 and 0x143d22. The mark's equal witness is FUN_00143550 alone.
- A cheaper body: none under 325 was found. The walk's IR was read against the base's copy in round 2374X and every load, compare, store and call of it stands there.
- FUN_00144170 was read whole: its walk tests two children at once and goes to the nearer, and the runs it shares with this one are the list's set-up and its growth. The other three were not read line by line: whether one of them shares a template or a macro with this walk is open, and either would be another way to the same bytes.

**Trigger to revisit.** Both functions equal without the mark; a site in the base where this body is a call; or one text found for this walk and one of the three not read.

## D179. The broad phase's tree walk is one template over the query, `walkTree<Query>`: four functions hold the same walk in line, and a second function written on it keeps the base's loops (2026-12-25)

**The question.** FUN_00144170 (2,285 B) stood for three rounds as a draft whose inner loop the library compiler shaped otherwise than the base: ours kept both pushes of the walk's stack inside the inner loop, the base keeps only the single-hit edges there. No statement order and no local in a plain text of the function moved it (tree x, rounds 2378X to 2382X: the walk as a static function with the leaf in its body, a pushed child read through a getter, a vector local, each withdrawn on its falsifier). The open question was whether the walk may be a function of its own.

**The base (read by tree x in rounds 2378X to 2384X; the four heads read again with `tools/base_elf.py` and capstone, 2026-12-25).** The same walk stands in line in four functions: FUN_00144170, FUN_00144c30, FUN_00145ad0 and FUN_001462a0. Their heads are at 0x144229, 0x14504f, 0x145c97 and 0x1465c7, and the pop that follows each is the same seven instructions with one register renamed: the count decremented, widened, the stack's block loaded from rbp-0x240, the node read at four bytes an entry, the count stored to rbp-0x238 (0x144230 to 0x144240, 0x145060 to 0x145071, 0x145ca0 to 0x145cb1, 0x1465d0 to 0x1465e1). In the two larger ones the pushes and the pop end at one outer head (0x145077, 0x1465e7) and the count is stored in each push arm (0x145039 and 0x1459ad; 0x1465a9 and 0x146c6d). The walks differ only in the node's test and in the leaf; the four-box test is FUN_00144170's alone.

**The evidence (tree x, round 2382X, on the build host; evidence texts, never patches).** With the leaf and the walk each a static function called once, no keyword and no option, FUN_00144170 came to 2,285 of 2,285 B with 449 of 464 instructions alike masked (the plain draft: 2,203 B, 378). With the walk a template over a query object whose member is the leaf, taken in line with no keyword, 2,269 B and 444. The cause was read in the passes' prints: with the leaf's vector locals in the walk's own body the loop is split at the pop before the count becomes a value carried round the loop, and LoopSimplify looks for that value only in the header (LLVM 3.3, LoopSimplify.cpp 468 to 489).

**The ruling.** Four sites of one body are the witness that the developers wrote one walk and shared it; a walk shared by four callers that differ in the leaf is a template over the query. The template form is allowed with no keyword, no mark and no option, on one condition set before it was written: a second of the four functions on the same template keeps the base's walk there too. The two single-call static functions of the first evidence text have no second site as such and stay evidence.

**The check (tree x, round 2384X).** FUN_00145ad0 (1,999 B) was written whole on `walkTree<Query>` (derived name) and FUN_00144170 moved to it. Both show two loops with one outer head and a count store in each arm, in line with no keyword. FUN_00145ad0 came equal after three further causes of its own (the query info's clears in the base's order, the squared distance given to the point query's context, the scale's read against the conversions); its row is laid. FUN_00144170 stands at 2,269 of 2,285 B, 446 of 464 masked, a draft on the template. The template has one parameter, the query, because the walks differ nowhere else.

**What it does not show.** FUN_00144c30 and FUN_001462a0 are not written yet; each is expected on the same template and is the next check. If either cannot be brought to the base's walk on it, this decision is reopened.

**Source forms excluded by bytes.** The walk written out in each function with the leaf in its body (FUN_00144170 at 2,203 B, both pushes inside the inner loop); the walk as a static function with the leaf in its body (identical figures); a vector local carried over the pushes (neither larger sibling writes one: 0x145930 to 0x1459b8, 0x146bf0 to 0x146c78); an inline keyword or a force-inline mark (none is needed: the template goes in line by its price).

## D180. The vectors' matrix `inverse()` carries the force-inline mark: its body stands in line at three sites of the base at a cost the inliner refuses (2026-12-25)

**The question.** FUN_01343ce0 (1,505 B) and FUN_00208ba0 (14,351 B) each hold in line the inverse of the vectors' four-row matrix: the cofactors, the test of the determinant, and for a matrix with no inverse the identity made from the unit's `VECTOR_X`, `VECTOR_Y`, `VECTOR_Z` and `VECTOR_W`. Written once as `inverse(const Matrix01343ce0 &)` (derived name) in `src/include/tlg_game_vector.h`, the game compiler leaves it a call in both. D174 (II) asks a decision of its own for a force-inline mark.

**The base (read by tree d in rounds 2582D and 2584D).** The body stands in line at 0x1343d60 in FUN_01343ce0 (to 0x13442a0: the test at 0x1343f0c, the cofactors to 0x134420c, the statics' arm 0x134420e to 0x1344262, the rows' sixteen stores 0x134426c to 0x13442a0), at 0x2091ab in FUN_00208ba0 (the test at 0x209399, the arm 0x2096c7 to 0x20971b) and at 0x133bfaf in FUN_013398d0. No copy out of line was found by the worker's scan; the base was not searched whole. The base's initialiser FUN_00208600 makes the statics of FUN_00208ba0 and FUN_01343ce0 in one unit, so the two callers share a unit.

**The compiler's rule (LLVM 3.7.1, read and cited by tree d, round 2582D).** A function with local linkage and one use takes the last-call bonus of 15,000 and goes in line at any size (InlineCost.cpp 1114 to 1117; InlineCost.h 33); with two uses it is priced at 5 an instruction (InlineCost.h 30) against the game module's limit of 175 (`tools/game_module.py`, D85).

**The measurement (tree d; the gate's compiler pair).**
- No mark, `static inline`, both callers in `leaf_00208ba0.cpp` (runs r18, r20, r21): `inverse()` is a function of 1,336 B, 259 instructions, and a call in both callers.
- One caller a unit (run r19): in line by the one-use bonus.
- The mark (run r22, round 2584D): no function `inverse` or `invertRows` is left in the object; FUN_01343ce0 holds the body in line with the base's frame alignment and its two calls alone; FUN_00208ba0 holds no call of the inverse.
- The row (run r25, round 2586D): with the mark and the identity's rows assigned whole, FUN_01343ce0 is 1,505 of 1,505 B, 264 of 264 instructions, its relocations identical. Its row is laid with this decision.
- The mark stands on `inverse()` alone (superseded by D182 for a unit that calls both `inverse()` forms; D182 also re-attributes the site in FUN_013398d0 to the node matrix's form): `invertRows()`, the shared cofactors, comes in line by its price with no mark, and the three rowed functions that share it (FUN_007563b0, FUN_00753b90, FUN_007540e0) stay equal.

**Source forms excluded.** No mark with the keyword, by runs r18, r20 and r21. One caller a unit, by the base's one initialiser for both callers' statics. The body written out at each site, by the base: three copies of the same statements in the same order are one function's text.

**Decision.** `FORCEINLINE` stands on `inverse(const Matrix01343ce0 &)` under D174 (II).

**What is not shown.**
- The price is computed (259 instructions at 5 against 175), not traced: the mini keeps no cost trace.
- The form with no keyword at all was not compiled apart; it is refused a fortiori, since the 3.7 line gives a function without the hint no higher limit.
- FUN_00208ba0 and FUN_013398d0 are drafts. The mark's equal witness is FUN_01343ce0 alone, and the third site was not measured by a mini.

**Trigger to revisit.** A site in the base where this body is a call; FUN_01343ce0 equal without the mark; or a cheaper text of the body that the inliner takes at two sites.

## D182. `invertRows()`, the cofactors two `inverse()` forms share, carries the force-inline mark: one unit calls both forms and the base holds the body in line at each (2026-12-25)

**The question.** `invertRows()` (derived name, `src/include/tlg_game_matrix01343890.h`) is the cofactor inverse of four rows. Two `inverse()` forms call it: the vectors' matrix's (`src/include/tlg_game_vector.h`, marked under D180) and the node matrix's (`src/include/tlg_game_transform00c587f0.h`). D180 said the shared body comes in line by its price with no mark. That held while each unit called one form. `leaf_00208ba0.cpp` holds FUN_00208ba0, FUN_013398d0 and FUN_01343ce0, whose statics one initialiser makes (FUN_00208600, a row), and it calls both forms, so `invertRows()` has two call sites in that unit.

**The base (read by tree d, round 2598D; `D182_evidence.txt` of that round).**
- FUN_013398d0: the test at 0x133beb7 behind the mask at 0x133beaf, the float run 0x133bdd0 to 0x133c141 (881 B) with no call in it; the default for a matrix with no inverse is stored as constants AHEAD of the test (zero at 0x133be9d, 1.0 at 0x133bec7, 0x133bed0, 0x133bed9) and reads no static.
- FUN_01343ce0 (a row): the test at 0x1343f0c, the run 0x1343d60 to 0x134420c (1,196 B); the default BEHIND the test, 0x134420e to 0x1344262, read from the unit's statics.
- FUN_00208ba0: the test at 0x209399, the run 0x2091a2 to 0x2096c5 (1,315 B); the default 0x2096c7 to 0x20971b from the same statics.
- The two defaults in one unit are two texts: statics an initialiser makes at run time cannot be folded to constants in one function and read from memory in two others. So the unit called two `inverse()` forms over one body, and D180's mark on the vectors' form does not reach the site in FUN_013398d0.
- No copy of the body out of line was found: of 212 tests against a 1e-5 in the base, 44 sites in 34 functions hold a straight float run of 500 B or more, and none of those functions is the body alone (the smallest holders are callers with the body inside).

**The compiler's rule.** As D180 cites (LLVM 3.7.1, InlineCost.cpp 1114 to 1117, InlineCost.h 30 and 33): a function with local linkage and one use goes in line by the last-call bonus; with two uses it is priced against the game module's limit of 175 (`tools/game_module.py`, D85).

**The measurement (tree d; the gate's compiler pair).**
- `static inline`, both forms called in the unit (run r33, round 2596D): FUN_01343ce0 is 244 of 1,505 B, a call. One row lost.
- `inline` without `static` (run r36, round 2598D): FUN_01343ce0 244 of 1,505 B, FUN_007563b0 1,235 of 1,619, FUN_007540e0 2,107 of 2,479: a call at every site, the one-site units too. Three rows lost.
- The mark with the draft in its own unit (run r37): FUN_01343ce0 equal at 1,505, FUN_00208600 equal at 780, FUN_007563b0, FUN_007540e0, FUN_00753b90 and FUN_00207b30 equal; no row lost.
- The mark with the draft moved into the unit (run r35): the same rows equal, and the eight rowed units outside the worker's list that include the header directly are equal (FUN_013435f0, FUN_00c8ada0, FUN_00d0c4f0, FUN_00760bf0, FUN_00517520, FUN_00606f00, FUN_00790530, FUN_0077bec0).
- The landing's gate measured the 2,132 rowed units that reach the header through another header.

**Source forms excluded.** `static inline` and plain `inline`, by the runs above. No keyword, a fortiori (D180). The body written once for each form: two texts of one thing. One caller a unit: refused by the unit's one initialiser and by the three functions' constants, which stand within 0x110 bytes of each other (0x14d324c, 0x14d3340, 0x14d335c).

**Decision.** `FORCEINLINE` stands on `invertRows()` under D174 (II). `tools/dev_native_allow.txt` names it. D180's line that the shared body needs no mark is superseded for a unit that calls both forms, and D180's third site (0x133bfaf in FUN_013398d0) is a site of the node matrix's `inverse()`, not of the vectors': it remains a site of the shared body.

**What is not shown.**
- The inliner's choice is read from sizes and rows, not from a cost trace.
- FUN_013398d0 and FUN_00208ba0 are drafts: the mark's equal witnesses are the rows FUN_01343ce0, FUN_007563b0 and FUN_007540e0 and the eight units; the two large sites are witnessed by the base's addresses.
- The search for a copy out of line sees only a body whose test reads its 1e-5 by `vucomiss`.
- Whether the two matrix classes are one class with two `inverse()` functions is not decided by these bytes and does not bear on the mark.

**Trigger to revisit.** A function of the base that is the body alone; FUN_01343ce0 equal in the joined unit without the mark; a row that moves under the mark.

## D183. A block scope stands where its end runs destructors the base shows at that place: first use, the query of FUN_013398d0 (2026-12-25)

**The rule it reads.** D1 to D44 ban "a block scope that exists to move a live range" (docs/DECISIONS-D1-D44.md,
"What the checker cannot see"). The ban is the crutch test: a line that emits no bytes of its own and exists to steer the
compiler. A scope that ends an object with a destructor is not that line. Its closing brace emits the destructor's calls
at that place, and the engine's developers wrote such scopes to give a scratch array or a query's block back before a
function goes on.

**The ruling.** A block scope is written only in this order.

1. The base is read at the scope's start for a branch that goes past the scope's end. Where one stands, that statement's
   body (an `if`, a loop) is the scope and no bare block is written.
2. Where none stands, the block is written, and its comment cites the addresses of the releases the base runs at its
   end, in the reverse of the objects' declaration, and the address of the next statement.
3. A block whose end runs nothing (no destructor, no release in the base's bytes there) stays banned.

**First use (round 2608D, tree d; the worker's measurements in its minis on the build host, main e942a101c).**
FUN_013398d0, `src/game/unknown/leaf_00208ba0.cpp`: the physics query and the list of the named bodies.

- The base gives the list's block back at 0x133a59e and the query's at 0x133a5eb, mid-function, ahead of the next
  statement's test (0x133a63b). Every branch in 0x1339f8c to 0x133a0e4, where the query is made, lands inside that
  range: no `if` or loop of the base is the scope.
- The cause that asked for it (round 2606D, read in ours' IR and the base's bytes; round 2608D run r43, measured): with
  the names loop in a helper that took the bodies' array by reference, the array's own self test
  (`if (this == &other) return;`, `tlg_game_array.h`; the rowed FUN_013af280 opens with it, 0x13af290) compared a
  parameter with a local and did not fold, the local was not split (`SROA.cpp:996`), and the count's load was widened.
  The base carries the count in two registers (0x133a3f8 `lea r14d, [r15 + 1]`; 0x133a3cc, 0x133a3e0, 0x133a3f0;
  0x133a4c2) and reads the section back from its slot (0x133a49d): the bytes of the two arrays as locals of one
  function. With the loop in the function itself the prediction held at every address named.
- With the block (run r44): ours' +0xd2b to +0xd78 is the base's 0x133a5eb to 0x133a638 one for one but the section's
  register. The function stays a draft (14,992 of 15,022 bytes); every row of the worker's list stayed equal, and the
  gate of the landing that carries the text decides for main.

**What it does not allow.** A block around a local without a destructor; a block whose releases the base runs
elsewhere; a block where an enclosing statement of the base is the scope. `tools/check_dev_native.py` does not see
scopes: the comment's addresses are the reviewer's check, and an audit reads them against the base.

## D181. How a compiler patch is admitted: a manifest, a check in the hook, and seven conditions (2026-12-26)

**The question (maintainer, 2026-12-25).** The tree holds 57 compiler patches (`tools/patches`). Each is a claim
about a compiler nobody can read, and the only attestation is the bytes. Why were so many found late, how is a wrong
one (a rule that fits its witness and is not the original's) kept out, and how is a wrong one found afterwards?
`docs/FINISHING.md` F16 answers the last (leave one out, read the rows it carries). This entry answers the second:
the path in.

**What the audit's first phase found (records only, 2026-12-25).** Of the 57: 5 fix the host build and change no
code generation; 21 port a public upstream change and cite its revision; 1 is a cost model built over eight
decisions; 30 are local rules with no public reference. About twenty decisions hold a without-the-patch figure;
nine of the 3.3 patches were named in no decision by their file name. None had a machine-checked record: a patch
could be changed or added without its decision.

**The ruling.** A patch enters `tools/patches` only with all of the following, in this order.

1. **A classified residual.** A worker's note with the function, the addresses and both sides' bytes. The worker
   does not build compilers and does not conclude "different compiler" (`docs/MATCH.md`).
2. **Source forms excluded by bytes.** The decision lists the source forms that were compiled and refused, each with
   its figure. A patch must be narrower than any source form: where a developer's text gives the bytes, the text is
   the answer and the patch is refused.
3. **The mechanism, cited.** The pass, file and line in the public source that produces our bytes, and the smallest
   change there that produces the base's. The kind is stated: `host`, `port` (with the upstream revision), `model`
   or `local`.
4. **A prediction before the build.** Which functions of the region change, counted by `tools/fingerprint.py` or a
   census over the module, with one falsifier. A patch whose effect was not predicted is a probe, kept out of
   `tools/patches`.
5. **Two witnesses for a local rule.** A `local` patch needs the base's bytes at two sites in two functions of two
   units, each read by address. One witness is a probe.
6. **The whole gate.** No established row lost. The rows gained are listed in the decision; for a `local` patch the
   list is a file in the tree and the manifest names it.
7. **The manifest line.** `config/patches.base.txt`: file, kind, decisions, reference, rows carried, SHA-256.
   `tools/check_patches.py` runs in the pre-commit hook and fails the commit when a patch has no line, a line no
   patch, the bytes differ, a decision is missing, a port has no reference, or a local rule's list is absent.

**Rows carried.** The field reads `UNMEASURED` until F16's leave-one-out sweep has run for that patch. The check
prints the count (57 at this entry) and `--strict`, the release's form, refuses any. A patch whose absence loses no
row is removed and its decision marked withdrawn (F16 a).

**What this does not do.** It does not prove a rule is the original compiler's: nothing in the tree can. It makes a
patch's admission a recorded prediction that could have failed, ties its bytes to its decision, and leaves the
withdrawal test to F16.

**Tested (2026-12-26, on origin/main 52dc9ed55's files outside the work tree).** The check passes on the 57
patches; a byte added to a patch, a line removed from the manifest and an unknown decision each fail it by name.

## D184. A block scope stands where the base's frame shows its named values' slots used again and no other source of that sign fits: first use, FUN_00779e30 (2026-12-28)

**The rule it reads.** D183 allows a block scope only where its end runs a destructor the base shows, and bans a block
whose end runs nothing. That ban is the crutch test: a line that emits no bytes of its own and exists to steer the
compiler. This decision adds one case in which a scope's end does leave a mark in the base's bytes: the frame.

**The compiler's part, read in the public 3.7.1 source.** A stack slot is shared only between objects whose lifetime
markers do not overlap (`lib/CodeGen/StackColoring.cpp` 705 to 760). clang emits markers in three places and no other:
for every named local at -O1 and up, ended at its scope's end (`tools/clang/lib/CodeGen/CGDecl.cpp` 856 to 873, 974 to
978); for the unnamed result of a call that returns a record whose value is not used (`CGCall.cpp` 3144 to 3150, ended
at 3490 and 3524); and for a callee's own locals when it is taken in line, whose slots the inliner lays ahead of the
caller's (`lib/Transforms/Utils/InlineFunction.cpp` 1057). A function's outermost locals all end together and cannot
share a slot.

**The ruling.** A block scope whose end runs nothing is written only when all of these hold, and its comment cites the
addresses.

1. D183's first step comes first: where a branch of the base goes past the scope's end, that statement's body is the
   scope.
2. The base uses a slot of the frame again for a second named value (the same `rbp` offset handed to two pieces of
   work), by address.
3. The other two sources are excluded in that function by measurement: the piece of work as an in-line callee puts its
   slots ahead of the caller's and off the base's; the values are read later, so they are not unused results.
4. The scope holds exactly the statements of one piece of work, its named values declared inside it. Nothing is moved
   in or out of it to suit a slot, and nothing is invented to stand for it (`if (true)`, `do {} while (0)`, a loop of
   one pass).
5. With the scope every slot of the frame the function takes by address stands at the base's offset and the frame's
   size is the base's. A scope that leaves a slot elsewhere is not written.

**First use (rounds 2778S to 2792S, tree s; the worker's measurements in its minis on the build host, checked here on
the base's bytes).** FUN_00779e30, `src/game/unknown/leaf_00779e30.cpp`, Object016ad228's slot 7 (the vtable word at
0x16ad270).

- The base hands `rbp - 0xa0` to the blend at 0x779e8c, to the whole turn at 0x77a08d and to the hit's copy at
  0x77a1b1; `rbp - 0xe0` at 0x779f32 and 0x77a0ae; `rbp - 0x100` at 0x779f75 and 0x77a0a7. The first product's slot
  (`rbp - 0xf0`, 0x779f19), an unnamed value's, is not used again. No branch of the base passes over either piece of
  work.
- Flat, the frame is 0x178 against the base's 0x138 (215 of 217 instructions). With one scope it is 0x158. With two
  (the body's turn, 0x779f14 to 0x779fc1; the body's place, 0x77a085 to 0x77a191) it is 0x138 and every such slot is
  the base's.
- The turn as an in-line member (run z282d) and the place as one (z288c) each reach the base's frame size and put the
  slots elsewhere (0x779f19: base 0xf0, ours 0xc0 and 0x100; 0x779f75: base 0x100, ours 0xd0 and 0xc0). A second tree
  measured the same without being asked (2880F, run d973). The six call results (0x779f14, 0x779f2d, 0x779f46,
  0x779fb0, 0x77a09e, 0x77a0ca) are all read later.
- With the two scopes and the point's sums written into the vector `between()` fills, the function is equal to the
  base, 1,151 bytes, 220 of 220 by the gate's compare, its 14 relocated fields right; the landing's gate decides for
  main.

**What it does not allow.** A scope tried because a count rises; a scope in a function whose frame is not the base's
with it; a scope around a value without a second user of its slot in the base. FUN_007661e0's two scopes (frame 0x108
against 0x118) do not stand under this decision.

**Second use (rounds 2786S to 2798S).** FUN_0079e430, Object016adac0's slot 7 (the vtable word at 0x16adb08): one scope,
the body's turn. The base uses its slots again at 0x79ea25, 0x79ea49 and 0x79ea4d (`rbp - 0x60`, `- 0x80`, `- 0x70`).
With the turn as an in-line member the frame is still 0xf8 and those three stand at `- 0x40`, `- 0x60`, `- 0x50` (run
z298b); the five call results are read later. With the scope the function is equal, 2,058 bytes, 383 of 383.

**Third use (round 2802S).** FUN_0077a2d0, Object016ad228's slot 14 (the vtable word at 0x16ad2a8): one scope. The base
uses `rbp - 0xa0` at 0x77a673 and again at 0x77a739, `rbp - 0xb0` at 0x77a6a0 and again at 0x77a762; no branch of the
base passes over that stretch (its long branches: 0x77a303 to the end, 0x77a318, 0x77a35f, 0x77a3b2 and 0x77a495, all
ahead of it). As an in-line member the slots stand at `- 0x40`, `- 0x60` and `- 0x50` (run z302d). With the scope the
function is equal, 1,397 bytes, 260 of 260.

## D185. In a unit the executable names as a C file, a block's locals are declared at its top: first use, FUN_00ec1250 (2026-12-30)

**The rule it reads.** The crutch test bans a bare declaration moved to steer the compiler: a declaration without an
initialiser emits no bytes of its own. This decision says where the place of such a declaration is a fact of the
source and not a choice of ours.

**What is a fact here.** The sound runtime's assert strings name its files, and they are C files (`sndx_buss_fx.c` for
the unit of FUN_00ec1250). A C writer of that time declares a block's locals at the block's top; the form is the
language's own in C89 and the habit of C code after it. The place of a declaration does leave a mark in the base: the
frame. clang ends a named local's lifetime at its scope's end and the slots of locals that live together are handed
out by their order (D184 reads the same lines of `CGDecl.cpp` and `StackColoring.cpp`).

**The measure (round 2886E, tree e).** FUN_00ec1250 stood at the base's 895 bytes with 230 of 236 instructions equal;
the six left were the slots of the unlock's two words, which the base keeps at `rbp - 0x74` and `rbp - 0x78` beside
`variable` at `rbp - 0x80` (0xec1533 to 0xec154e, 0xec1586). With every local of the function declared at the top of
its block, in the order of first use and with nothing else changed, the function is equal: 895 bytes, 236 of 236, the
relocation step clean (runs r294a and r294c). The order was not chosen: first use is the one order that needs no
reading of the answer. In the rows that hold a buffer and an argument list, the slot follows the declaration and both
orders occur in the base: buffer first in FUN_00ef9ab0, FUN_00ecc4a0, FUN_00ee5ae0, FUN_00eeb160 and FUN_00f054e0, list
first in FUN_007f3190 (`rbp - 0x30` and `rbp - 0x130`); the worker's table is `n24/order294.txt` of that round.

**What our own rows say, and do not.** Of 192 rowed functions of the runtime, 60 declare a local at a block's top
beside its first use, 23 at the top ahead of it, and 70 declare one behind a statement (`n24/decls294.txt`). That is a
count of our texts, not of the base: those rows are equal either way, so they do not decide the form and are not
rewritten for it.

**The ruling.** In a unit whose C file the executable names, a function may be written with its locals declared at
the top of their blocks when all of these hold, and its comment cites this decision:

1. the unit is a C file by a string of the executable, named in the unit's head comment;
2. the whole function is in that form: every local without an initialiser stands at the top of its block, not one
   declaration moved among statements;
3. the order is that of first use; another order stands only where the base's slots show it for every local of the
   function that lives in memory, by address, and one order fits all of them;
4. with the form the function is equal, or the slots it was written for are the base's by address and no block of the
   function is further from the base.

It is not a form for C++ units, and it is never the reason to rewrite a function that is equal.

**Second use (the same round).** FUN_00ef9ba0, a draft: first-use order is `text` then `args` and does not give the
base's slots; the base has two locals in memory, the list at `rbp - 0x50` and the buffer at `rbp - 0x150` (0xef9f94,
0xefa001), which is `args` ahead of `text` under point 3. With it the slots are the base's at 0xef9c12, 0xef9c49,
0xef9f94 and 0xefa001, 465 instructions align for 308, and the size is 2,848 bytes for the base's 2,967: other causes
remain and the function stays a draft.

**Further uses (round 2888E).** FUN_00ec15d0 (716 of 725 bytes before, equal with the form: 725 bytes, 197 of 197) and
FUN_00ec0c60 (636 of 667 before, equal: 667 bytes, 188 of 188), both in first-use order; FUN_00ec0c60 is of
`sndx_buss_fx.c` by the reporter it calls with line 1061 (FUN_00ec1170 reads the file's name at 0xec1210; the string
stands at 0x15c1b1c), and FUN_00ec15d0 stands between FUN_00ec1170 and FUN_00ec18b0. The form moved nothing in
FUN_00ed43a0, FUN_00f03000 and FUN_00f035f0, which were left as they were (point 4). FUN_00ec0170 is equal in the form
only with `hasOwnPatch()` (its second site 0xebf912 in FUN_00ebf860), which puts its five slots at the base's.

## D186. `FORCEINLINE` on `inverted(const Matrix01343890 &)` under D174 (II): first use, FUN_00776bd0 (2026-12-30)

**The function.** `inverted()` (a derived name, tlg_game_matrix01343890.h): a 4 by 4 matrix's inverse by cofactors, the identity where the determinant's size is not over 1e-5.

**What the base shows.** The body stands in line at four places in two functions, with no call: FUN_00776bd0 twice (the tests at 0x776fd0 and 0x7770d0) and FUN_00791820 twice (0x792089, 0x792159), where a second matrix is inverted twice in the same way (0x792499, 0x792588). It is another computation than `invertRows()` (D180, and the decision that put `FORCEINLINE` on it): the determinant's size has its sign cleared (`vandps` at 0x776fc0, 0x792075) where FUN_01343ce0 chooses between the determinant and its opposite (0x1343f01 to 0x1343f06); each cofactor carries its own sign; one scale serves every lane (0x777099, 0x792125).

**Measured (round 3020S, tree s, mini link on the build host, tags w495a to w500a).** Written once without a mark the body stays a call at both sites of FUN_00776bd0: the inliner's own remark gives cost 690 against a threshold of 325. With `FORCEINLINE` the link has one sign clear, two tests and no call, as the base (0x776fc0, 0x776fd0, 0x7770d0), and FUN_00776bd0 goes from 470 to 522 aligned instructions of 711. The header's sieve: 2,821 units read it, none differs new against old; five units that do not compile in the worker's shadow either were not cleared there and are the gate's to show.

**Source forms excluded.** The body written out twice in the unit (a measurement only: two texts of one function). `invertRows()` over an identity matrix (round 3016S: a blend at the sign where the base has none).

**Decision.** `FORCEINLINE` stands on `inverted()` under D174 (II): the base's bytes show the body in line at four sites at a cost of about twice the limit, which no placement of the body reaches. No compiler change. The mark is this function's alone; it does not license the mark elsewhere.

## D187. `-mllvm -loop-unswitch-threshold=0` on `src/game/sndx/`: the trigger of the decision ahead of D159 is met by FUN_00ec3d00 (2026-12-31)

**The question.** The decision ahead of D159 measured the released pass's own option (lib/Transforms/Scalar/LoopUnswitch.cpp, default 100) on `src/game/sndx/` and did not take it: 0 rows lost, 7 drafts nearer, none equal. Its trigger to revisit: a sndx draft equal with the option and not without it.

**What raised it again (round 2960E, tree e).** A count over the base: of 1,175 short loops in the sound library (0xec18b0 to 0xf15220) 18 still test a register the loop never writes; of 27,311 in the rest of the game, 23. The count does not show that each tested value was unchanging when the pass ran; it is a lead, not the evidence.

**Measured (mini links on the build host, each with a control side without the option and an arm with it on every unit under src/game/sndx/; tags e2962a/b to e2976a/b).**

| | without the option | with it | base |
|---|---|---|---|
| FUN_00ec3d00, round 2962E | 2,243 B, 567 instructions, 388 aligned | 2,080 B, 527, 470 | 2,068 B, 528 |
| FUN_00ec3d00, round 2976E (the text landed here) | 2,224 B, 566, 401 | 2,068 B, 528 of 528, 26 relocations, 0 errors, 0 differing bytes | |
| FUN_00edd7f0 | 1,178 B, 319, 73 | 719 B, 208, 205 of 206 | 715 B, 206 |
| FUN_00ee0d50 | 919 B, 204, 142 | 888 B, 199, 198 of 199 | 885 B, 199 |
| rows of the mini's list | 205 of 208 equal | the same 205, none lost, none moved | |

The three name loops of FUN_00ec3d00 keep the table's test inside them in the base (0xec3f2e, 0xec4132, 0xec430c); the project's rule of D159 splits each in two. Of 77 sndx drafts in the mini 8 are nearer with the option, 1 further (FUN_00ed2db0, 89 to 81 aligned), 68 the same. The option changes 10 functions at the unit stage; none had a row.

**Witness sought against it (round 2962E).** A rowed sndx function with a loop split on an unchanging branch: two rows keep such a test inside a loop (FUN_00ed4ad0, FUN_00efae90), both through an `&&`, which D159's rule leaves alone: they speak for neither side. None found.

**The decision.** Taken: the option goes onto the `src/game/sndx/` line of config/flags.base.txt with the row FUN_00ec3d00, which needs it. It is the released pass's own option and takes the project's own rule (unswitch-03, D159) off a prefix where the base's bytes refuse it; no compiler patch is added, the game's other prefixes keep the rule (14 rows need it there: the same decision). Why one build would have had two thresholds is not shown: the library's units are C files by the executable's own strings (D185) and may have been built by another line of the build.

**Gate.** Landing 2808: every row of the whole module with the option on the prefix.

**Trigger to revisit.** A sndx function whose base bytes show a loop split on an unchanging branch that the released pass at this threshold refuses.

## D188. The sound runtime's clearing function is defined in the runtime's unit: `sndxClear`, first use FUN_00ec3d00 (2026-12-31)

**The question.** FUN_00ec3d00 clears its two rack counts with one 8-byte store (0xec3e35) and then reads each count again behind the stores of a rack's name (0xec414a, 0xec4324), reads slot 1's count again behind the two clears of its tables (0xec42b9), and loads both as one 8-byte value for the fill (0xec441e, split at 0xec443f). With `memset`, or the header's in-line `clearMemory`, written at the clear, the unit proves the counts untouched: the reads are gone and a frame slot is added (rounds 2940E to 2974E).

**Mechanism, read in the compiler (round 2974E).** The arena's calls carry the `tail` mark in the unit; a `memset` brought in line keeps it (lib/Transforms/Utils/InlineFunction.cpp:1100-1126); a `tail` call is taken not to touch a local (lib/Analysis/BasicAliasAnalysis.cpp:771-779). A clear that is a call of a function defined in another unit hands the counts' address out of the unit before the loops.

**Why it is a writer's form and not a device.** The library's units are C files (D185); a C library of that time has no in-line functions in headers: its helpers are functions defined in its own files and brought in line by the link, as `sndxArenaTake` and `takeBytes` already are (config/inlined.base.txt). The clear emits bytes of its own (0xec3e35).

**Measured (mini e2976a/e2976b, side ov2976c1).** With `sndxClear(void *, u64)` (the body of `clearMemory`) defined in leaf_00ed3380.cpp, declared in tlg_sndx_arena.h and called at 0xec3e35: FUN_00ec3d00 2,068 B, 528 of 528 instructions under D187's option, the four addresses above the base's, the extra frame slot gone; without the option 2,224 B, 566, 401 (389 before). 205 of 208 rows equal on both sides, none moved; of the 48 units that see the header, 46 objects identical, the two others the changed units.

**Source forms excluded by links.** `memset` (rounds to 2972E); the in-line `clearMemory` (e2974: no change); the counts and `racks` in one record (t4: no 8-byte read at the fill); `takeBytes` returning a number (t9: the wide read in the wrong loop); `takeBytes` in line in the header (the row FUN_00ed4be0's unit code changes); a clearing function on the tables, where the base has no bytes of a clear (refused: emits nothing).

**The decision.** `sndxClear` stands, `/* derived name */`, with its line in config/inlined.base.txt, called where the base's bytes have a clear. What the bytes at 0xec3e35 do not show: its name, its home among the runtime's files, and that its body is the three-way one rather than a plain `memset`.

**Owed.** The library's other 28 calls of the header's `clearMemory`: each site's unit measured with `sndxClear` (first 0xed5270 and 0xf0a2dc), every row of the unit as the test; the header's function stays where a row needs it.


## D189. tailmerge-01 narrowed: an atomic does not end a common tail where the block's conditional branch stands straight behind it (2026-12-31)

**The question.** D96's rule (an atomic read-modify-write of 32 bits or less ends a common tail) was recorded with "against: none" and with its own refuting case: one base site where two identical dword atomics are joined by a tail merge. Round 3004Q's census of the sound library's lock loops found that case. Eight functions take a spin lock whose first try and loop try are the same instruction (`xor eax, eax; lock cmpxchg dword ptr [m], r; jcc`), and the base holds one try, entered by a jump behind the count's step: FUN_00ee7a90 (0xee7ac5), FUN_00ee74d0 (0xee7525), FUN_00ee7b70 (0xee7bb5), FUN_00ee81b0 (0xee81e5), FUN_00f004c0 (0xf00525), FUN_00ef6640 (0xef67c8), FUN_00ed5f20 (0xed639d), FUN_00ee10d0 (0xee1275, where the way in keeps its own `xor eax, eax` and jumps behind the loop's: the mark of a joined tail). None had a row. This build kept the two tries apart in each.

**D181, in its order.**

1. *The residual.* Round 3004Q's LOCKFORMS.txt (scratch e2560/r2610/n14/h/q1/handback19): every lock loop of the library by its `lock cmpxchg`: 27 with a straight try ahead of the loop, whose operand differs from the loop's (`[r+0x18]` against `[rbx]`: nothing to join), 8 entered by a jump (the operands the same), 11 writers' locks of another form. The source is the same call in both kinds (`sndxSpinLock(&object->lock)`, `SNDX_SPIN_LOCK`). FUN_00ef6640 holds both forms (0xef67c8 entered by a jump, 0xef6c13 and 0xef6c6d with the try ahead).
2. *Source forms excluded.* The macro in place of the function in FUN_00ee7a90 (round 3004Q t1: the same 51 instructions for the base's 50). The same source line gives the base's bytes in the 27 other loops and in every rowed lock loop, so a text that gave one try here would be a second way of writing one call. D96's own forms (the loop rotated, unrotated, the test last) each gave two identical instructions at BranchFolding.
3. *The mechanism.* `lib/CodeGen/BranchFolding.cpp`, ComputeCommonTailLength: the walk back over two blocks' ends stops at D96's atomic (lines 376 to 377 of the patched file), so `{xor; lock cmpxchg; jcc}` twice is a common tail of one instruction and is not merged; unpatched 3.7.1 merges it. The smallest change: the walk does not stop at an atomic whose next instruction in its block is the block's conditional branch. Kind: `local`, a narrowing of D96's rule, the same patch file.
4. *The prediction, before the build.* A study compiler (the two files with a switch, linked ahead of a build tree's archives; control: the switch unset, against the same tree) over the whole game module of 122309c29: the narrowed rule changes six functions and no row: FUN_00ee10d0, FUN_00ee7a90, FUN_00ee81b0, FUN_00f004c0, FUN_00f195d0, FUN_00f19dd0; the rule switched off changes 47 functions and 29 rows (D96 stands). Falsifier: any row lost in the gate, or FUN_00ee7a90 not the base's. Then the compiler built from the pristine sources with every patch and the narrowed one (scratch x96 on the build host), against the installed compiler's module: the same six functions, 0 rows; FUN_00ee7a90 in it has the base's 50 instructions, each the base's.
5. *Two witnesses.* 0xee7ac5 in FUN_00ee7a90 (leaf_00ee7a90.cpp) and 0xf00525 in FUN_00f004c0 (leaf_00f004c0.cpp), read by address; 0xee1260 in FUN_00ee10d0 (leaf_00ee21e0.cpp) shows the joining by itself.
6. *The whole gate.* No established row lost (the landing's gate). Gained: FUN_00ee7a90 (`config/matched.base.txt`, this landing). FUN_00ee81b0 and FUN_00f004c0 have the base's lock lines with it and differ elsewhere still; FUN_00ee10d0, FUN_00f195d0 and FUN_00f19dd0 change and are drafts.
7. *The manifest line.* `config/patches.base.txt`: the patch's line names D96 and D189 and the new SHA-256.

**What the narrowing leaves as D96 had it.** The tails D96 was written for all have another instruction, or none, behind the atomic: `{lock dec; (falls through or jmp)}` (0x857df0), `{lock xadd; test; jcc}` (0x52d3e0, 0xd8feb0), `{lock dec; mov; jmp}` (0x3fd0a0), `{lock cmpxchg; pushfq; pop}` (61 pairs). The census of the game region (round 3004Q, tails19.txt): 617 pairs kept apart with three or more instructions in common and no conditional branch at the end, 3 with a conditional branch and something between it and the atomic, none with the conditional branch straight behind the atomic. D96's excluded rule "unless the tail holds a conditional branch" is a wider one and stays excluded by 0x52d3e0. TailDuplication's half of the patch is unchanged.

**Not measured.** FUN_00eb52c0 holds one pair kept apart whose branch stands straight behind the exchange (0xeb57c0, 0xeb5839: `lock cmpxchg dword ptr [r15], ecx; jne`, two instructions in common, below the tail-merge size of three); it has no text in the tree, so whether this rule joins it is not known. If a text of it shows the two joined by this rule and nothing else, the rule is refuted there and is narrowed again or withdrawn. The other fourteen jump-entered sites the census lists outside the eight functions (0xeb4fb5, 0xeb5108, 0xeb59ca, 0xebce89, 0xf167a5, 0xf16a15, 0xf19635 and the rest) have no row either.
