/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object003319f0.h"

/* derived names: whether the object's item at +0x28 is the item of the
 * target of the record of the owner (an Object003319f0) at +0x10 of the
 * record at +0x900 of the object at +0x38 of the object the pointer at
 * 0x57c9390 holds, once FUN_002c2580 has accepted the owner with the names
 * at +0x60 of the node the record at +0x8d8 refers to and the item's own
 * name. The node is taken through a counted reference that is dropped at
 * once. */
class Node00aba610 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x60 - sizeof(Object016b9108)];
    Array05943280<Name> names60; /* +0x60 */
};

struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x10];
    Object003319f0 *unknown10; /* +0x10 */
};

struct Member057c9390_38_8d8 { /* derived name */
    u8 unknown0[0x28];
    Ref00503fb0<Object016b9108> unknown28; /* +0x28 */

    Ref00503fb0<Object016b9108> node() const /* derived name */
    {
        return unknown28;
    }
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x8d8];
    Member057c9390_38_8d8 *unknown8d8; /* +0x8d8 */
    u8 unknown8e0[0x20];
    Member057c9390_38_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

struct Object00aba610 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *unknown28; /* +0x28 */
};

int FUN_002c2580(Object003319f0 *object, const Array05943280<Name> &names,
                 const Name &name); /* derived name */

// NONMATCHING: 8/78, 259 bytes for 278. The base keeps the result in r15d (`xor r15d, r15d` at the
// entry, `mov r15d, 1; je; xor r15d, r15d` at the end: a phi of the constants reaching one return)
// and tests the node for null again after its reference is dropped (`test r13, r13` at 0xaba6d8);
// the build returns from each arm and folds the second test into the first. The early-return form
// and the result-variable form give the same bytes.
// Round 560C: the base's result is an int phi (`mov eax, r15d` at the return), the same class as
// FUN_005b0500's (one block of 0 every failure joins), with the node's re-test after the release on
// top; not compiled.
// Tried (672C): an int return: the tail still `sete` (single file, 257 bytes); reverted.
bool FUN_00aba610(const Object00aba610 *self) /* derived name */
{
    bool found = false;
    Member057c9390_38 *member = D_57c9390->unknown38;
    if (member->unknown8d8) {
        Object016b9108 *item = self->unknown28;
        Object003319f0 *owner = member->unknown900->unknown10;
        Node00aba610 *node = static_cast<Node00aba610 *>(member->unknown8d8->node().get());
        if (owner && node && FUN_002c2580(owner, node->names60, item->name)) {
            const Object00aabe40 *target = owner->record->target.get();
            found = target && target->node28.get() == item;
        }
    }
    return found;
}
