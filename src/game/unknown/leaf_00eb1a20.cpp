/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"
#include "tlg_game_listslot.h"

/* derived names: the physics record the objects below hold at +0x28: the
 * worlds at +0x38 (0x720 bytes each, indexed by the object's +0x30) and the
 * lock at +0x70 taken around a change to them */
struct Record00eb1a20 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *worlds; /* +0x38 */
    u8 unknown40[0x30];
    Lock059458a4 lock; /* +0x70 */
};

/* derived names: the base whose vtable is at 0x16b97f8 (leaf_00cef230.cpp,
 * its destructor defined empty there; the field at +0x30 from
 * leaf_00cef250.cpp) */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    ListLink<Object00cef230> slot; /* +0x8 */
    u8 unknown18[0x10];
    Record00eb1a20 *record28; /* +0x28 */
    u32 worldIndex;           /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16be878
 * (config/vtables.derived.base.txt, stored by FUN_00eb1a20 only). Its
 * complete destructor FUN_00eb1a20: with a constraint (its id at +0x34 not
 * 0x7fffffff, the invalid id), under the record's lock, disables the
 * constraint in its world and removes it (hknpWorld::FUN_0004fcf0 and
 * FUN_0004d4b0 with the one id), then runs its base's destructor (the
 * base's vtable stored). FUN_00eb1bb0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
class Object016be878 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object016be878();

  private:
    u32 constraintId; /* +0x34, in the base's tail padding */
};

// NONMATCHING: the complete destructor only (the deleting one is equal), 56/97 by position, 80/96
// aligned (mini, round 2152C; the lock's flag copies and the vptr store after the unlock are in
// place). The base loads the world's index (+0x30) before the test of the constraint's id
// (0xeb1a4d) and forms `&constraintId` before the lock, keeping it in the frame; here the load
// is sunk below the test (InstCombine). An inline member taking the world's index does not change it.
Object016be878::~Object016be878()
{
    if (constraintId != 0x7fffffff) {
        Record00eb1a20 *record = record28;
        hknpWorld *world = &record->worlds[worldIndex];
        record->lock.lock();
        world->FUN_0004fcf0(constraintId);
        world->FUN_0004d4b0(&constraintId, 1);
        record->lock.unlock();
    }
}
