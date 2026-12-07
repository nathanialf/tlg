/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived name: a script C function: for a holder of D_5829020's type
 * (first argument) and a node (second), whether the object the node's name
 * links to (of D_582a300's type, its flag 1 at +0xac set) has an
 * instruction with its int at +0x28 set at level 0, else at level 1 (the
 * instructions' names walked through one Name, assigned per entry, as
 * FUN_00aaadc0): 1 pushed and 1 returned, else 0 */
// NONMATCHING: 1239 bytes for 1270 in a mini with func_00503fb0.cpp, leaf_00c91140.cpp,
// leaf_00c8d380.cpp, leaf_00c8c290.cpp and leaf_0139e0d0.cpp (round 1424C, 2 compiles): through the
// object's flag as the base's; left the iterator's first search of the buckets, leaf_008edad0.cpp's
// and FUN_00aaadc0's open residual (the base walks them by pointer from an entry of 0 tested after
// the loop); a static helper for the two levels is not inlined (two calls), so the base's two copies
// are two blocks here
int FUN_00aac990(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Object016b9108 *node = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &node);
    if (!node || !node->isKindOf(D_5939080))
        return 0;
    const Link00aabe40 *link = holder->links->find(node->name);
    if (!link)
        return 0;
    Object00aabe40 *target = findNamed<Object00aabe40>(link->target, D_582a300);
    if (!target || !(target->recognitionFlags & 1))
        return 0;
    if (Interest00aaadc0 *interest = holder->links->level0.find(target->name.index)) {
        NameTable<Instruction00aaadc0, 16>::Iterator each(*interest->instructions);
        Name instructionName;
        while (Instruction00aaadc0 *instruction = each.next()) {
            instructionName = instruction->name;
            if (instruction->data.unknown28) {
                pushNumber(state, 1.0f);
                return 1;
            }
        }
    }
    if (Interest00aaadc0 *interest = holder->links->level1.find(target->name.index)) {
        NameTable<Instruction00aaadc0, 16>::Iterator each(*interest->instructions);
        Name instructionName;
        while (Instruction00aaadc0 *instruction = each.next()) {
            instructionName = instruction->name;
            if (instruction->data.unknown28) {
                pushNumber(state, 1.0f);
                return 1;
            }
        }
    }
    return 0;
}
