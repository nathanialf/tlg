/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_listslot.h"

/* derived names: a class whose vtable is at 0x16b97f8 (stored by FUN_00cef230
 * FUN_00eadb60 FUN_00eb1a20): slot 0, FUN_00cef230, the complete destructor,
 * slot 1, FUN_00cef240, the deleting one (operator delete of the object). The
 * complete destructor stores the vptr and returns: the member's destructor
 * (tlg_game_listslot.h) is defined elsewhere, so the store stays, the empty
 * call gone after the link. The deleting destructor: dead store elimination
 * drops the vptr store before operator delete. */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    ListLink<Object00cef230> slot; /* +0x8 */
};

Object00cef230::~Object00cef230() {}
