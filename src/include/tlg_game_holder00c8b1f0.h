/* src/include/tlg_game_holder00c8b1f0.h: the request a script's "Load"
 * makes for a resource and its callback (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_HOLDER00C8B1F0_H
#define TLG_GAME_HOLDER00C8B1F0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a request, 0x18 bytes from operator new (FUN_00e6fc90,
 * 0xe6fd68): its number at +0x0, handed to the script, the registry
 * reference of the script's function at +0x4, a counted reference to the
 * loaded object at +0x8 and an int at +0x10 set when the reference is given
 * (FUN_00c8b1f0); FUN_00e6fc90 fills it field by field after the reference's
 * own empty construction (`mov qword [r10+8], 0` before the function's
 * store at 0xe6fd75). */
struct Holder00c8b1f0 {                         /* derived name */
    int id;                                     /* +0x0 */
    int function;                               /* +0x4 */
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    int unknown10;                              /* +0x10 */
};

/* derived name: the class of the value given, over the holder's (the value
 * compared first, `cmp rdi, rbx`); not traced */
class Value00c8b1f0 : public Object016b9108 /* derived name */
{
};

/* derived name: the request's callback (leaf_00c8b1f0.cpp) */
void FUN_00c8b1f0(Value00c8b1f0 *value, Holder00c8b1f0 *holder);

#endif
