/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016be8d0.h"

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

// NONMATCHING: the complete destructor only (the deleting one is equal). Mini with
// leaf_0139e0d0.cpp: 80/89, 343 bytes against 345: Object00cef1f0's destructor (0xcef1f0,
// 11 bytes, the vptr store) is called after the unlock where the base has it inline, so the
// guard's address is held in rbx from the entry (the base loads it into rcx, 0xeb2721, and
// again at the end). With leaf_00cef1f0.cpp added: 70/92, 357 bytes. Round 1822D.
Object016be8d0::~Object016be8d0()
{
    if (materialId.value != 0xffff) {
        Record00eb2710 *record = D_5a8dbc0->record268;
        record->lock.lock();
        D_5a8dbc0->unknown370->materials->FUN_00077c70(materialId);
        record->lock.unlock();
    }
}
