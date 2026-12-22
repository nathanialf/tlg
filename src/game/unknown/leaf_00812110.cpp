/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016ae578.h"
#include "tlg_game_objectlist.h"

/* derived names: the record at +0xc0 of the object at 0x57c9390, as far as
 * FUN_00812210 reads it: the list of the Object016ae578 at +0x10 (its lock
 * at +0x44, 0x81226e) */
struct Record057c9390_c0 { /* derived name */
    u8 unknown0[0x10];
    ObjectList00ce2900<Object016ae578> objects10; /* +0x10 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0xc0];
    Record057c9390_c0 *unknownc0; /* +0xc0 */
};

extern Object057c9390 *D_57c9390;

/* derived name: the complete destructor: the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00812190,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016ae578::~Object016ae578() {}

/* slot 7 (0x812210): an object not linked yet is put in the list at +0x10 of
 * the record at +0xc0 of the one at 0x57c9390, the list taking a reference
 * of its own (raised before the lock, 0x812263), as SoundSourceLiner's slot 8
 * (leaf_00b51380.cpp) without its holder's lock */
void Object016ae578::FUN_001af750()
{
    if (next || pprev)
        return;
    Record057c9390_c0 *record = D_57c9390->unknownc0;
    addReference(this);
    record->objects10.add(this);
}
