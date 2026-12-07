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
// NONMATCHING: 54/171, 604 bytes for 644, in a mini with leaf_00cb8240.cpp (the list's filler:
// the list nocapture there), leaf_0139e0d0.cpp (currentHeapIndex), leaf_00ebf3f0.cpp and
// func_00503fb0.cpp (round 1289B). The loop is the base's: an unsigned counter with at(int) and
// pushInteger gives `lea r15d, [rcx+1]; movsxd` and the count in a stack int, the list's data read
// once before it. Left: the list's destructor (its free path) sits on the return path here, chosen
// by a flag (`mov r12b, 1` ... `test r12b, r12b`); the base frees after the guard's test, the path
// once at the function's tail (0xe76823 to 0xe76889). Single-unit 23/171, 533 bytes.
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
            for (unsigned i = 0; i < size; ++i) {
                pushInteger(state, i + 1);
                pushString(state, objects.at(i)->name.string());
                setTable(state);
            }
            return 1;
        }
    }
    pushNil(state);
    return 1;
}
