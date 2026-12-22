/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_files00e70120.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_text01342f30.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"
#include "tlg_game_array01343a80.h"

/* derived name: the pattern that lists a directory of the data directory,
 * made while the listing's arguments are (the listing's slot is read before
 * the text is formatted, 0xe6f503) */
static String01331840 filesPattern(const char *directory)
{
    String01331840 pattern("%s/%s/*", D_17ac870[D_5938c40->unknownE8->name90.index].string0,
                           directory);
    return pattern;
}

/* FUN_00e6f430: the script's "EnumerateDirectory" (the name FUN_00e705b0
 * registers it under): two new tables for a directory of the data
 * directory: the names of its directories (kind 1), then the names of its
 * files (kind 0), a texture's ".dds" or ".tga" replaced by ".tex"; each
 * stored from the index 1. derived name */
int FUN_00e6f430(lua_State *state) /* derived name */
{
    const char *directory = stringAtUnchecked(state, 1);
    Array002e2940<Entry00e70120> entries;
    Source00e70120 *source = D_5938c40->unknown38->unknownB8;
    void *unknown = source ? source->slot2() : 0;
    D_5938c40->files->list(filesPattern(directory).text, 0, &entries, unknown);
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
