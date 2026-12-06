/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_004710c0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9b50.h"

/* derived name: the record FUN_00cbb0e0 returns when the class is registered
 * (`mov rax, [0x57d5968]; mov [0x59458a8], rax` before the constructor) */
extern Type059458a8 *D_57d5968;

/* derived name: the creator of Object016a9b50, registered with its type
 * through FUN_00cbb0e0 by FUN_00490100 (lea at 0x49202d), whose signature it
 * keeps: the first argument is not used. The object's 0xa0 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, its
 * constructor inlined. */
Object016b9108 *FUN_004710c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9b50));
    D_59458a4.lock();
    D_59458a8 = D_57d5968;
    return new (memory) Object016a9b50(name);
}

/* derived name: empties the object: each Name released in turn, the fields
 * between them cleared */
void Object016a9b50::clear()
{
    name34.release();
    name38.release();
    unknown3c = 0;
    unknown44 = 0;
    for (int i = 0; i < 8; ++i)
        unknown50[i] = 0;
    unknown70 = 0;
    name74.release();
    name78.release();
    unknown40 = 0;
    for (int i = 0; i < 8; ++i)
        unknown7c[i] = 0;
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_004714a0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a9b50::~Object016a9b50() {}
