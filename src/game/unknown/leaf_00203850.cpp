/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_clamp.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_owner006e1870.h"
#include "tlg_game_words00c90d90.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

void FUN_00c57940(Object016b85e0 *self, int value); /* derived name */

// NONMATCHING: FUN_00203850 (round 1696E; mini with words_00c90d90.cpp, leaf_00c831d0.cpp,
// func_00503fb0.cpp, func_00cbb000.cpp; 6 compiles + 3 diagnostics): every command's block is the
// base's but two.
// (1) "fixhier": the base has ONE lookup after the choice of the name (`cmp ebx, 3; jb`, then either
// the word interned or, behind a guard at 0x57c9968, the static "_world" copied: `lock inc`, the index
// read again, 0x203e97), i.e. `findNamed(size >= 3 ? Name(intern(word)) : <the static>, type)` with the
// guarded static INSIDE the third operand. Diagnostic (e1696/log/leaf_00203850.cpp.diag_helper: a
// unit-local `static const Name &world()` holding the static): that block equal instruction for
// instruction. Not written: a helper for one call site; ten functions of the base hold their own
// guarded "_world" (FUN_00534650 three), so it is not one shared inline function but a per-site form
// (a macro). Here: the lookup written twice (2230 bytes for 2063; with the diagnostic 2073, all of it (2)). Remedy: a ruling on the per-site
// static name form.
// (2) "minfps": the IR is the shape's (`select (fps < 1), 1.0, 1.0 / float(min)`; `cmp eax, 0xf1;
// cmovl; test eax, eax; jle` as the base), but the base loads 1.0 ONCE before the test and divides it
// in the arm (`vmovss xmm0; ...; jle; vcvtsi2ss xmm1; vdivss xmm0, xmm0, xmm1`, 0x203ac2), the build
// loads it in the arm and again on the way round (CodeGenPrepare forms the branch from the select,
// selsink-01, so the two 1.0 are in two blocks). The base's one load is the select NOT made a branch
// before selection (one DAG, the division sunk after it): its compare or its division had a second
// use at CodeGenPrepare. Excluded by bytes: fps < 1 ? 1 : fps > 240 ? 240 : fps in place (the minimum
// behind the test); std::max(std::min(fps, 240), 1) (two cmov, no branch); the clamp by value as a
// function; fade013e7030::clamp; and nine further forms in e1696/log/diag_1696e_minfps.cpp
// (log/diag_minfps.txt). Not found: the second use.
// Round 1697E's finding (the macro was taken back in 1699E: a macro for one call site): a per-site
// static name macro in the third operand (a statement expression holding `static Name`, or a lambda
// called at once) gives the "fixhier" block of the base exactly, 2073 bytes for 2063 and all of the
// rest (2); the sentence above on ten functions is wrong: read from the base, the guarded "_world"
// inside an expression is at this one site (FUN_008db620 has it at statement level, the other
// references are temporaries or file statics). "minfps" measured (e1697/log/d1_203850.ll through the
// code generator alone): a second use of the compare `fps < 1` that emits no code (an llvm.assume)
// keeps the select whole at CodeGenPrepare and the block is the base's instruction for instruction;
// the source of that use is not found.
// Needs config (not mine): "malloc_stats_fast" in config/nid_candidates.txt (NID KuOuD58hqn4, the
// import at 0x14b0358; tools/nid_names.py --name).
/* derived name: a debug command of the game (FUN_013a2ee0's kind: the line
 * cut into its words, the second the command, compared without case):
 * "minfps <n>" sets the longest step of a frame, "restart", "pause" and
 * "resume" act on the scheduler and the game, "dispaddr <name>" and "ref
 * <name>" print the object a name names and its count of references,
 * "removeSensor <name>" takes a sensor out of its owner's lists, "fixhier
 * [<name>]" runs FUN_00c57940 on a node (the world's without a name) and
 * "dumponion" prints the heap's sizes; "gamespeed", "dumpgameobj", "ac"
 * and "dumpregion" do nothing in this build. Always 1 (the strings are
 * facts). */
int FUN_00203850(void *self, const char *line) /* derived name */
{
    Words00c90d90 words(line);
    if (words.size() < 2)
        return 1;
    const char *command = words[1];
    if (strcasecmp(command, "gamespeed") == 0) {
    } else if (strcasecmp(command, "minfps") == 0) {
        const int fps = _Stoul(words[2], 0, 10);
        D_5938c40->longestStep = 1.0f / clampTo(fps, 1, 240);
    } else if (strcasecmp(command, "restart") == 0) {
        D_5989c08->slot12();
    } else if (strcasecmp(command, "pause") == 0) {
        D_5938c40->paused = 1;
    } else if (strcasecmp(command, "resume") == 0) {
        D_5938c40->paused = 0;
    } else if (strcasecmp(command, "dispaddr") == 0) {
        FUN_00c831d0(self, "%llx\n", usableNamed(Name(Name::intern(words[2]))));
    } else if (strcasecmp(command, "removeSensor") == 0) {
        Object016c78d0 *sensor = findNamed<Object016c78d0>(Name(Name::intern(words[2])), D_5819100);
        if (sensor)
            FUN_007b2350(D_57c9390->unknown20, sensor);
    } else if (strcasecmp(command, "ref") == 0) {
        const Object016b9108 *object = usableNamed(Name(Name::intern(words[2])));
        if (object)
            FUN_00c831d0(self, "%s : RefCount = %d\n", object->name.string(),
                         object->references == int(0xdeadc0de) ? 0 : object->references);
    } else if (strcasecmp(command, "fixhier") == 0) {
        Object016b85e0 *node;
        if (words.size() >= 3) {
            node = findNamed<Object016b85e0>(Name(Name::intern(words[2])), D_5939080);
        } else {
            static Name D_57c9970("_world", false); /* derived name */
            node = findNamed<Object016b85e0>(Name(D_57c9970), D_5939080);
        }
        if (node)
            FUN_00c57940(node, 1);
    } else if (strcasecmp(command, "dumpgameobj") == 0) {
    } else if (strcasecmp(command, "ac") == 0) {
    } else if (strcasecmp(command, "dumpregion") == 0) {
    } else if (strcasecmp(command, "dumponion") == 0) {
        SceLibcMallocManagedSize stats;
        stats.size = sizeof(stats);
        stats.version = 1;
        stats.reserved1 = 0;
        stats.maxSystemSize = 0;
        stats.currentSystemSize = 0;
        stats.maxInuseSize = 0;
        stats.currentInuseSize = 0;
        malloc_stats_fast(&stats);
        printf("$$ Inuse: %.2fMB, Max: %.2fMB, Limit: %.2fMB $$\n",
               stats.currentInuseSize / 1048576.0f, stats.maxInuseSize / 1048576.0f,
               stats.maxSystemSize / 1048576.0f);
    } else {
        FUN_00c831d0(self, "unknown command: %s\n", command);
    }
    return 1;
}
