/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_registry00cb8240.h"
#include "tlg_game_type.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "Class" (FUN_00e77a00 registers it,
 * as leaf_00e778e0.cpp's siblings): with exactly one argument naming a
 * type, a list of the type's objects is made (FUN_00cb8240, as
 * leaf_00e9a930.cpp's) and pushed as a new table of their names (the
 * strings, from 1); nil is pushed for any other count or a name of no type.
 * Returns 1. */
// NONMATCHING: 535 bytes for 644, 27/171 single-unit (round 1263B, 2 compiles; the list's data read
// once before the loop, as the base's `mov rsi, [rbp-0x60]` at 0xe76719). Left: (1) the list's
// constructor (its heap from the thread's record, 0xe766c8) and destructor (0xe76827) are calls
// single-unit, inlined in the base. Round 1267B, a mini with currentHeapIndex's home
// (leaf_0139e0d0.cpp) and func_00503fb0.cpp: 26/171, 567 bytes: the heap index is read inline
// there (a TLS access) but the destructor (the base's free path, 0xe76827 to 0xe76889, its tail
// after the return) stays a call; (2) the base keeps
// the counter 32-bit with a `movsxd` per element and the count in a stack int (`cmp [rbp-0x64],
// r15d`), the build widens the counter to 64 bits.
int FUN_00e76610(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 1) {
        Name name = nameArgument(state, 1);
        if (Type00503fb0 *type = D_5945a38->type(name)) {
            Array01343a80<Object016b9108 *> objects;
            FUN_00cb8240(reinterpret_cast<Registry00cb8240 *>(type), &objects);
            const unsigned size = objects.size();
            FUN_00d91880(state, size, size);
            Object016b9108 *const *items = objects.begin();
            for (int i = 0; i < size; ++i) {
                pushInteger(state, i + 1);
                pushString(state, items[i]->name.string());
                setTable(state);
            }
            return 1;
        }
    }
    pushNil(state);
    return 1;
}
