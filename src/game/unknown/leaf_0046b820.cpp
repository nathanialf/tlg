/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern const Type00503fb0 *D_57d49c0; /* derived name: the component's type (leaf_00236cb0.cpp) */
extern Type00503fb0 *D_57d4a68;       /* derived name: the component's type */

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it), its first component of the
 * type D_57d49c0 points to (or one derived from it): when that component is
 * of that type, or else of the type D_57d4a68 points to, pushes it, its
 * name's string and whether it was the second; else three nils. Returns 3. */
// NONMATCHING: mini (with func_00503fb0.cpp) 455 bytes against 453 (round 1097E, 3 compiles).
// The base makes both own-type compares first (`cmp rax, [D_57d49c0]`, then `cmp rax, [D_57d4a68]`,
// the second type read before the first walk) and then walks the parents for each; here each isA()
// compares and walks in turn, the second type read after the first walk. `isA(a) || isA(b)` with
// `!isA(a)` pushed is further off (498 bytes). Round 1103E (1 compile): a helper giving 0, 1 or -1
// with the two exact compares before the two walks gives the base's compares and walks (only
// the compares' operand order differs, `cmp rdx, rax` for `cmp rax, rdx`) but 461 bytes: the
// nil path keeps its own store of the stack top where the base shares it with the push path
// (saved as scratch-archive/e1103/leaf_0046b820.kind.cpp)
int FUN_0046b820(lua_State *state) /* derived name */
{
    if (Object016b9108 *object = nodeArgument(state)) {
        if (Object016b9108 *component =
                static_cast<Object016b85e0 *>(object)->findComponent(D_57d49c0)) {
            const bool first = isA(component, D_57d49c0);
            if (first || isA(component, D_57d4a68)) {
                FUN_00c89360(state, component);
                FUN_013aacc0(state, component->name.string(), component->name.length());
                pushBoolean(state, !first);
                return 3;
            }
        }
    }
    pushNil(state);
    pushNil(state);
    pushNil(state);
    return 3;
}
