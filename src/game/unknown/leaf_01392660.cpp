/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01392530.h"

/* derived names: the class of the vtable at 0x16ced88
 * (config/vtables.derived.base.txt; stored by FUN_00b14040 and
 * FUN_01392660). Its destructor (D2 FUN_01392660, D1 FUN_01392650, D0
 * FUN_01392700) releases the name at +0x310, then the members: the
 * Object016b4d58 at +0x248 and the four Object016b4d00 at +0x1f8, +0x1a0,
 * +0x150 and +0x100 (their complete destructors called in that order). Slot
 * 2 is hkReferencedObject's 0x69a0. The other fields are not traced. */
class Object016ced88 /* derived name */
{
  public:
    virtual ~Object016ced88();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */

  private:
    u8 unknown8[0xf8];
    Object016b4d00 unknown100; /* +0x100 */
    Object016b4d00 unknown150; /* +0x150 */
    Object016b4d00 unknown1a0; /* +0x1a0 */
    u8 unknown1f0[8];
    Object016b4d00 unknown1f8; /* +0x1f8 */
    Object016b4d58 unknown248; /* +0x248 */
    Name name;                 /* +0x310 */
};

Object016ced88::~Object016ced88() {}
