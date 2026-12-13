/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a8ac8.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x57cf118]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57cf118;

/* derived name: the creator of Object016a8ac8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 71/101 (re-measured under D113, stock 3.7.1 merging): the base
// stores every field of the inlined constructor as its own dword (0x366646 to
// 0x36668c: each colour's four bytes one dword, its intensity alone; even
// bloomOffset / enableLight (registered kinds 4 / 0) stay two dwords), then
// +0x50..+0x5c one xmm and +0x60 alone; here the colours' bytes split into
// byte / word stores and the colour pairs merge into quadwords (movabs).
// Lead: the base's colour reaches the DAG as one 32-bit value (not four u8
// stores), which also keeps it from merging with its intensity
Object016b9108 *FUN_00366520(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a8ac8));
    D_59458a4.lock();
    D_59458a8 = D_57cf118;
    return new (memory) Object016a8ac8(name);
}
