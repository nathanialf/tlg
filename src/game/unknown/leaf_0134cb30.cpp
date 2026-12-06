/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16c7560
 * (config/vtables.derived.base.txt, stored by FUN_0033e000 and
 * FUN_0134cb30), over Object016b9108 (slots 2 to 4 the base's). Its fields
 * are traced only where the destructor tears them down: counted references
 * at +0x28, +0x190 and +0x198 and two arrays at +0x1b0 and +0x1c8, each
 * array's block given back with no element destroyed (the elements' type
 * is not traced; int stands in). The rest is not traced. */
class Object016c7560 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016c7560();

  private:
    Ref00503fb0<Object016b9108> held28; /* +0x28: released by the destructor */
    u8 unknown30[0x160];
    Ref00503fb0<Object016b9108> held190; /* +0x190: released by the destructor */
    Ref00503fb0<Object016b9108> held198; /* +0x198: released by the destructor */
    u8 unknown1a0[0x10];
    Array01343a80<int> values1b0; /* +0x1b0 */
    Array01343a80<int> values1c8; /* +0x1c8 */
};

// NONMATCHING: FUN_0134cb30, 657 bytes as the base's, `this` in r14 where the base has it in r15 and the
// references' pointer in r15 where it has r14, all else equal (in a module with leaf_00cb65f0.cpp and
// leaf_00ebf3f0.cpp through both stages, and with all in one unit; the two references at +0x190 as an
// array give the same); single-unit 452 bytes, the base's destructor and the block release calls.
/* derived name: FUN_0134cb30, the base-object destructor (D2): the body is
 * empty; the members are released last to first, then the base's
 * destructor in line. FUN_0134cdd0, slot 1, is the deleting one. The complete one,
 * FUN_0134cb20, is leaf_0134cb20.cpp's stand-in. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016c7560::~Object016c7560() {}
