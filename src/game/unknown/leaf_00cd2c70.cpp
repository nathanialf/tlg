/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1b58.h"

/* derived name: the creator of Object016d1b58 ("ConstraintMotorVelocity"),
 * of FUN_00e93310's shape (the first argument is not used): the object's
 * 0x60 bytes are allocated, the creation lock taken, the type's record left
 * for Object016b9108's constructor, and the object constructed in place:
 * the constructor of Object016b9330, 0xcd36c0 (with 3), is called out of
 * line, the rest inlined. */
// NONMATCHING: single-unit 84/86, 340 bytes (round 1828D, one compile): the three zeros at +0x50..+0x58
// are stored here as `mov qword [r15+0x50], 0; mov dword [r15+0x58], 0`, the base keeps +0x50 alone and
// merges +0x54 with +0x58 (`mov dword [r15+0x50], 0; mov qword [r15+0x54], 0`, 0xcd2d93, 0xcd2d9b).
// MergeConsecutiveStores starts its run at the lowest candidate (cookbook 13460), so in the base tau's
// store was not a candidate with the other two (another memory type, as an int store of an outside
// unit's float, or not on their chain). Not the domain: FUN_00cd1790's four literal zeros give the
// base's `vpxor; vmovdqu` (equal, round 1828D). Not tried further.
Object016b9108 *FUN_00cd2c70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1b58));
    D_59458a4.lock();
    D_59458a8 = D_5945d48;
    return new (memory) Object016d1b58(name);
}
