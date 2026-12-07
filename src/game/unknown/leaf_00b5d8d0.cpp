/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object0092cba0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5820840; /* derived name: Object0092cba0's type */

/* derived names: the object FUN_00b5db20 hands to FUN_00b5d170 and
 * FUN_00b5d8d0 (the class of the vtable at 0x16b6ac8 by its neighbours; not
 * traced), a component of a node: the node that holds it at +0x28 (as
 * tlg_game_node.h's Component00503fb0 reads it), a name at +0x70 (a field of
 * this class: the component of AreaFx's type holds a list's count at its
 * +0x70, FUN_0075e950), two ints tested, the name of the parent at +0x120,
 * the name of a node at +0x124 and an object at +0xc0 whose int at +0xd0 is
 * set */
struct Object00b5d8d0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x40];
    Name name70; /* +0x70 */
    u8 unknown74[0x18];
    int unknown8c; /* +0x8c */
    int unknown90; /* +0x90 */
    u8 unknown94[0x2c];
    struct Target00b5d8d0 *target; /* +0xc0 */
    u8 unknownc8[0x58];
    Name parentName; /* +0x120 */
    Name name124;    /* +0x124 */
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
    if (object->name124.index != 0) {
        Object016b85e0 *node = findNamed<Object016b85e0>(object->name124, D_5939080);
        if (node) {
            for (unsigned i = 0; i < node->childCount; ++i) {
                Object016b85e0 *child = node->childAt(i);
                if (isA(child, D_5820840)) {
                    Ref00503fb0<Object0092cba0> held(static_cast<Object0092cba0 *>(child));
                    held.get()->slot14(0);
                }
            }
        }
        object->name124.release();
    }
    if (object->target)
        object->target->unknownd0 = 2;
    object->unknown90 = 1;
}

extern const char D_15adfac[22]; /* derived name: the first message's name */
extern const char D_15adfc2[5];  /* derived name: the parent's name */
extern const char D_15adfc7[20]; /* derived name: the second message's name */

/* derived names: posts the first message (its name a static made once, the
 * object's own name and the name at +0x70, copied first and released at
 * the end); with a parent's name at +0x120 a node of D_5939080's type is
 * made under the empty name, marked (flag 1 at +0x16), put under the node
 * the name D_15adfc2 names at the point +0x120 of this object's node, given
 * the flag 0x40 at +0x24, its name kept at +0x124 and the second message
 * posted with it; +0x8c set last. The second message's dispatcher is read
 * before its name is made (0xb5d488, before FUN_013bad90) and the name is a
 * local copied into post() (released twice at 0xb5d602 and 0xb5d614), as
 * FUN_00333580 reads its dispatcher first */
// NONMATCHING: module-only (round 1471D): in a mini with func_00503fb0.cpp and leaf_00cbc5a0.cpp 190/332, 1381
// bytes against 1383, every block the base's. Left: the copies' `shl` of each name's index one place later than
// the base's before each `lock inc` (the class FUN_00b5d6e0's note names), and in the second message the
// registers of its three names (the base keeps the event's index in r15d and its offset in [rbp-0x88], the
// parent name's index in r14d; this build swaps them and spills the parent name's index)
void FUN_00b5d170(Object00b5d8d0 *self)
{
    static Name D_5834418(D_15adfac, false);
    Name a = D_5834418;
    Name b = self->name;
    Name c = self->name70;
    D_5938c40->links->send(a, b, c);
    if (self->parentName.index) {
        Object016b85e0 *object =
            static_cast<Object016b85e0 *>(D_5945a38->object(Name(), D_5939080));
        if (object) {
            object->flags16 |= 1;
            Object016b85e0 *parent = findNamed<Object016b85e0>(Name(D_15adfc2, false), D_5939080);
            if (parent) {
                FUN_00c55dd0(object, parent, 0);
                FUN_00c57c10(object, &self->node->unknown120);
                object->unknown24 |= 0x40;
                self->name124 = object->name;
                Dispatcher00c644d0 *links = D_5938c40->links;
                const Name event(D_15adfc7, false);
                links->post(event, object->name, self->parentName);
            }
        }
    }
    self->unknown8c = 1;
}
