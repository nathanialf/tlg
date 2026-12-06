/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: 1633 bytes, not traced: under the node's lock (+0x30) its
 * component of the type D_57cb0a8 points to, given the two names and the
 * number */
void FUN_00314a60(Object016b85e0 *node, const Name &first, const Name &second,
                  float value); /* derived name */

/* derived names: a script C function: for a condor (first argument, the
 * type D_57cc6c8 points to), reads a number (FUN_00c8d380) and two names
 * (FUN_00c91140) and hands them to FUN_00314a60 with the condor's scene node
 * (+0x28). Returns 0 without a condor, else 1. */
// NONMATCHING: mini with func_00503fb0.cpp, leaf_00c91140.cpp and leaf_00c8d380.cpp 101/121
// (571 bytes against 565): each name's release reads the index again after the `lock xadd`
// (the base keeps it in edi: the names do not escape there, so FUN_00314a60, 1633 bytes and
// unwritten, takes them nocapture in the base's link), and the number is loaded before the
// node for the call (0x315259).
int FUN_003150d0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    float value = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &value);
    Name first;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &first);
    Name last;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c91140(&fourth, &last);
    FUN_00314a60(static_cast<Object016b85e0 *>(condor->unknown28), first, last, value);
    return 1;
}
