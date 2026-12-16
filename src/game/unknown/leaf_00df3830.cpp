/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bd420.h"

/* derived name: the record of FogVolume's type, left for the root's
 * constructor (`mov rax, [0x598c4b8]; mov [0x59458a8], rax` at 0xdf3920) */
extern Type059458a8 *D_598c4b8;

/* derived name: the creator of Object016bd420 (FogVolume; the creator
 * shape: the first argument is not used): its 0x250 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: Object016b85e0's constructor (0xc55320) out of line, the rest
 * inlined */
Object016b85e0 *FUN_00df3830(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bd420));
    D_59458a4.lock();
    D_59458a8 = D_598c4b8;
    return new (memory) Object016bd420(name);
}
