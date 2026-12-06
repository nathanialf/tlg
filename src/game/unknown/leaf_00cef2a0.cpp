/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_listslot.h"

/* derived names: a class whose vtable is at 0x16b9880 (stored by FUN_00cef2a0
 * FUN_00eb17d0): slot 0, FUN_00cef2a0, the complete destructor, slot 1,
 * FUN_00cef2b0, the deleting one (operator delete of the object). The complete
 * destructor stores the vptr and returns: the member's destructor
 * (tlg_game_listslot.h) is defined elsewhere, so the store stays, and the
 * empty call goes after the link. The deleting destructor: dead store
 * elimination drops the vptr store before operator delete. */
class Object00cef2a0 /* derived name */
{
  public:
    virtual ~Object00cef2a0();

    ListSlot slot; /* +0x8 */
};

Object00cef2a0::~Object00cef2a0() {}
