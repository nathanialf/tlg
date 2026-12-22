/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_referenced.h"

/* derived names: slot 6 of four vtables (its pointer at 0x16be750,
 * 0x16be938, 0x16be990 and 0x16c9f80: a base class's method): 0 when
 * the argument's index at +0xc is below the count at +0x30; otherwise clears
 * the flag at +0x3c and, when the body id the index selects in the array at
 * +0x34 is not 0x7fffffff (the invalid id), sets it to whether that body is
 * valid in the world the index selects in the array of 0x720-byte worlds at
 * +0x38 of the object's pointer at +0x28 and is in its broad phase; 1 (0 for the first case: an int, `mov eax, 1`).
 * The class is tlg_game_object00eb2af0.h's (updateValid). */
int Object00eb2af0::updateValid(const Argument00eb2af0 *argument) /* derived name */
{
    if (argument->index < unknown30) {
        return 0;
    }
    unknown3c = false;
    int bodyId = bodyIds[argument->index].value;
    if (bodyId != 0x7fffffff) {
        hknpWorld &world = record28->world[argument->index];
        unknown3c =
            world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1);
    }
    return 1;
}

/* derived names: slot 2 of the same four vtables: 0 when a body id below the
 * count at +0x30 is not the invalid id, or when an id from the count up to
 * one is (the first id, tested when the count is 0: `cmp dword [rdi +
 * 0x34], 0x7fffffff` after the loop); 1 otherwise. */
int Object00eb2af0::hasNoBody() /* derived name */
{
    for (unsigned i = 0; i < unknown30; ++i) {
        if (bodyIds[i].value != 0x7fffffff)
            return 0;
    }
    for (unsigned i = unknown30; i < 1; ++i) {
        if (bodyIds[i].value == 0x7fffffff)
            return 0;
    }
    return 1;
}

/* derived names: slot 8 of the class whose vtable is 0x16be8f8 (constructed
 * by FUN_00eb2af0): 0 when the argument's index at +0xc is below the
 * count at +0x30; otherwise false when its body id is the invalid one, else whether that
 * body is valid in the index's world and is in its broad phase (the test
 * FUN_00eb2f70 stores at +0x3c). */
int Object00eb2af0::isValid(const Argument00eb2af0 *argument) const /* derived name */
{
    if (argument->index < unknown30) {
        return 0;
    }
    bool valid = false;
    int bodyId = bodyIds[argument->index].value;
    if (bodyId != 0x7fffffff) {
        hknpWorld &world = record28->world[argument->index];
        valid =
            world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1);
    }
    return valid;
}

/* derived names: the second base of the class below, at +0x40: a referenced
 * object (slots 2 to 4 of the vtable at 0x16c9fa8 are hkReferencedObject's
 * 0x270, 0x42d0 and 0x69a0) with three slots of its own (0x58a0, and two the
 * class leaves empty). Not traced further. */
class Interface016c9f40 : public hkReferencedObject /* derived name */
{
  public:
    virtual void slot5(); /* derived name; 0x58a0, not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
};

/* derived names: the object the class below holds at +0x50: a counted
 * object of the physics library with a body of its own, its id and its
 * world (0xeb0fd5, 0xeb0fd9) */
class HeldBody016c9f40 : public Referenced00eaaec0 /* derived name */
{
  public:
    int bodyId; /* +0xc */
    u8 unknown10[0x8];
    hknpWorld *world; /* +0x18 */
};

/* derived names: the class whose vtables are at 0x16c9f40
 * (config/vtables.derived.base.txt: the address points 0x16c9f50 and, for the
 * base at +0x40, 0x16c9fa8), 0x68 bytes, over the physics object of
 * tlg_game_object00eb2af0.h. Its destructor releases the object at +0x60,
 * then the one at +0x50, whose body id (the one after the base's count at
 * +0x30) becomes the invalid id, and sets the word at +0x58 to 0xffff; the
 * base's destructor (0xeb2af0) follows. FUN_00eaffe0 is the complete
 * destructor, FUN_00eb0180 the deleting one (the reference-counted classes'
 * delete, at the recorded size or 0x68), FUN_00eb00b0 and FUN_00eb0280 the
 * two entered through the base at +0x40. Slots 2, 4, 7
 * and 8 (0xeb0290, 0xeb02f0, 0xeb0840, 0xeb0f20) override the base's. */
class Object016c9f40 : public Object00eb2af0, public Interface016c9f40 /* derived name */
{
  public:
    inline virtual ~Object016c9f40();
    virtual int hasNoBody();                             /* 0xeb0290 */
    virtual void slot4();                                /* derived name; 0xeb02f0, not traced */
    virtual int slot7(const Argument00eb2af0 *argument); /* derived name; 0xeb0840, not traced */
    virtual int isValid(const Argument00eb2af0 *argument) const; /* 0xeb0f20 */

