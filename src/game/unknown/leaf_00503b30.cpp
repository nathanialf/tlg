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
// NONMATCHING: FUN_00503b30: 420 bytes for 429, 106 of 109 instructions in order (round 2816S). Left: the base tests the
// node the walk's loop found again (0x503ca9, 0x503cac), where this build goes past the test, and the global at
// 0x503bd9 is read in a block of its own there
void FUN_00503b30(Object00503b30 *, Target00503b30 *target) /* derived name */
{
    Object016b9108 *node = findNamedInLine<Object016b9108>(target->name, D_5939080);
    if (!node)
        FUN_00d44120(D_5938c40->unknown38, &node, target->name, 0);
    target->node.set(node);
}
