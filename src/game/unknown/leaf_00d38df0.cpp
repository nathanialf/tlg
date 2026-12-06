/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_creation.h"

/* derived names: the member at +0xa8 of the object the pointer at
 * 0x5938c40 holds (FUN_013a6880 passes it): two arrays of references to
 * objects at +0x220 and +0x238; the rest is not traced */
struct Member05938c40_a8 { /* derived name */
    u8 unknown0[0x220];
    Array00906610 objects220; /* +0x220 */
    Array00906610 objects238; /* +0x238 */
};

/* the types whose objects are visited first */
extern Type059458a8 *D_5948ef0; /* derived name */
extern Type059458a8 *D_598cf38; /* derived name */

/* the objects of a type each handed to a function with a context, while
 * it answers non-zero (0xcb8790, not written) */
typedef int (*Visit00cb8790)(Object016b9108 *object, void *context);       /* derived name */
void FUN_00cb8790(Type059458a8 *type, Visit00cb8790 visit, void *context); /* derived name */

class Object00d41770;
class Object00d417d0;
int FUN_00d41770(Object00d41770 *self); /* derived name; leaf_00d41770.cpp */
int FUN_00d417d0(Object00d417d0 *self); /* derived name; leaf_00d417d0.cpp */

void FUN_00d4db60(Counted00906610 *object);            /* derived name; not written */
void FUN_00d501d0(Counted00906610 *object, int value); /* derived name; not written */

/* derived name: FUN_00d4db60 given the object when its +0x18c is clear;
 * whether it was */
static inline int start(Counted00906610 *object)
{
    if (object->unknown18c)
        return 0;
    FUN_00d4db60(object);
    return 1;
}

/* derived name: the objects of the two types visited (FUN_00d41770,
 * FUN_00d417d0), then FUN_00d4db60 given the first object of the two arrays,
 * in order, whose +0x18c is clear, and FUN_00d501d0 each object of the
 * second array with flag 0x40000, or with neither of 0x101 and a +0x28 whose
 * +0x21c is set */
void FUN_00d38df0(Member05938c40_a8 *member) /* derived name */
{
    FUN_00cb8790(D_5948ef0, reinterpret_cast<Visit00cb8790>(FUN_00d41770), 0);
    FUN_00cb8790(D_598cf38, reinterpret_cast<Visit00cb8790>(FUN_00d417d0), 0);
    int done = 0;
    for (const Ref00503fb0<Counted00906610> *it = member->objects238.begin(),
                                            *last = member->objects238.end();
         it != last; ++it) {
        Counted00906610 *object = it->get();
        done = done || start(object);
    }
    for (const Ref00503fb0<Counted00906610> *it = member->objects220.begin(),
                                            *last = member->objects220.end();
         it != last; ++it) {
        Counted00906610 *object = it->get();
        done = done || start(object);
        u32 flags = object->flags38;
        if ((flags & 0x40000) ||
            (!(flags & 0x101) && object->unknown28 && object->unknown28->unknown21c))
            FUN_00d501d0(object, 0);
    }
}
