/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4e70.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_string01331840.h"
#include "tlg_libc.h"

extern const Type00503fb0
    *D_581f030; /* derived name: the type "BreakableExt" (leaf_008b2860.cpp) */
extern const Type00503fb0
    *D_5832a88; /* derived name: the type "EntityGeneratorExt" (leaf_008c25c0.cpp) */

/* derived names: the name an eaten barrel is noted under: that of the first node from the given one
 * up with a "BreakableExt", or its parent's where that is one of a treasure barrel's; handed out
 * where the given node has an "EntityGeneratorExt", with the generator's number behind it where the
 * generator is of the type "SimpleIndexed" (7, leaf_008c25c0.cpp) and has one */
// NONMATCHING: 877 bytes of 877, 221 of 228 instructions in place (round 2780C, a mini): the found
// component and the list change registers in the first walk (0xb1b603 to 0xb1b654)
void FUN_00b1b5a0(Object016b85e0 *node, Name *result) /* derived name */
{
    Name name = node->name;
    for (Object016b85e0 *at = node; at; at = at->parent) {
        if (at->component(D_581f030)) {
            name = at->name;
            if (strstr(name.string(), "/barrelTreasure_01/"))
                name = at->parent->name;
            break;
        }
    }
    if (Object016b4e70 *generator = static_cast<Object016b4e70 *>(node->component(D_5832a88))) {
        if (generator->gen_type == 7 && generator->gen_param_val.size() != 0)
            *result = Name(String01331840("%s_%d", name.string(), generator->gen_param_val[0]));
        else
            *result = name;
    }
}
