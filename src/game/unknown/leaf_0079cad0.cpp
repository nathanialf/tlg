/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad9f8.h"

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */
extern Type00503fb0 *D_5948180; /* derived name: a component's type (leaf_00e7c590.cpp) */

/* derived name: not traced (0x7595d0, 2582 bytes) */
void FUN_007595d0(Part007595d0 *part, Context0079c700 *context, Body0077bac0 *body,
                  Object016b9108 *held);

/* derived name: the constructor (tlg_game_object016ad9f8.h): its base
 * Object00774560 is built from the name passed on (FUN_00774370), the Name,
 * the two ints and the reference cleared; then the body: the base's float
 * at +0x7c and two of its own, the Name set to "jt_ProxySamplingA", interned
 * as a copy (`xor ecx, ecx`), eight floats in one store, the reference emptied again by an
 * exchange, -1.0 at +0x160. */
Object016ad9f8::Object016ad9f8(const Name &name)
    : Object00774560(name), unknown144(0), unknown148(0)
{
    unknown7c = 0.2f;
    unknownf0 = 0.3f;
    unknown140 = 1.0f;
    namefc = Name("jt_ProxySamplingA", false);
    unknown120 = 0.0f;
    unknown124 = 4.9f;
    unknown128 = 0.0f;
    unknown12c = 1.0f;
    unknown130 = 0.0f;
    unknown134 = 0.3f;
    unknown138 = 0.0f;
    unknown13c = 1.0f;
    held158.clear();
    unknown160 = -1.0f;
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00774560 runs as a tail call. FUN_0079cbc0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ad9f8::~Object016ad9f8() {}

/* derived name: slot 14: the body put back home, then turned and moved by
 * the pose unless it is held (Object00774560::followFromHome) */
void Object016ad9f8::slot14(Pose0077bac0 *pose)
{
    followFromHome(pose);
}

/* derived name: slot 17: with no items and a held object, the body's part
 * at +0x5f50 is updated with it (FUN_007595d0); else the item picked, when
 * there is one, names a scene node, and the held reference is set to the
 * node's first component of D_5948180's type (emptied when it has none) */
// NONMATCHING: 667 bytes for 791 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp (round
// 1365C, 2 compiles; the early `if (!node) return;` the same): every instruction is the base's but
// the item's release, which the base has twice (0x79d851 for the paths that find no node, 0x79d8c9
// after the set, their tails shared) where the build has one block both reach. Next: what gives
// the unit's IR two copies of the release (two scopes or a release written in the not-found path).
// Round 1373C (no compile): a `return` inside the scope and the scope's end share one cleanup in
// clang 3.7 (CGCleanup.cpp:697 on, one block and a switch on the destination), so the early exit
// alone cannot give two; the base's two are two cleanups in the source
void Object016ad9f8::slot17(Context0079c700 *context)
{
    Body0077bac0 *body = unknown68;
    if (body->items5fe0.size() == 0 && held158.get()) {
        FUN_007595d0(&body->part5f50, context, body, held158.get());
        return;
    }
    if (body->current5ff8 == -1)
        return;
    AtomicRef0045c470<Item0079d640> item(body->items5fe0.at(body->current5ff8));
    if (Object016b85e0 *node = findNamed<Object016b85e0>(item.get()->name14, D_5939080))
        held158.set(node->findComponent(D_5948180));
}