    /* the reference-counted classes' delete (freeReferencedObject: the
     * thread's router read before the size). */
    // NONMATCHING: FUN_00eb0280 (the deleting destructor's thunk): it takes the deleting destructor's
    // body (252 bytes) where the base's jumps to it (9 bytes): its inline cost is under the hinted
    // threshold here and over it in the base (FUN_00eb0180 itself equal, round 1566D).
    // Round 1664E, one compile: the destructor defined in the class body without the keyword (no
    // inline hint: clang's CodeGenFunction.cpp line 633 gives the hint to a declaration that says
    // inline) inlines nothing (D1 5 bytes, D0 75, both thunks calls): excluded, so the hint is the
    // base's. The unit's own bitcode has the thunk inlined at the unit stage (linkonce_odr, no
    // single-use bonus). The base inlines the complete destructor into its thunk (0xeb00b0) and not
    // the deleting one: its limit lies between the two costs, which differ only by the delete's part
    // (four loads, the size's shift, compare and select, one indirect call).
    static void operator delete(void *object, unsigned long numBytes)
    {
        freeReferencedObject(object, numBytes);
    }

  private:
    HeldBody016c9f40 *unknown50;   /* +0x50 */
    u16 unknown58;                 /* +0x58 */
    Referenced00eaaec0 *unknown60; /* +0x60 */
};

/* The destructor is an inline function, declared so in the class (slot 2 is
 * then the key function) and defined after it: the deleting destructor
 * (0xeb0180) and the thunk of the complete one (0xeb00b0) each hold its body,
 * and the deleting one's thunk (0xeb0280) jumps to it. */
inline Object016c9f40::~Object016c9f40()
{
    if (unknown60) {
        unknown60->removeReference();
    }
    if (unknown50) {
        unknown50->removeReference();
        bodyIds[unknown30].value = 0x7fffffff;
    }
    unknown58 = 0xffff;
}

/* derived name: slot 2 (FUN_00eb0290): 0 while the object at +0x50 is not
 * held, else the base's answer (0xeb2f20). The class's key function: this
 * file emits the vtables and the destructor's four forms. */
int Object016c9f40::hasNoBody()
{
    if (unknown50 == 0) {
        return 0;
    }
    return Object00eb2af0::hasNoBody();
}

/* derived name: slot 8 (FUN_00eb0f20): 0 when the argument's index is below
 * the count at +0x30 or its body is not valid in the index's world and in
 * its broad phase. Then, for the index that is the count, the component's
 * node is put where the held object's body is and the component's
 * "velocity" and "angularVelocity" read back from the body (w 1); for a
 * later index the body is given the node's transform; 1. */
int Object016c9f40::isValid(const Argument00eb2af0 *argument) const
{
    const unsigned index = argument->index;
    if (index < unknown30)
        return 0;
    const int bodyId = bodyIds[index].value;
    if (bodyId == 0x7fffffff)
        return 0;
    hknpWorld &world = record28->world[index];
    if (!(world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1)))
        return 0;
    CharacterBodyExt *ext = static_cast<CharacterBodyExt *>(ext20);
    Object016b85e0 *node = ext->node;
    if (index == unknown30) {
        const hkTransform &held = unknown50->world->bodyManager.bodies[unknown50->bodyId].transform;
        const Vec4 translation = held.translation;
        hkQuaternion orientation;
        orientation.FUN_0001a1c0(held.rotation);
        Vec4 velocity;
        Vec4 angularVelocity;
        world.FUN_0005dbc0(bodyIds[index].value, velocity, angularVelocity);
        const Float4A position(component<0>(translation), component<1>(translation),
                               component<2>(translation), 1.0f);
        FUN_00c57c10(node, &position);
        Float4A rotation;
        _mm_store_ps(&rotation.x, orientation.vec);
        FUN_00c57f00(node, &rotation);
        ext->velocity.set(component<0>(velocity), component<1>(velocity), component<2>(velocity),
                          1.0f);
        ext->angularVelocity.set(component<0>(angularVelocity), component<1>(angularVelocity),
                                 component<2>(angularVelocity), 1.0f);
    } else {
        const hkTransform &transform = nodeTransform(node);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
    }
    return 1;
}
