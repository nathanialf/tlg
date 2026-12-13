/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016baba8.h"

/* the object the wind emitter's constructor calls under the world's reader
 * lock, as FUN_0092c9d0 does (leaf_0092c9d0.cpp); not traced */
int FUN_00c569b0(Object016b85e0 *node, int value); /* derived name */

/* the type registers as "WindEmitter" (FUN_00d7cdd0 at 0xd7db4c: 0x290
 * bytes, parent Entity; the registered fields are named above). The
 * constructor (FUN_00d7dd00): the fields cleared, two wind types made under
 * the empty name and appended (the push, FUN_00d7f0e0), each set field by field (the
 * array and the element read again at every statement: 0xd7df94 to
 * 0xd7e11e), then the node placed and scaled, its slot 7 run and the call
 * made under the world's reader lock.
 *
 * The append is the array's push, its instance this file's (FUN_00d7f0e0,
 * not inlined: four calls at a cost of 225): with it in this unit the
 * stage before the link knows the push leaves the reference and the empty
 * Name alone, so the release after each append reads the count through the
 * address the raise formed (`cmp dword [r13], 0xdeadc0de` at 0xd7de50 and
 * 0xd7df1e) and the Name's release folds away. Each type is made in the
 * append's own full expression: the reference's temporary is made before
 * the Name inside its initialiser, the frame's order (the reference at
 * -0x38, the Name at -0x40; -0x48 and -0x50 for the second). Equal in a
 * module with leaf_0139e0d0.cpp, leaf_00cbc5a0.cpp, func_00c14bc0.cpp and
 * leaf_01331c10.cpp (round 1790B).
 */
Object016baba8::Object016baba8(const Name &name)
    : Object016b85e0(name), flags(0), falloff(1.0f), unknown240(0), prio(20), debugShow(0)
{
    WindType.push(Ref00503fb0<Counted00d7f0e0>(
        static_cast<Counted00d7f0e0 *>(FUN_00cbc5a0(D_5945a38, D_598a050, Name(), 0))));
    WindType.push(Ref00503fb0<Counted00d7f0e0>(
        static_cast<Counted00d7f0e0 *>(FUN_00cbc5a0(D_5945a38, D_598a050, Name(), 0))));
    WindType[0].get()->intervalMin = 3.0f;
    WindType[0].get()->intervalMax = 4.0f;
    WindType[0].get()->intensity = 0.7f;
    WindType[0].get()->turbulence = 1.3f;
    WindType[0].get()->interpolation = 6.0f;
    WindType[0].get()->wave1 = WindWave{2.9f, {0.5f, 0.42f}, {-0.3f, -0.3f}};
    WindType[0].get()->wave2 = WindWave{0.19f, {1.83f, 2.26f}, {5.58f, 5.34f}};
    WindType[0].get()->wireColor = Color00c8abb0(200, 120, 120, 255, 1.0f);
    WindType[0].get()->moveVector = Float4A(0.0f, 0.0f, 3.0f, 1.0f);
    WindType[1].get()->intervalMin = 7.0f;
    WindType[1].get()->intervalMax = 10.0f;
    WindType[1].get()->intensity = 1.2f;
    WindType[1].get()->turbulence = 1.3f;
    WindType[1].get()->interpolation = 0.1f;
    WindType[1].get()->wave1 = WindWave{4.0f, {0.29f, 0.32f}, {-0.1f, -0.1f}};
    WindType[1].get()->wave2 = WindWave{0.65f, {1.17f, 1.27f}, {2.35f, 2.15f}};
    WindType[1].get()->wireColor = Color00c8abb0(120, 120, 200, 255, 1.0f);
    WindType[1].get()->moveVector = Float4A(0.0f, 0.0f, 4.5f, 1.0f);
    setPosition(Float4A(0.0f, 5.0f, 0.0f, 1.0f));
    setScale(Float4A(30.0f, 10.0f, 30.0f, 1.0f));
    Object016b85e0::flags |= 4;
    /* the entity's own slot 7, called directly (0xd7e1b9: `call 0xc59010`;
     * the class does not override it) */
    Object016b85e0::FUN_00c59010();
    D_5938c40->world->lockRead();
    FUN_00c569b0(this, 0);
    D_5938c40->world->unlockRead();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_00c55550 runs
 * as a tail call. FUN_00d7e570, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016baba8::~Object016baba8() {}
