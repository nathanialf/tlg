/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9a38.h"

/* derived names: a 0x28-byte member of Object00abc3b0, twice: an index (-1
 * when empty), a word, a counted reference another thread may replace, two
 * ints, a flag and an int; reset() empties it, the reference by an
 * exchange after the first ints (0xabc41c to 0xabc4da). Not traced
 * further. */
struct Slot00abc3b0 /* derived name */
{
    void reset() /* derived name */
    {
        index = -1;
        unknown8 = 0;
        unknown18 = 0;
        held10.clear();
        unknown1c = 0;
        unknown20 = 0;
        unknown24 = 0;
    }

    int index; /* +0x0: -1 when empty (derived name) */
    u64 unknown8;
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    int unknown18;
    int unknown1c;
    bool unknown20;
    int unknown24;
};

/* derived names: an object of 0xb0 bytes Object016a9a38's constructor
 * makes (`mov edi, 0xb0` before operator new, kept at +0x378 of the
 * owner) with no vtable: the owner at +0x0, words cleared, the two slots
 * empty and a 16-byte value cleared. Not traced further. */
class Object00abc3b0 /* derived name */
{
  public:
    Object00abc3b0(Object016a9a38 *owner);

  private:
    Object016a9a38 *owner; /* +0x0 */
    u8 unknown8[0x8];
    u64 unknown10;
    u8 unknown18[0x8];
    u64 unknown20;
    u8 unknown28[0x8];
    u64 unknown30;
    u8 unknown38[0x8];
    u64 unknown40;
    int unknown48;
    u8 unknown4c[0x4];
    Slot00abc3b0 slot50; /* +0x50 */
    Slot00abc3b0 slot78; /* +0x78 */
    u64 unknownA0[2];    /* +0xa0 */
};

/* derived name: FUN_00abc3b0, the constructor: the fields cleared, then
 * both slots emptied */
Object00abc3b0::Object00abc3b0(Object016a9a38 *owner)
    : owner(owner), unknown10(0), unknown20(0), unknown30(0), unknown40(0), unknown48(0),
      unknownA0()
{
    slot50.reset();
    slot78.reset();
}
