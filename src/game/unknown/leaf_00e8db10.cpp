/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object00ced6d0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_5945fa0; /* derived name: the type of the holder's object */
extern Type00503fb0 *D_5946cb0; /* derived name: the type of the object that one refers to */

/* derived names: what the node's +0x310 points to, as far as the float at
 * +0x64 that must be above 0 before the holder's object is made */
struct Settings00e8db10 { /* derived name */
    u8 unknown0[0x64];
    float unknown64; /* +0x64 */
};

/* derived names: a node of a class over Object016b85e0 with the settings at +0x310 */
class Node00e8db10 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0xd8];
    Settings00e8db10 *settings; /* +0x310 */
};

/* derived names: the holder FUN_00e88da0 finds at +0x98 of its object, as
 * far as the counted reference at +0x80 */
struct Holder00e8db10 { /* derived name */

    Object00ced6d0 *object() const /* derived name */
    {
        return static_cast<Object00ced6d0 *>(object80.get());
    }

    u8 unknown0[0x80];
    AtomicRef0045c470<Object016b9108> object80; /* +0x80 */
};

/* derived name: once the node's settings have a value above 0 at +0x64,
 * the holder's object is made (the type at 0x5945fa0, the empty name),
 * marked and set up (+0x5c and +0x60 to 2, bit 0 of +0xac cleared), given a
 * new object of the type at 0x5946cb0 to refer to (FUN_00ced6d0) and added
 * to the node as a child under the world's write lock. Nothing when the
 * holder has one already. Called by FUN_00e88da0 (0xe88f04, 0xe88fb5). */
// NONMATCHING: single-unit the empty names keep their releases; in a mini with
// leaf_00cbc5a0.cpp and leaf_00ced6d0.cpp 587 bytes for 588, 119/140: registers only, the
// base keeps the object in rbx (and the child read before the lock there) and the unlock's zero
// in r13, this the object in r13, the zero in rbx and the child in r15
void FUN_00e8db10(Holder00e8db10 *holder, Node00e8db10 *node) /* derived name */
{
    if (node->settings->unknown64 <= 0.0f || holder->object80.get())
        return;
    holder->object80.set(static_cast<Object00ced6d0 *>(D_5945a38->object(Name(), D_5945fa0)));
    holder->object()->flags16 |= 1;
    Object00ced6d0 *object = holder->object();
    object->unknownac &= ~1;
    object->flags |= 4;
    holder->object()->set5c(2);
    holder->object()->set60(2);
    FUN_00ced6d0(holder->object(),
                 static_cast<Value00ced6d0 *>(D_5945a38->object(Name(), D_5946cb0)));
    Object00ced6d0 *child = holder->object();
    D_5938c40->world->lockWrite();
    node->addChild(child);
    D_5938c40->world->unlockWrite();
}
