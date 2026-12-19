/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);

/* derived name: the weights' names, a null last (leaf_00dea130.cpp) */
extern const char *const D_16bba30[13];

/* hksGcWeightMembers (the name from calculateScale's assertion text,
 * leaf_00dc30b0.cpp): the weights as members, in the names' order */
extern int HksCollector::HksGcWeights::*const D_151f030[12];

/* The script library "havokscript"'s C function "setgcweights" (its entry
 * in the table at 0x16bc9b0, leaf_00dbeb20.cpp): the collector's weights
 * set from a table of numbers by name (the names of getgcweights,
 * FUN_00dea130), the ones the table leaves out at their defaults; a name
 * that is not a weight's, a value that is no number or a negative one is
 * an error, as is an empty table. The collector's scale follows from the
 * new weights. No result. derived name. */
// NONMATCHING: module only (round 2070S): through the header's hksi_lua_next (both sites' pops in their own
// blocks, as the base's) EQUAL in a mini with hks_assert.cpp alone (145 instructions, 576 bytes); 560 bytes
// for 576 in a mini with vm-aux.cpp first, as the whole module has it: this unit's lua_State is the
// module's renamed copy (HksCollector's `int (*)(lua_State *)` member converted as `{}*` here, the
// module's FUN_00deb930 shows the same, lua_State.570), so the calls of FUN_00dbe320 take a bitcast of
// the state that LICM puts in the loop's preheader; the block is then not empty, CodeGenPrepare keeps it
// and MachineLICM hoists the names' address and the zero of the weight's test out of the loop (the base
// has no preheader: `lea r15, [rip+...]` in the loop, 0xde9fd0; `vxorps; vucomiss` 0xdea020; ours the
// zero folded to a constant-pool load), and the stack guard's address is kept in r13 in the base only.
int FUN_00de9ef0(lua_State *state)
{
    hksL_checktable(state, -1);
    HksCollector::HksGcWeights weights;
    pushNil(state);
    if (!hksi_lua_next(state, -2))
        FUN_00dbe320(state, "Empty table provided to setgcweights");
    do {
        const int which = FUN_00dd3bc0(state, -2, 0, D_16bba30);
        HksObject *value;
        if (indexToHksObjectSafe(state, -1, &value) || !FUN_00db70c0(state, value) ||
            numberAt(state, -1) < 0)
            FUN_00dbe320(state, "The provided weight for %s is not a positive number",
                         D_16bba30[which]);
        weights.*D_151f030[which] =
            indexToHksObjectSafe(state, -1, &value) ? 0 : int(FUN_00db6f40(state, value));
        pop(state, 1);
    } while (hksi_lua_next(state, -2));
    HksCollector *collector = &state->global->collector;
    collector->weights = weights;
    collector->stepFactor = collector->weights.calculateScale();
    return 0;
}
