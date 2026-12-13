/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1448.h"

/* EntityExt's constructor (tlg_game_node.h): no address of its
 * own, inlined by the link wherever a derived class is built */
Object01343880::Object01343880(const Name &name) : Object016b9108(name), node(0), unknown30(0) {}

/* derived name: the creator of Object016d1448 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left (EntityExt's, tlg_game_object01343880.h), and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 82/85 single (335 = 335 bytes): the base stores the vptr first and then the
// fields at +0x28 and +0x30 (0xc5a11b to 0xc5a126): the class at 0x16d1448 is EntityExt itself
// (the type stored is EntityExt's, D_59391e0), its fields its own; here they are Object01343880's,
// a base, stored before the derived vptr. Lead: one model, Object01343880 carrying the vtable at
// 0x16d1448 (a rename across its includers and the rows naming it, e.g. FUN_00c5a160's).
Object016b9108 *FUN_00c5a000(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1448));
    D_59458a4.lock();
    D_59458a8 = D_59391e0;
    return new (memory) Object016d1448(name);
}
