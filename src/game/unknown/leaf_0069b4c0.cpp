/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_owner006e1870.h"

/* the record of CharacterControllerExt's type (0xb0 bytes, parent
 * ControllerExt, FUN_007b3320 at 0x7c3ca7), left for the root's constructor (`mov rax, [0x58143e0]` at 0x69b5b0) */
extern Type059458a8 *D_58143e0;

/* derived name: the creator of the registered "CharacterControllerExt" (the
 * creator shape: the first argument is not used): its bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest in line
 * (EntityExt's constructor only at the link: +0x28 and +0x30 stored alone
 * before ControllerExt's vptr, 0x69b5cd) */
Object016b9108 *FUN_0069b4c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(CharacterControllerExt));
    D_59458a4.lock();
    D_59458a8 = D_58143e0;
    return new (memory) CharacterControllerExt(name);
}
