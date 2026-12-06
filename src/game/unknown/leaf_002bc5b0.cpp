/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a7ff8.h"
#include "tlg_game_object016b85e0.h"

void FUN_002bc7f0(Object016a7ff8 *object); /* derived name; not traced */

inline void Object016a7ff8::reset(unsigned capacity)
{
    unknown24 = 0;
    unknown28 = 0;
    unknown2c = 0;
    array30.clear(capacity);
    held48.clear();
    unknown50 = 0;
    unknown54 = 0;
    name58 = Name();
}

/* the base built from the name, the fields empty, the array given room
 * for 10, the two vectors set (one 32-byte store from the constant at
 * 0x14e33c0) */
Object016a7ff8::Object016a7ff8(const Name &name) : Object016b9108(name)
{
    reset(10);
    unknown60 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown70 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    node80 = 0;
}

/* the complete destructor: the object handed to FUN_002bc7f0, the fields
 * empty, the array given its block back, +0x80 cleared; then the members
 * and the base released. FUN_002bca60, slot 1, is the deleting one. */
Object016a7ff8::~Object016a7ff8()
{
    FUN_002bc7f0(this);
    reset(0);
    node80 = 0;
}

/* derived names: the node a sensor is set up with: a child of the object's
 * holder whose type is D_57cb390's and whose name is the second name
 * (`cmp eax, [r13+0x210]` at 0x2bcb20); a set int at +0x280 refuses it, the
 * sensor sets bit 1 and clears bit 2 of +0x288 and gives it the target's
 * name at +0x298 */
class Node002bca80 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x48];
    int unknown280; /* +0x280 */
    u8 unknown284[0x4];
    int flags288; /* +0x288 */
    u8 unknown28c[0xc];
    Name name298; /* +0x298 */
};

/* derived name: the object a sensor works for: its holder at +0x308 (the
 * holder of Object003319f0, tlg_game_object003319f0.h) */
class Owner002bca80 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x2e4];
    Holder003319f0 *holder; /* +0x308 */
};

extern Type00503fb0 *D_57cb390; /* derived name: the type of the node a sensor is set up with */

/* derived names: the sensor stopped (FUN_002bc7f0), then, when both objects
 * are given, both names are set and the object's holder has a node of
 * D_57cb390's type under the second name that is not refused, set up: the
 * target held, the two numbers, the first name, the target's vector at
 * +0x120, the node flagged and given the target's name */
// NONMATCHING: 643 bytes as the base, 7 instructions apart in a module with func_00503fb0.cpp
// (isKindOf inlined by the link; single-unit it stays a call): the child loop holds the type in rdi
// and the index in esi where the base has rsi and edi (allocation order of the two loop values).
void FUN_002bca80(Object016a7ff8 *sensor, Object016b9108 *object, Object016b9108 *target,
                  float unknown1, float unknown2, const Name *name1, const Name *name2)
{
    FUN_002bc7f0(sensor);
    if (!object || !target || !name1->index || !name2->index)
        return;
    Array05943280<Object016b85e0 *> &children =
        static_cast<Owner002bca80 *>(object)->holder->children;
    Node002bca80 *node = 0;
    for (unsigned i = 0; i < children.size(); ++i) {
        Object016b85e0 *child = children.at(i);
        if (child->isKindOf(D_57cb390) && *name2 == child->name210) {
            node = static_cast<Node002bca80 *>(child);
            break;
        }
    }
    if (!node || node->unknown280)
        return;
    Object016b85e0 *soldier = static_cast<Object016b85e0 *>(target);
    sensor->unknown2c = 0;
    sensor->held48.set(soldier);
    sensor->unknown24 = 1;
    sensor->unknown50 = unknown1;
    sensor->unknown54 = unknown2;
    sensor->name58 = *name1;
    sensor->unknown60 = soldier->unknown120;
    sensor->unknown70 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    sensor->node80 = node;
    sensor->node80->flags288 |= 2;
    sensor->node80->flags288 &= ~4;
    sensor->node80->name298 = sensor->target()->name;
}
