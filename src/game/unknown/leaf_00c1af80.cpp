/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8088.h"

/* derived name: the creator of Object016b8088 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 82/84 (the same under D113): the base stores the vptr before the kind (0xc1b09b,
// 0xc1b09e); here the kind comes from Object016b9108Kind's list, before the vptr. Measured
// (round 1848D, taken back): Object016b9108Kind folded into this class (the kind after the
// vptr) makes this creator equal, but the rowed ~Object016b8088 (FUN_00c1b240) becomes a
// `jmp` to the root's D2 (clang's base-destructor alias, cookbook 9) where the base has a
// full body: the base's destructor was not aliasable (a class with an implicit destructor
// between the root and this one, as modelled, or a body or member that is not trivial).
Object016b9108 *FUN_00c1af80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8088));
    D_59458a4.lock();
    D_59458a8 = D_5938140;
    return new (memory) Object016b8088(name);
}
