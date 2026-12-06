/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"

/* derived names: the physics record the object below holds at +0x28: its
 * world at +0x38 and the lock at +0x70 taken around a change to it */
struct Record00eb2af0 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *world; /* +0x38 */
    u8 unknown40[0x30];
    Lock059458a4 lock; /* +0x70 */
};

/* derived names: the base whose vtable is at 0x16b97f8 (leaf_00cef230.cpp,
 * its destructor defined empty there) */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    u8 unknown8[0x20];
    Record00eb2af0 *record28; /* +0x28 */
    u32 unknown30;
};

/* derived names: the class whose vtable is at 0x16be8f8
 * (config/vtables.derived.base.txt, stored by FUN_00eb2af0 only). Its
 * complete destructor FUN_00eb2af0: under the record's lock, with a body
 * (its id at +0x34 not 0x7fffffff, the invalid id), clears the body's user
 * data and removes it from the world (hknpWorld::FUN_0004e980 with the one
 * id and 0), then runs its base's destructor (the base's vtable stored).
 * FUN_00eb2c70, slot 1, is the deleting one. The class is named after its
 * destructor's row (D15; leaf_013cc9e0.cpp derives from it), while the
 * vtable's row names Object016be8f8: one of the two is renamed when the
 * complete destructor is claimed. */
class Object00eb2af0 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object00eb2af0();

  private:
    hknpBodyId bodyId; /* +0x34, in the base's tail padding */
};

// NONMATCHING: the complete destructor only (the deleting one is equal): the base's
// destructor is a tail call single-unit and its vptr store after the unlock is the open
// residual of leaf_00eab2a0.cpp (its empty destructor stores nothing).
Object00eb2af0::~Object00eb2af0()
{
    Record00eb2af0 *record = record28;
    record->lock.lock();
    if (bodyId.value != 0x7fffffff) {
        hknpWorld *world = record->world;
        world->bodyManager.bodies[bodyId.value].userData = 0;
        world->FUN_0004e980(&bodyId, 1, 0);
    }
    record->lock.unlock();
}
