/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived names: the nodes found from `node` under the names
 * (leaf_00abb6d0.cpp), and its twin; their bodies are not written */
void FUN_0075f7e0(Object016b85e0 *node, const Array01343a80<Name> &names,
                  Array01343a80<Object016b85e0 *> &found);
void FUN_00760080(Object016b85e0 *node, const Array01343a80<Name> &names,
                  Array01343a80<Object016b85e0 *> &found);

/* the object as a node when its type is the node's (cookbook 16862: the
 * walk's flag and the `cmovne r14, r12` at 0x7d76e9 and 0x7d7a19) */
static inline Object016b85e0 *castNode(Object016b9108 *object) /* derived name */
{
    return object->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(object) : 0;
}

/* derived name: a script C function: for a node (first argument) and a
 * list of names (second), the nodes FUN_0075f7e0 finds, returned as a table
 * numbered from 1; 0 results without the node. */
// NONMATCHING: 40/205, 811 bytes against 809 (FUN_007d7950: 41/205, 811 against 811), in a mini with
// argumentreader00c8c290.cpp, func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round
// 1739E, 1 compile for both). The frame, the cast's flag and cmov, the names' reader with the split
// load, both arrays and the table's loop body are the base's. Left: (1) the base reads the found
// nodes' count and block ONCE before the loop (`mov r12d, [rbp-0xa8]` at 0x7d77c4, `mov r14,
// [rbp-0xb0]`) and ends the loop `cmp r12d, r15d; jne`, where this build reads both again at each
// pass (`cmp r14d, [rbp-0xa8]; jb`): the array's address is given to FUN_0075f7e0 / FUN_00760080,
// whose bodies are not written, and the link knows from them that it is not kept
// (leaf_00abb6d0.cpp's note is the same question); (2) the second walk repeats the first's compare
// of the object's own type here (`cmp rdx, rcx; je` before the loop), where the base enters it at
// the parent's load (0x7d76d0).
int FUN_007d7620(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = castNode(object);
    Array01343a80<Name> names;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_01348360(&second, state, &names, second.index, second.unknown14, 0);
    Array01343a80<Object016b85e0 *> found;
    FUN_0075f7e0(node, names, found);
    FUN_00d91880(state, 0, 0);
    for (unsigned i = 0; i < found.size(); ++i) {
        pushNumber(state, (int)(i + 1));
        FUN_00c89360(state, found.at(i));
        setTable(state);
    }
    return 1;
}

/* derived name: the same over FUN_00760080's nodes. */
// NONMATCHING: the note above FUN_007d7620
int FUN_007d7950(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = castNode(object);
    Array01343a80<Name> names;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_01348360(&second, state, &names, second.index, second.unknown14, 0);
    Array01343a80<Object016b85e0 *> found;
    FUN_00760080(node, names, found);
    FUN_00d91880(state, 0, 0);
    for (unsigned i = 0; i < found.size(); ++i) {
        pushNumber(state, (int)(i + 1));
        FUN_00c89360(state, found.at(i));
        setTable(state);
    }
    return 1;
}
