/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016ab0c8.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57cada0; /* derived name: Object016a7a50's type */

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* derived name: the type of the object the constructor makes (the record
 * its creator FUN_0050b7f0 leaves, leaf_0050b7f0.cpp) */
extern Type00503fb0 *D_57da740;

/* derived name: the made object's class, one over the reference's (the new
 * pointer compared first after the exchange), with the making as its own
 * inline function (as Value00407ab0's, leaf_00407c50.cpp); not traced */
struct Value00510cc0 : Object016b9108 {
    static Value00510cc0 *make()
    {
        return static_cast<Value00510cc0 *>(FUN_00cbc5a0(D_5945a38, D_57da740, Name(), 0));
    }
};

/* derived name: the constructor: the base Object016aeab0 built (its
 * references cleared, its int at +0x248 3), the reference at +0x260 empty,
 * then set to an object of the type at 0x57da740 made under the empty name
 * (mode 0), and the base's "Hash" at +0x258 cleared */
Object016ab0c8::Object016ab0c8(const Name &name) : Object016aeab0(name)
{
    held260.set(Value00510cc0::make());
    unknown258 = 0;
}

/* derived names: the complete destructor of Object016ab0c8
 * (tlg_game_object016ab0c8.h): the children of the two objects at +0x238
 * and +0x240 that are of the type D_57cada0 points to are taken out of
 * them (FUN_00c57220), the last first, the index signed (`dec eax; js`,
 * then `movsxd`), the type read again at each child (0x510e4d); then the
 * reference at +0x260 is released and the base's destructor (0x822440)
 * runs. FUN_00510f80, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016ab0c8::~Object016ab0c8()
{
    if (Marked00822740 *object = held238.get())
        for (int i = object->children.size() - 1; i >= 0; --i) {
            Object016b85e0 *child = object->childAt(i);
            if (child && child->isKindOf(D_57cada0))
                FUN_00c57220(child);
        }
    if (Marked00822740 *object = held240.get())
        for (int i = object->children.size() - 1; i >= 0; --i) {
            Object016b85e0 *child = object->childAt(i);
            if (child && child->isKindOf(D_57cada0))
                FUN_00c57220(child);
        }
}
