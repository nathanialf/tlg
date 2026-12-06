/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016c74e0
 * (config/vtables.derived.base.txt): a list of 5 named values from +0x14, its
 * count at +0x10, as the class's own members (not the
 * NamedValueList013883d0 of the longer lists); its slot 2 is
 * FUN_013883d0's append. The other fields are not traced. */
class Object016c74e0 /* derived name */
{
  public:
    virtual ~Object016c74e0();

  private:
    u8 unknown8[8];
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[5]; /* +0x14 */
};

/* derived name: the base-object destructor (D2, FUN_0134c9e0): the body is
 * empty and the 5 names are released from the last entry down, the loop
 * unrolled. FUN_0134c9d0, slot 0, is the complete one (a jump to this);
 * FUN_0134cb00, slot 1, the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016c74e0::~Object016c74e0() {}
