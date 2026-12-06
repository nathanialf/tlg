/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016ba058.h"

/* derived names: the class whose vtable is at 0x16b9fe8
 * (config/vtables.derived.base.txt), the 0x170-byte object the factory
 * FUN_00d11e80 makes (FUN_00d121a0 deletes it). FUN_00d121b0 is its
 * complete destructor: the vtable stored, the two locked arrays at +0x158
 * and +0x138 given back, the two Object016b7e70 at +0xa8 and +0x50
 * destroyed, then its base's destructor FUN_00d157e0 as a tail call.
 * FUN_00d12270, slot 1, is the deleting one. The constructor sets the
 * float at +0x150 to 0.25 (0xd1212b). The arrays' elements are not traced
 * (no destructor runs on them). The destructor is the class's key
 * function, so this file emits the vtable. */
class Object016b9fe8 : public Object016ba058 /* derived name */
{
  public:
    virtual ~Object016b9fe8();

  private:
    u8 unknown48[0x8];
    Object016b7e70 unknown50; /* +0x50 */
    Object016b7e70 unknowna8; /* +0xa8 */
    u8 unknown100[0x38];
    Array01343a80<int> unknown138; /* +0x138 */
    float unknown150;              /* +0x150 */
    Array01343a80<int> unknown158; /* +0x158 */
};

// NONMATCHING: single-file only: the arrays' release stays a call to FUN_00ebf3f0 at the unit stage
// (tlg_game_array.h), where the base holds the release in line as the module's link inlines it;
// not compared in the module (round 850E)
Object016b9fe8::~Object016b9fe8() {}
