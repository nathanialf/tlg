/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"

/* derived names: the physics record at +0x268 of the object the pointer at
 * 0x5a8dbc0 holds: the lock at +0x70 taken around a change to its worlds */
struct Record00eb2710 { /* derived name */
    u8 unknown0[0x70];
    Lock059458a4 lock; /* +0x70 */
};

struct Physics05a8dbc0_370 { /* derived name */
    u8 unknown0[0x1030];
    hknpMaterialLibrary *materials; /* +0x1030 */
};

struct Physics05a8dbc0 { /* derived name */
    u8 unknown0[0x268];
    Record00eb2710 *record268; /* +0x268 */
    u8 unknown270[0x100];
    Physics05a8dbc0_370 *unknown370; /* +0x370 */
};

extern Physics05a8dbc0 *D_5a8dbc0;

/* derived name: the base whose vtable is at 0x16b97a0
 * (config/vtables.derived.base.txt; its destructor 0xcef1f0 not written) */
class Object00cef1f0 /* derived name */
{
  public:
    virtual ~Object00cef1f0();
};

/* derived names: the class whose vtable is at 0x16be8d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00ea83b0
 * and by FUN_00eb2710). Its complete destructor FUN_00eb2710: with a
 * material (its id at +0x20 not 0xffff, the invalid id), under the physics
 * record's lock, gives the material back to the library
 * (hknpMaterialLibrary::FUN_00077c70), then runs its base's destructor (the
 * base's vtable stored). FUN_00eb2870, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable.
 * The members below +0x20 are not traced. */
class Object016be8d0 : public Object00cef1f0 /* derived name */
{
  public:
    virtual ~Object016be8d0();

  private:
    u8 unknown8[0x18];
    hknpMaterialId materialId; /* +0x20 */
};

// NONMATCHING: the complete destructor only (the deleting one is equal): the base's
// destructor is a tail call single-unit and its vptr store after the unlock is the open
// residual of leaf_00eab2a0.cpp (its empty destructor stores nothing).
Object016be8d0::~Object016be8d0()
{
    if (materialId.value != 0xffff) {
        Record00eb2710 *record = D_5a8dbc0->record268;
        record->lock.lock();
        D_5a8dbc0->unknown370->materials->FUN_00077c70(materialId);
        record->lock.unlock();
    }
}
