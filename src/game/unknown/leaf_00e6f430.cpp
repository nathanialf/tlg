/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_files00e70120.h"
#include "tlg_game_text01342f30.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"
#include "tlg_game_array01343a80.h"

/* FUN_00e6f430: the script's "EnumerateDirectory" (the name FUN_00e705b0
 * registers it under): two new tables for a directory of the data
 * directory: the names of its directories (kind 1), then the names of its
 * files (kind 0), a texture's ".dds" or ".tga" replaced by ".tex"; each
 * stored from the index 1. derived name */
// NONMATCHING: the base's 2127 bytes and its order but for one residual, module only, in a mini
// with leaf_0139e0d0.cpp, leaf_013cba10.cpp and leaf_01342f30.cpp (round 1786B: the array's lock a
// store of its own puts the game object's load for the source after the array's two tail stores,
// as at 0xe6f4b0): both copies of the ".tex" call hand FUN_013cba10 its format here (`lea rsi`),
// the base hands none (0xe6f904, 0xe6fb1f): the link propagates the only caller's constant into
// the callee (leaf_013cba10.cpp's note). The mini's other differences are its general-dynamic TLS
// reads and alignment padding.
// Excluded by bytes: the search's last occurrence declared before its start (the two
// initial values made in the other order at 0xe6f82c).
// FORM TO REVIEW: the pattern formatted inside the listing's argument by a comma expression
// (the base loads the listing's slot before the format's call, 0xe6f503).
int FUN_00e6f430(lua_State *state) /* derived name */
{
    const char *directory = stringAtUnchecked(state, 1);
    Array002e2940<Entry00e70120> entries;
    Source00e70120 *source = D_5938c40->unknown38->unknownB8;
    void *unknown = source ? source->slot2() : 0;
    String01331840 path;
    D_5938c40->files->list(
        (FUN_01331840(&path, "%s/%s/*", D_17ac870[D_5938c40->unknownE8->name90.index].string0,
                      directory),
         path.text),
        0, &entries, unknown);
    FUN_00d91880(state, 1, 0);
    int index = 1;
    const int directories = argumentCount(state);
    for (unsigned i = 0; i < entries.size(); ++i) {
        const Entry00e70120 &entry = entries.at(i);
        if (entry.kind == 1) {
            pushString(state, entry.name.string());
            rawSetIndex(state, directories, index);
            ++index;
        }
    }
    FUN_00d91880(state, 1, 0);
    index = 1;
    const int files = argumentCount(state);
    for (unsigned i = 0; i < entries.size(); ++i) {
        const Entry00e70120 &entry = entries.at(i);
        if (entry.kind == 0) {
            Text01342f30 name;
            name.format(entry.name.string());
            if (name.endsWith(".dds") || name.endsWith(".tga")) {
                const int dot = name.findLast('.');
                if (dot >= 0) {
                    name.removeLast(name.length - dot);
                    name.append(".tex");
                }
            }
            pushString(state, name.text);
            rawSetIndex(state, files, index);
            ++index;
        }
    }
    return 2;
}
