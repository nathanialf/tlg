/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9870.h"

/* derived name: the creator of Object016a9870 (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the pool made by FUN_002054d0, the rest inlined */
// NONMATCHING: 103/105 in its mini with leaf_0139e0d0 and leaf_002054d0 (2
// compiles): the base stores the 16 bytes at +0x5c (0x423154) before the
// reference's null at +0x70 (0x423159); here after it. The rest as the base
// (the three body stores after the reference, 0x423161 to 0x42316f). +0x60
// as an int gives the same. Lead: what places the merged +0x5c run ahead of
// the member after it.
Object016b9108 *FUN_00422ff0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9870));
    D_59458a4.lock();
    D_59458a8 = D_57d4298;
    return new (memory) Object016a9870(name);
}
