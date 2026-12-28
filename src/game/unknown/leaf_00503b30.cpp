/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bda38.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (tlg_game_command003e4440.h) */

/* derived name: a node a look-up did not find is found or made by its name (loadifmissing.cpp) */
void loadIfMissing(Object016b9108 *&node, const Name &name);

struct Object00503b30; /* derived name */

/* derived names: the object slot 1 is handed: a name at +0x40 and a
 * reference to the node it names at +0x60 */
struct Target00503b30 { /* derived name */
    u8 unknown0[0x40];
    Name name; /* +0x40 */
    u8 unknown44[0x1c];
    Ref00503fb0<Object016b9108> node; /* +0x60 */
};

/* derived names: slot 1 of the vtable at 0x16aab38 (its pointer at
 * 0x16aab50), no storing constructor listed; the object is unused. The node
 * the target's name names, when this thread may use it and it is of the
 * node's type, else the object FUN_00d44120 finds or makes for the name in
 * the record at +0x38 of the object the pointer at 0x5938c40 holds, is put
 * in the target's reference by compare-and-swap. Class and method unknown. */
// NONMATCHING: FUN_00503b30: 430 bytes for 429, 109 of 109 instructions in the base order (round 2818S). Left:
// registers alone, in 29 instructions: the target in r15 (the base r14), the guard address r12 (r15), the node r13
// (r12), the name r14 (r13)
void FUN_00503b30(Object00503b30 *, Target00503b30 *target) /* derived name */
{
    Object016b9108 *node = findNamed<Object016b9108>(target->name, D_5939080);
    loadIfMissing(node, target->name);
    target->node.set(node);
}
