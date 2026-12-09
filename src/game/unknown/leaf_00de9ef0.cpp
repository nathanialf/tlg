/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkoption (leaf_00dd3bc0.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);

/* Lua's lua_next without its assertions (leaf_00c91140.cpp, inlined at its
 * calls by the link) */
int nextEntryAt(lua_State *s, int index);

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
// NONMATCHING: 584 bytes for 576, 49/151 in a mini with leaf_00c91140.cpp (round 1690E, 3 compiles;
// measured again in round 1691E UNDER THE GENERAL READER (hksi_hksL_checktable through hksi_lua_type,
// any index; not the header's form: leaf_00deda10.cpp's note says why; the header's typeOf reads
// arguments only, so this body's -1 is WRONG until the reader is general):
// the -1 here is read from the top now, `top - 1 >= base` as the base tests at 0xde9f21): the type test
// (`test dl, al; jne; and cl, al; jne`), the weights' defaults (the two constants), the option, the
// number's three reads, the member store and the copy to the collector are the base's. One thing is
// left. Both lua_next sites: the base stores the
// top past the value, tests the key's tag and stores the popped top in the block that follows (the
// error's block 0xde9fbb, the loop's exit 0xdea0a8); nextEntryAt comes with the pop speculated
// (`cmove` before one store, 4 bytes each): leaf_00ddf100.cpp's residual, the library's own
// hksi_lua_next inlined before its pop was speculated.
int FUN_00de9ef0(lua_State *state)
{
    hksi_hksL_checktable(state, -1);
    HksCollector::HksGcWeights weights;
    pushNil(state);
    if (!nextEntryAt(state, -2))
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
    } while (nextEntryAt(state, -2));
    HksCollector *collector = &state->global->collector;
    collector->weights = weights;
    collector->stepFactor = collector->weights.calculateScale();
    return 0;
}
