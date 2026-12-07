/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0092cba0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5820840; /* derived name: Object0092cba0's type */

/* derived names: the object FUN_00b5db20 hands to FUN_00b5d8d0 (the class
 * of the vtable at 0x16b6ac8 by its neighbours; not traced): two ints
 * tested, the name of a node at +0x124 and an object at +0xc0 whose int at
 * +0xd0 is set */
struct Object00b5d8d0 { /* derived name */
    u8 unknown0[0x8c];
    int unknown8c; /* +0x8c */
    int unknown90; /* +0x90 */
    u8 unknown94[0x2c];
    struct Target00b5d8d0 *target; /* +0xc0 */
    u8 unknownc8[0x5c];
    Name name; /* +0x124 */
};

struct Target00b5d8d0 { /* derived name */
    u8 unknown0[0xd0];
    int unknownd0; /* +0xd0 */
};

/* derived name: once, when +0x8c is set and +0x90 is not: the node the name
 * names, when there is one this thread may use, has slot 14 of each of its
 * children of the type at 0x5820840 called with 0 under a reference; the
 * name dropped, the target's +0xd0 set to 2 and +0x90 to 1 */
// NONMATCHING: 98/133 in a mini with func_00503fb0.cpp (562 bytes, base 561), the structure the
// base's (the child's null test into the trap pair): the loop's counter and the child swap rbx
// and r12. With kindOf(child, type) tested in place of isA the registers are the base's (130/133)
// but the found pointer's test goes to the next child and the trap pair is gone (557 bytes).
// Next: the found object live as kindOf's while only the reference tests it.
void FUN_00b5d8d0(Object00b5d8d0 *object)
{
    if (!object->unknown8c || object->unknown90)
        return;
    if (object->name.index != 0) {
        Object016b85e0 *node = findNamed<Object016b85e0>(object->name, D_5939080);
        if (node) {
            for (unsigned i = 0; i < node->childCount; ++i) {
                Object016b85e0 *child = node->childAt(i);
                if (isA(child, D_5820840)) {
                    Ref00503fb0<Object0092cba0> held(static_cast<Object0092cba0 *>(child));
                    held.get()->slot14(0);
                }
            }
        }
        object->name.release();
    }
    if (object->target)
        object->target->unknownd0 = 2;
    object->unknown90 = 1;
}
