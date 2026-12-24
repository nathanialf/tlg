/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

/* derived names: the object and the property a dotted path names
 * (FUN_00cbc910, as leaf_00e73510.cpp's) */
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found);
void FUN_00e78f90(lua_State *state, const Property00e78f90 *property); /* derived name */

/* derived names: the properties of a type and of its parents, appended to
 * an array of pointers to them (FUN_00cba3b0, leaf_00cba3b0.cpp; the
 * array made in the caller with its word at +0x14 cleared, `mov dword
 * [rbp-0x6c], 0` at 0xe73f0e) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

/* derived name: an argument's string, null past the frame's top (as
 * leaf_00e73510.cpp's) */
static inline const char *stringOrNull(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* the script C function "GetObjPropsInfo" (FUN_00e77a00's registration):
 * with exactly one argument, a string: the path of a property (FUN_00cbc910)
 * whose object is found pushes the property's description (FUN_00e78f90);
 * else the string names an object, which when this thread may use it gets a
 * table of the descriptions of its type's properties under their names (the
 * properties with flag 9 left out; a property with no name's string under
 * nil). Nil for anything else. Returns 1. */
// NONMATCHING: 107/217 (84/217 before the array's lock became a store of its own, round 1786B;
// registers and one copy left, scratch-archive/b1786/log/e73d90_full1.txt) in a mini with func_00cbb000.cpp, leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp,
// leaf_00cba3b0.cpp and func_00503fb0.cpp, 827 bytes for 827 (round 1286B, 2 compiles; the TLS
// reads are the mini's general-dynamic form). With FUN_00cba3b0's body in the module the loop
// reads the array's block and count once, and the unsigned counter with the signed element
// (at(), FUN_00e78c30's form) gives the base's 32-bit counter (`movsxd rax, r13d; ...; inc r13d;
// cmp r13d, ecx; jb`). Left: registers. The base reads the found object again from its slot
// before the type (`mov rax, [rbp-0x60]` at 0xe73f19, after the array's stores) and keeps it in
// r13 before that, the block in rsi through r12 across the calls; here the found object stays in
// rbx and the block in r14.
int FUN_00e73d90(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        const char *path = stringOrNull(state, 1);
        if (path) {
            Property00e78f90 property;
            Object016b9108 *found = 0;
            const void *value = FUN_00cbc910(path, &property, &found);
            if (!value)
                found = usableNamed(Name(Name::intern(path)));
            if (found) {
                if (value) {
                    FUN_00e78f90(state, &property);
                } else {
                    Array002e2940<const Property00e78f90 *> properties;
                    FUN_00cba3b0(found->type, &properties);
                    FUN_00d91880(state, 0, 0);
                    for (unsigned i = 0; i < properties.size(); ++i) {
                        const Property00e78f90 *entry = properties.at(i);
                        if (entry->bits.unknown9)
                            continue;
                        pushString(state, entry->name14.string());
                        FUN_00e78f90(state, entry);
                        setTable(state);
                    }
                }
                return 1;
            }
        }
    }
    pushNil(state);
    return 1;
}
