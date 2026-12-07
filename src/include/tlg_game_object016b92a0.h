/* src/include/tlg_game_object016b92a0.h: the class whose vtable is at
 * 0x16b92a0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B92A0_H
#define TLG_GAME_OBJECT016B92A0_H

#include "tlg_game_node.h"
#include "tlg_game_object00ced570.h"
#include "tlg_game_object016b85e0.h"

class Object016b92a0;

/* derived names: an object the class below holds by counted reference at
 * +0x78 and +0x80 (a ConstraintTargetExt by the registration; its type the
 * pointer at 0x5945c20 holds): its parent at +0x28 (the node whose slot 6
 * takes it out, FUN_00c575d0, which tests the same field), at +0x38 the
 * object that holds it (stored by its constructor, cleared before the
 * holder takes it out; FUN_00eadcb0 reads the holder's references through
 * it). Nothing else of it is traced. */
class Child016b92a0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[4];
    Object016b85e0 *parent28; /* +0x28 */
    u8 unknown30[8];
    Object016b92a0 *unknown38; /* +0x38 */
};

/* derived names: the class whose vtable is at 0x16b92a0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00ccd350
 * and its complete destructor FUN_00ccd4f0), over Object00ced570 (the
 * destructor tail-calls 0xced570): five counted references from +0x60.
 * The destructor takes each of the objects at +0x78 and +0x80 that has a
 * parent out of it under the world's write lock (its pointer at +0x38
 * cleared first); then the references are released and the base's
 * destructor runs. FUN_00ccd920, slot 1, is the deleting one. The type
 * registration names the references by their types (ConstraintData,
 * RigidBodyExt twice, ConstraintTargetExt twice) and the ints at +0x88
 * ("broken") and +0x8c ("userData"); the constructor makes the two targets
 * in a loop (`lea r14, [r15+r13*8+0x78]`, `cmp r13, 2`). The
 * destructor is the class's key function, so this file emits the vtable;
 * its other slots are not traced. */
class Object016b92a0 : public Object00ced570 /* derived name */
{
  public:
    /* FUN_00ccd350 (func_00ccd350.cpp); its creator FUN_00ccbae0 calls it
     * (0x90 bytes) */
    Object016b92a0(const Name &name);
    virtual ~Object016b92a0();

    /* the two RigidBodyExt references, +0x68 and +0x70 (FUN_00eadcb0
     * compares them with the two bodies' objects) */
    Object016b9108 *bodyA() const /* derived name */
    {
        return unknown68.get();
    }

    Object016b9108 *bodyB() const /* derived name */
    {
        return unknown70.get();
    }

  private:
    /* the child taken out of its parent under the world's write lock: the
     * child and its parent are read before the lock is taken (`mov rbx,
     * [r15+0x28]` before `call 0xd8f040`), the reference read again after
     * the store at +0x38 (`mov r15, [r14+0x78]` at 0xccd525) */
    static inline void detach(const AtomicRef0045c470<Child016b92a0> &child); /* derived name */

    /* detach and removeLocked are defined with the destructor
     * (leaf_00ccd4f0.cpp), where the world's lock is known: the physics
     * units that read the class through this header (FUN_00eadcb0) cannot
     * include the script registry's header with Havok's (each declares the
     * placement new) */
    static inline void removeLocked(Object016b85e0 *parent,
                                    Child016b92a0 *child); /* derived name */

    Ref00503fb0<Object016b9108> unknown60;       /* +0x60 */
    Ref00503fb0<Object016b9108> unknown68;       /* +0x68 */
    Ref00503fb0<Object016b9108> unknown70;       /* +0x70 */
    AtomicRef0045c470<Child016b92a0> targets[2]; /* +0x78 */
    int broken;                                  /* +0x88: registered "broken" */
    unsigned userData;                           /* +0x8c: registered "userData" (kind 1) */
};

#endif
