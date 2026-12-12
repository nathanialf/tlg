/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_files00e70120.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"
#include "tlg_game_array01343a80.h"

static inline const char *patternIn(String01331840 *path, const char *directory)
{
    FUN_01331840(path, "%s//*", directory);
    return path->text;
}

/* FUN_00e70120: the script's "EnumerateDataFiles" (the name FUN_00e705b0
 * registers it under): a new table of the names of the files in the data
 * directory, stored from the index 1. derived name */
// NONMATCHING: 203/240 in a mini with leaf_0139e0d0.cpp, the base's 1039 bytes and its order (round
// 1786B: the array's lock a store of its own puts the game object's reload after the two stores of
// the array's tail, as at 0xe701b8; 197/240 before; the mini's TLS reads are general-dynamic). One
// residual, registers only: the base holds the entries' count in ecx and the stack's top in rax
// through the loop's two copies and the destructor's loop,
// this build the count in eax and the top in rcx. Excluded by bytes: `index++` in the call
// (the next index made before the call), the path declared after the array (the same code).
int FUN_00e70120(lua_State *state) /* derived name */
{
    Source00e70120 *source = D_5938c40->unknown38->unknownB8;
    void *unknown = source ? source->slot2() : 0;
    String01331840 path;
    Array002e2940<Entry00e70120> entries;
    D_5938c40->files->list(patternIn(&path, D_17ac870[D_5938c40->unknownE8->name90.index].string0),
                           1, &entries, unknown);
    FUN_00d91880(state, 1, 0);
    int index = 1;
    const int table = argumentCount(state);
    for (unsigned i = 0; i < entries.size(); ++i) {
        const Entry00e70120 &entry = entries.at(i);
        if (entry.kind == 0) {
            pushString(state, entry.name.string());
            rawSetIndex(state, table, index);
            ++index;
        }
    }
    return 1;
}
