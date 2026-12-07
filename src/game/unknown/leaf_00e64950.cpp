/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bda38.h"

extern const Type00503fb0 *D_5948b00; /* derived name: a group of nodes */
extern int D_5945a14;                 /* derived name: a counter of the objects made */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);
Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial);              /* derived name */
Component00503fb0 *FUN_00e64be0(Object016b85e0 *node); /* derived name */

struct Target00e64950; /* derived name */

/* derived names: the counted object at +0x48 of the target, told of the
 * target through its slot 5 */
class Listener00e64950 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual void slot3();                        /* derived name */
    virtual void slot4();                        /* derived name */
    virtual void attach(Target00e64950 *target); /* derived name */
};

/* derived names: the component of the renderable's class the group's tree
 * holds (FUN_00e64be0), the listener held at +0xa0 */
struct Component00e64950 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x14];
    AtomicRef0045c470<Listener00e64950> listener; /* +0xa0 */
};

/* derived names: what slot 1 is handed: the node a made group is put under
 * (+0x28), the group held at +0x38, the name of the object it is copied
 * from (+0x40) and the listener (+0x48) */
struct Target00e64950 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *parent; /* +0x28 */
    u8 unknown30[0x8];
    AtomicRef0045c470<Object016b85e0> group; /* +0x38 */
    Name name;                               /* +0x40 */
    u8 unknown44[0x4];
    Listener00e64950 *listener; /* +0x48 */
};

struct Object00e64950; /* derived name */

/* derived names: slot 1 of the vtable at 0x16bdf78 (no storing constructor
 * listed); the object is unused. Without a group yet, the object the
 * target's name names (FUN_00d44120 in the record of the object at
 * 0x5938c40) is copied (FUN_00cb8ac0 with the next serial; not for a type
 * with flag 2) and the copy, when it is of the group type, held; then the
 * group is put under the target's node, its renderable component takes the
 * listener, and the listener is told. */
void FUN_00e64950(Object00e64950 *, Target00e64950 *target) /* derived name */
{
    if (!target->group.get()) {
        Object016b9108 *found;
        if (!FUN_00d44120(D_5938c40->unknown38, &found, target->name, 0))
            return;
        Object016b9108 *made = 0;
        if (found) {
            const Type00503fb0 *type = found->type;
            if (!(type->flags & 2)) {
                Object016b9108 *copy =
                    FUN_00cb8ac0(type, 1, found, __sync_add_and_fetch(&D_5945a14, 1));
                made = copy && copy->isKindOf(D_5948b00) ? copy : 0;
            }
        }
        target->group.set(static_cast<Object016b85e0 *>(made));
        if (!target->group.get())
            return;
    }
    FUN_00c55dd0(target->group.get(), target->parent, 0);
    Component00e64950 *component =
        static_cast<Component00e64950 *>(FUN_00e64be0(target->group.get()));
    component->listener.set(target->listener);
    target->listener->attach(target);
}
