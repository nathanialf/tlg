/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_type.h"

/* derived names: the node's next child whose type is `type` or derives from
 * it (tlg_game_object016b85e0.h), under the world's reader lock: from the
 * cursor's index on, the cursor left after the child found */
// NONMATCHING: module-only (isKindOf is func_00503fb0.cpp's, inlined at the link): in a mini with
// func_00503fb0.cpp 30/62, 201 bytes for 198; the base reads the child again at the found block
// (`mov r12, [rcx+rsi*8]` at 0xc57903, after the cursor's store or with the array kept), this build
// keeps the child the type test read (`mov r12, rdi`). Two compiles; matched callers FUN_002c4210,
// FUN_00d85c60, FUN_0087acf0, FUN_00670920, FUN_01358440 still call it and compare equal.
Object016b85e0 *FUN_00c57870(Object016b85e0 *node, const Type00503fb0 *type, int *cursor)
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = 0;
    for (unsigned i = cursor ? *cursor : 0; i < node->children.size(); ++i) {
        if (isKindOf(node->childAt(i)->type, type)) {
            if (cursor)
                *cursor = i + 1;
            found = node->childAt(i);
            break;
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}
