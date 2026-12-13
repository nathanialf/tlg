/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b6a28.h"

/* the record of the type "SoundTagSet" (regs.txt: 0x58340a8), left for the
 * root's constructor (`mov rax, [0x58340a8]; mov [0x59458a8], rax` at
 * 0xb55410) */
extern Type059458a8 *D_58340a8;

Object016b6a28::Object016b6a28(const Name &name)
    : Object016b9108(name), posted(0), unknown40(0), flags(7), forceAway(0)
{
    if (Member057c9390_78 *sounds = D_57c9390->sounds())
        FUN_00a51240(sounds, this);
}

/* derived name: the creator of SoundTagSet (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00b55320(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6a28));
    D_59458a4.lock();
    D_59458a8 = D_58340a8;
    return new (memory) Object016b6a28(name);
}
