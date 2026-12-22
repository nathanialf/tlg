/* src/include/tlg_game_object016be878.h: the body of a Constraint, whose
 * vtable is at 0x16be878 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016BE878_H
#define TLG_GAME_OBJECT016BE878_H

#include "tlg_lib_unknown.h"
#include "tlg_game_constraint.h"
#include "tlg_game_object00cef230.h"
#include "tlg_game_object00eb2af0.h"

/* derived name: a record's lock held for a scope: a constraint's description
 * is destroyed before the lock is given back (0xeb1f6f, then 0xeb1fbf) */
class ScopedLock00eb1bd0 /* derived name */
{
  public:
    explicit ScopedLock00eb1bd0(Lock059458a4 &lock) : lock(lock)
    {
        lock.lock();
    }

    ~ScopedLock00eb1bd0()
    {
        lock.unlock();
    }

  private:
    Lock059458a4 &lock;
};

/* derived names: the class whose vtable is at 0x16be878
 * (config/vtables.derived.base.txt, stored by FUN_00eb1a20 only): what a
 * Constraint component holds at its +0x48, a constraint of the record's
 * world. Its complete destructor is FUN_00eb1a20;
 * FUN_00eb1bb0, slot 1, is the deleting one. The destructor is the class's
 * key function (leaf_00eb1a20.cpp). */
class Object016be878 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object016be878();
    virtual int hasConstraint() const; /* derived name; slot 2, 0x13cca20 */
    virtual void slot3();              /* derived name; an empty body */
    /* slot 4, 0xeb1bd0: the constraint made again where its data or a body
     * changed, else enabled or disabled */
    virtual void synchronize(); /* derived name */
    virtual void slot5();       /* derived name; an empty body */
    /* slot 6, 0xeb1ff0: what the object knows of its constraint taken
     * again; 0 when the argument's index is below the object's own */
    virtual int refresh(const Argument00eb2af0 *argument); /* derived name */
    /* slot 7, 0xeb2170: the constraint enabled or disabled by what
     * refresh() took; 0 as there */
    virtual int update(const Argument00eb2af0 *argument); /* derived name */
    virtual int slot8(const Argument00eb2af0 *argument);  /* derived name; 0xcef270 */

    /* 0xeb18b0: the constraint's motors switched to what its data holds */
    void switchMotors(bool always); /* derived name */

    /* the constraint disabled in its world, or enabled (its id read from
     * the object where the one-id list passed on is formed after the call,
     * 0xeb1ee9 and 0xeb1ef9; 0xeb1b45 beside 0xeb1a6d) */
    void disable(hknpWorld &world) /* derived name */
    {
        world.FUN_0004fcf0(constraintId.value);
    }

    void enable(hknpWorld &world) /* derived name */
    {
        world.FUN_0004fc10(constraintId.value, false);
    }

    /* the component whose body this is */
    Constraint *owner() const /* derived name */
    {
        return static_cast<Constraint *>(ext20);
    }

    hknpConstraintId constraintId; /* +0x34: 0x7fffffff, the invalid id, for none */
    bool enabled;                  /* +0x38: the constraint exists and is not disabled */
    bool bodyValid[2];             /* +0x39: each end's body is in the world */
    int bodyUnknown[2];            /* +0x3c: each end's +0xac */
};

#endif
