/* src/include/tlg_game_object016ba058.h: the class whose vtable is at
 * 0x16ba058, a base of other game classes (game region; docs/TARGETS.md).
 * Names are derived but where a registration gives them. */
#ifndef TLG_GAME_OBJECT016BA058_H
#define TLG_GAME_OBJECT016BA058_H

#include "tlg_game_object01343880.h"
#include "tlg_game_object01388080.h"

class Object016ba058;

/* the type "Ragdoll" (its registration in FUN_00e10cd0, 0xe4ba65: 0x900
 * bytes, parent "Entity") */
extern const Type00503fb0 *D_59473c8;

/* derived names: adds an object to the holder at +0xc0 of the game object
 * (leaf_00d1da80.cpp) */
void FUN_00d1da80(Object00d1da30 *holder, Object016ba058 *object);

/* derived names: orders two of the holder's references by the priority of
 * the objects they hold (+0x40), for qsort (leaf_00d1df80.cpp;
 * RagdollStartTask, 0x13a4f2b) */
int FUN_00d1df80(const void *first, const void *second);

/* derived names: the class whose vtable is at 0x16ba058
 * (config/vtables.derived.base.txt), derived from Object01343880 (slots 5
 * to 8 of its vtable are 0x58a0, 0x1343880 and 0x1af750 twice),
 * registered as "RagdollExt" (type record 0x5947f08, 0x48 bytes, parent
 * "EntityExt"; FUN_00d15640 creates it alone). Its constructor is inlined
 * in its creator and in the creators of the derived classes (FUN_007a6f20 at 0x7a702d: the base built, +0x28 and
 * +0x30 cleared, the vptr, the four words at +0x34 from one constant (0,
 * 1, 0, 0) and +0x44 cleared, flag bit 0 set, the object added to the
 * holder at +0xc0 of the object the pointer at 0x5938c40 holds,
 * FUN_00d1da80). Its complete destructor FUN_00d157e0 takes it out of that
 * holder again (FUN_00d1dc40) and runs Object016b9108's (the two names);
 * the classes derived from it tail-call it from their own (the files that
 * include this header). FUN_00d15890, slot 1, is the deleting one. Slots 9
 * to 11 are its own empty bodies (0xd15940, 0xd15950, 0xd15960, laid out
 * after its destructors). 0x48 bytes: the derived classes' members start
 * at +0x48. */
class Object016ba058 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creators (FUN_00d15640 at 0xd1574d): the base built,
     * the five words from one constant (0, 1, 0, 0) and a zero, bit 0 of
     * +0x16 set, then the object added to the game object's holder when
     * there is one */
    Object016ba058(const Name &name)
        : Object01343880(name), unknown34(0), active(1), unknown3c(0), priority(0), unknown44(0)
    {
        flags16 |= 1;
        if (Object00d1da30 *holder = D_5938c40->holderc0)
            FUN_00d1da80(holder, this);
    }

    virtual ~Object016ba058();

    /* slot 9: empty here; RagdollStartTask calls it as it does slots 10 and
     * 11, with the node and the step time (`mov rsi, rax; call [rcx+0x48]`
     * at 0x13a4fcd) */
    virtual void FUN_00d15940(Object016b85e0 * /* ragdoll */, float /* elapsed */) {}

    /* slots 10 and 11: empty here; the ragdoll tasks call them on each
     * object of the holder that may step, with the object's node (the
     * Ragdoll entity, left in rsi by the test of it) and the game's step
     * time (0x13a51ad, 0x13a538d); RagdollController's own read the node's
     * +0x238 and +0x4b0 (FUN_00d1f5a0, FUN_00d1f5d0) */
    virtual void FUN_00d15950(Object016b85e0 * /* ragdoll */, float /* elapsed */) {}

    virtual void FUN_00d15960(Object016b85e0 * /* ragdoll */, float /* elapsed */) {}

    /* whether the ragdoll tasks step the object: a step time not near
     * zero, a node of the type Ragdoll with bit 0 of its flags set, and the
     * ints at +0x34 and +0x38 set (0x13a5151 to 0x13a51a0; the walk over
     * the node's types in line, the object's own type compared first).
     * The tasks take the absolute value once before their loops (0x13a5133)
     * while its compare stays after the test of the flags (fabs, the C++
     * overload, tlg_libc.h) */
    bool steps(float elapsed) const /* derived name */
    {
        return fabs(elapsed) >= 0.00001f && node && node->isKindOf(D_59473c8) &&
               (node->unknown24 & 1) && unknown34 && active;
    }

    /* +0x34 to +0x47: the constructor's words (0, 1, 0, 0 from one constant
     * at +0x34, 0 at +0x44; a derived creator sets +0x40 to 3, 0x7a70c1);
     * +0x34 is tested for zero by Object016ba0e8's slots 10 and 11
     * (FUN_00d1f5a0, FUN_00d1f5d0); the others' readers not traced */
    int unknown34;
    int active; /* +0x38: "active" (regs.txt: RagdollExt, 0x48 bytes) */
    int unknown3c;
    int priority; /* +0x40: "priority" */
    /* +0x44: flags; bit 1 keeps the object from the pre-physics step, bit 2
     * from the post-physics one (0x13a514b, 0x13a532b) */
    int unknown44;
};

/* derived names: the class whose vtable is at 0x16ba0c8
 * (config/vtables.derived.base.txt), the holder at +0xc0 of the game object,
 * 0x20 bytes, made by FUN_00c32940 (0xc337a3 to 0xc337e6, the vtable's store
 * at 0xc337b7): the RagdollExt objects, each by a counted
 * reference (its last reference destroys it through slot 2, `call
 * [rax+0x10]` at 0xd1dbe5), in the typed layer over the references
 * (tlg_game_array01343a80.h), whose append over the class, FUN_00d1dec0,
 * the base places right after its one user (its two calls, 0xd1db8a and
 * 0xd1dbf1, are its only references). The ragdoll tasks walk it under its
 * lock (FUN_013a5020, FUN_013a5200). */
class Object00d1da30 /* derived name */
{
  public:
    /* FUN_00d1da30, the key function (leaf_00d1da30.cpp): the array goes
     * (FUN_0134f620); FUN_00d1da50, slot 1, is the deleting one */
    virtual ~Object00d1da30();

    RefArray0134f620<Object016ba058> array8; /* +0x8 */

    /* the objects ordered by priority, nothing done for fewer than two
     * (RagdollStartTask, `cmp rsi, 2; jb` at 0x13a4f21: the test that
     * leaves, where a test that sorts gives `cmp rsi, 1; jbe`, 0xcbd00c) */
    void sortByPriority() /* derived name */
    {
        if (array8.size() < 2)
            return;
        qsort(array8.begin(), array8.size(), sizeof(Ref00503fb0<Object016b9108>), FUN_00d1df80);
    }
};

#endif
