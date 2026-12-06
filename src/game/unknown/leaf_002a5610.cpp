/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_counted00474a20.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_58143e0; /* derived name: the component's type (leaf_0061bf20.cpp) */

/* derived names: the component of the type D_58143e0 points to, as far as
 * its array of names at +0x68 (inside the span Component00503fb0 leaves
 * untraced, so read through a view of its own, as leaf_0061bf20.cpp's) */
struct Names002a5610 { /* derived name */
    u8 unknown0[0x68];
    Array05943280<Name> names68; /* +0x68 */
};

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it), the name of its second
 * argument is added once to the names of the node's first component of the
 * type D_58143e0 points to when it names an object of the type D_5814dc8
 * points to (or one derived from it) this thread may use. Returns 1, also
 * for any other first argument. */
// NONMATCHING: 500 bytes against 505 in a mini with func_00503fb0.cpp (round 1103E, 2 compiles), 98/137:
// the base tests the found object again after the parent walk (`test rbx, rbx; je` at 0x2a579f,
// tlg_game_node.h's findNamed) where the build threads it away; the thread flag read through a
// call in the mini (stand-in) where the base adds the TLS offset; the name's release keeps its
// index in edi from the test on (`mov edi, [rbp-0x80]; test rdi, rdi; mov rax, rdi`)
int FUN_002a5610(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 1;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    Component00503fb0 *component = node->findComponent(D_58143e0);
    if (findNamed<Object016b9108>(name, D_5814dc8))
        reinterpret_cast<Names002a5610 *>(component)->names68.addUnique(name);
    return 1;
}
