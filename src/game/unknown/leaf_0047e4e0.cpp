/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9e70.h"

/* derived name: the creator of Object016a9e70 ("SoldiersEntity"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x270
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 75/92 single-file (TLS lines the single-file form), only the
// three dwords at +0x260..+0x268: the base stores 1, 0, 1 apart (0x47e62d,
// 0x47e638, 0x47e643), here +0x260 and +0x264 merged into one eight-byte
// store. The fields in the initialiser list (compile 1) also merged them and
// ordered +0x248 later; the body form (compile 2) fixed the rest. Lead: what
// keeps the 1/0 pair apart in the base (c2a5d0's 0/1 pair is merged there)
Object016b85e0 *FUN_0047e4e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9e70));
    D_59458a4.lock();
    D_59458a8 = D_57d6660;
    return new (memory) Object016a9e70(name);
}
