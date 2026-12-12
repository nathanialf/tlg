/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00d7f0e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"

/* derived names: the objects the second array holds (counted, derived from
 * the root class); not traced. Each array's destructor over its kind is
 * this unit's alone and has one caller, so the link inlines both in the
 * destructor below, as the base shows (no call to 0x134f620 for them) */
class Element268016baba8 : public Object016b9108
{
};

/* derived names: the class whose vtable is at 0x16baba8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d7dd00
 * and its destructor FUN_00d7e240), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down (a counted
 * reference at +0x248, two arrays of them at +0x250 and +0x268, another
 * reference at +0x280). */
class Object016baba8 : public Object016b85e0 /* derived name */
{
  public:
    Object016baba8(const Name &name);
    virtual ~Object016baba8();

  private:
    int flags;                              /* +0x238: registered */
    float falloff;                          /* +0x23c: registered */
    int unknown240;                         /* +0x240 */
    int prio;                               /* +0x244: registered */
    Ref00503fb0<Object016b9108> WindBreeze; /* +0x248: registered */
    /* the two arrays with their locks (tlg_game_array01343a80.h): each
     * lock's word a store of its own after the allocator's index (+0x264 at
     * 0xd7dd9b, +0x27c at 0xd7ddd0), as the other emitters' array at +0x268 */
    Array01343a80<Ref00503fb0<Counted00d7f0e0>> WindType;    /* +0x250: registered */
    Array01343a80<Ref00503fb0<Element268016baba8>> array268; /* +0x268 */
    Ref00503fb0<Object016b9108> held280;                     /* +0x280 */
    int debugShow; /* +0x288: registered (kind 0, a 4-byte store) */
};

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
 * NONMATCHING: 258/270, 1341 bytes = base, in a module with
 * leaf_0139e0d0.cpp, leaf_00cbc5a0.cpp and func_00c14bc0.cpp (round 1788B).
 * The append is the array's push, its instance this file's (FUN_00d7f0e0,
 * not inlined: four calls at a cost of 225): with it in this unit the
 * stage before the link knows the push leaves the reference alone, so the
 * release after each append reads the count through the address the raise
 * formed (`cmp dword [r13], 0xdeadc0de` at 0xd7de50 and 0xd7df1e), as in
 * the base. Left: (1) the Names' and the references' frame slots in the
 * other order (the base: Name at -0x40, reference at -0x38; -0x50 and
 * -0x48 for the second). A reference made in the call's own full
 * expression gives the base's slot order but keeps the Name's release; a
 * named reference released by hand keeps two releases at the end; the
 * reference and the cast in the append's own full expression: 64/293,
 * 1479 bytes (round 1786B).
 */
Object016baba8::Object016baba8(const Name &name)
    : Object016b85e0(name), flags(0), falloff(1.0f), unknown240(0), prio(20), debugShow(0)
{
    Counted00d7f0e0 *type =
        static_cast<Counted00d7f0e0 *>(FUN_00cbc5a0(D_5945a38, D_598a050, Name(), 0));
    WindType.push(Ref00503fb0<Counted00d7f0e0>(type));
    type = static_cast<Counted00d7f0e0 *>(FUN_00cbc5a0(D_5945a38, D_598a050, Name(), 0));
    WindType.push(Ref00503fb0<Counted00d7f0e0>(type));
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
    Object016b85e0::slot7();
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
