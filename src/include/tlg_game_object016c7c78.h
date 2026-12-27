/* src/include/tlg_game_object016c7c78.h: the class whose vtable is at
 * 0x16c7c78, a base of game classes (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016C7C78_H
#define TLG_GAME_OBJECT016C7C78_H

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16c7c78
 * (config/vtables.derived.base.txt, stored by FUN_00a29d80 FUN_00a29f30 FUN_00a2a290 and 4 more), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced where its destructor FUN_00a2a290 tears them down
 * (the Name at +0x24) and where the creators FUN_00a29d80 and FUN_00a29f30
 * inline its constructor (the stores before the derived vptr); their meaning
 * is not traced. 0x50 bytes. */
class Object016c7c78 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creators FUN_00a29d80 and FUN_00a29f30: the Name empty
     * and the lock made free (the members), then the int at +0x28 and the
     * seven from +0x34 cleared (the body: the int's store apart from the
     * Name's, the lock's release between) */
    Object016c7c78(const Name &name) : Object016b9108(name)
    {
        unknown28 = 0;
        enterTime = 0.0f;
        leaveTime = 0.0f;
        unknown3c = 0;
        owner = 0;
        state = 0;
        time = 0.0f;
    }

    virtual ~Object016c7c78();
    /* derived name: slot 5: the condition's input and the owner it is asked
     * for, handed on to every condition of a group (FUN_00a2b500, 0xa2b694) */
    virtual void slot5(int active, const Object016b9108 *owner) = 0;

    /* FUN_00a2a410 (leaf_00a2a410.cpp; called by the slots 5 of
     * Object016b1cc0 and Object016b1d00): the condition's new state, its
     * time counted while the state differs from the one given (bit 0 of
     * +0x28 inverts it) and the state taken once the time reaches the
     * delay of its direction; with bit 2, "Condition.<name>.enter" or
     * ".leave" posted with the owner's name */
    void update(int active, const Object016b9108 *owner); /* derived name */

    /* derived names: what a group reads of each of its conditions behind the
     * condition's own slot 5 (0xa2b69f, 0xa2b6bb) */
    int getUnknown3c() const
    {
        return unknown3c;
    }

    int getState() const
    {
        return state;
    }

  protected:
    Name name24; /* +0x24: released by the destructor (`mov eax, [rbx+0x24]; shl 5`) */
    /* +0x28: bits: 0 inverts the state (FUN_00a2a410), 1 keeps slot 5 from
     * doing anything (0xa2b529), 2 posts the two messages */
    int unknown28;
    /* +0x2c: the input last handed to slot 5 (0xa2b63c, 0xa2b646); not set by
     * the constructor */
    int unknown2c;
    /* +0x30: a lock, made free by the constructor: the word's release is an
     * atomic store (`mov dword [rbx+0x30], 0` apart from the clear of +0x34
     * to +0x50, and the base's vptr store kept before the derived one) */
    Lock059458a4 lock30;
    /* +0x34 to +0x50: zero from the constructor (two overlapping 16-byte
     * stores) */
    float enterTime; /* +0x34: the delay before the state becomes 1 (derived name) */
    float leaveTime; /* +0x38: the delay before it becomes 0 (derived name) */
    /* +0x3c: while set, slot 5 starts anew for another owner (0xa2b605); a
     * group's is its conditions' put together (0xa2b6a2) */
    int unknown3c;
    const Object016b9108 *owner; /* +0x40: compared with the owner by the slots 5 (derived name) */
    int state;                   /* +0x48: the state taken (derived name) */
    float time;                  /* +0x4c: the time counted toward it (derived name) */
};

#endif
