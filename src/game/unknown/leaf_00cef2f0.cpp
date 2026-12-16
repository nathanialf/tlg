/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9958.h"

/* derived name: the record of PhysicsWorldExt's type, left for the root's
 * constructor (`mov rax, [0x5946900]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5946900;

/* derived name: the creator of Object016b9958 (PhysicsWorldExt; the creator
 * shape: the first argument is not used): its 0x90 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 63/101 in a mini with leaf_00c5a000.cpp and leaf_013b2e60.cpp (round 1902C: +0x80 now
// `vmovups` as the base's, by Float4A's subscript constructor; the corners as before): the base stores
// boxMin and boxMax as eight dwords (0xcef44b to 0xcef47c) and the vector at +0x80 unaligned
// (vmovups 0xcef483); here the corners merge into one 32-byte store and +0x80 is stored aligned
// (the init-list split of the Float4A members: aligned here where the object comes from a
// new-expression in the same function, unaligned in the base). Lead: what keeps the corners'
// stores out of the vectorizer's chain (another type for the lane stores).
Object016b9108 *FUN_00cef2f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b9958));
    D_59458a4.lock();
    D_59458a8 = D_5946900;
    return new (memory) Object016b9958(name);
}
