/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bda38.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (tlg_game_command003e4440.h) */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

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
// NONMATCHING: in a mini with func_00503fb0.cpp (round 2116S, one compile) the node found by its own
// class keeps the base's null test after the type walk's loop (`mov [rbp-0x38], r12; test r12, r12;
// jne` at 0x503ca5; Object016b9108 as the class loses it, 86/113). Left: the base has one empty
// store for every way without a node (0x503bd1), the build two, the walk's own end apart, since the
// two nulls are of two pointer types at the link (460 bytes against 429)
void FUN_00503b30(Object00503b30 *, Target00503b30 *target) /* derived name */
{
    Object016b9108 *node = findNamed<Object016b85e0>(target->name, D_5939080);
    if (!node)
        FUN_00d44120(D_5938c40->unknown38, &node, target->name, 0);
    target->node.set(node);
}
