/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_decalpulseredhot.h"

/* derived names: the complete destructor: the anchor, where there is one, is
 * deleted (its node's reference released, then operator delete) and the
 * pointer cleared; then the base's destructor runs as a tail call.
 * FUN_007d9200, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
DecalPulseRedhot::~DecalPulseRedhot()
{
    if (anchor != 0) {
        delete anchor;
        anchor = 0;
    }
}

/* derived name: the record of the class's type (DecalPulseRedhot), left for
 * the root's constructor (`mov rax, [0x5819398]; mov [0x59458a8], rax` before
 * the constructor's call at 0x7d9061) */
extern Type059458a8 *D_5819398;

/* derived name: the creator of DecalPulseRedhot (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest in line */
Object016b9108 *FUN_007d8f60(void *, const Name &name)
{
    void *memory = operator new(sizeof(DecalPulseRedhot));
    D_59458a4.lock();
    D_59458a8 = D_5819398;
    return new (memory) DecalPulseRedhot(name);
}
