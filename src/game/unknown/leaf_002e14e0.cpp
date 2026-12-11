/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: the length of the chain of links from
 * the link its first argument names (FUN_002e1b30; the second argument
 * whether the names are collected, the third whether the lengths count
 * negative, the fourth, when given, the value the first name is chosen by),
 * pushed; with the names collected also a list of their strings, a table
 * from 1: 2 results, else 1 */
// NONMATCHING: round 755E: clear(16) over Names is a call now (tlg_game_array.h's end), 80/248 in the module,
// 1099 bytes against 1104. Round 622D (76 of 256): the names' clear(16) was inlined here (the array a frame object, so its loads
// and stores are free to the inliner) where the base calls FUN_01344d90; its own unit (the names' release loop
// indexed, `inc ebx; cmp; jb`, as when FUN_002e1b30 is not seen at the unit stage) and the walk after the four
// values in the frame are the base's; then the registers
int FUN_002e14e0(lua_State *state)
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    long collect = 0;
    long negate = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &collect);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d080(&third, &negate);
    s64 value = 0;
    if (count >= 4) {
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8c990(&fourth, &value);
    }
    Object016c72b8 *link = 0;
    if (Object016a79b0 *object = D_57c9390->world38->object8b8) {
        if (LinkEntry002e1b30 *entry = object->links.find(name.index))
            link = entry->value;
    }
    Array05943280<Name> names;
    if (collect)
        names.clear(16);
    Walk002e1b30 walk;
    walk.collect = collect;
    walk.negate = negate;
    walk.value = value;
    walk.link = link;
    pushNumber(state, FUN_002e1b30(&walk, &names));
    if (!collect)
        return 1;
    FUN_00d91880(state, 0, 0);
    const unsigned size = names.size();
    for (unsigned i = 0; i < size; ++i) {
        pushInteger(state, i + 1);
        const NameTableEntry017ac870 &entry = D_17ac870[names.at(i).index];
        FUN_013aacc0(state, entry.string0, entry.length14);
        setTable(state);
    }
    return 2;
}
