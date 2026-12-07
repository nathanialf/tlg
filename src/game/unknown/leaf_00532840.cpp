/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01343880.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_block.h"
#include "tlg_game_object016ab4e8.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00532bd0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ab4e8::~Object016ab4e8() {}

/* derived name: FUN_005322e0, the constructor: the base's (in line), the
 * members in order (the colours byte by byte); in
 * the body the array at +0xd0 sized to 21 and each of the 21 words cleared
 * with its float set to 90 */
// NONMATCHING: 1386 bytes for 1371 in a mini with leaf_0139e0d0.cpp and func_00503fb0.cpp
// (round 1406B, 3 compiles): every store and the sizing in the base's order; two runs of float
// constants are merged on other bounds: the base stores +0x108 to +0x127 as two 16-byte constants
// where this stores +0x108 and +0x10c alone, then +0x110 to +0x127 (16 and 8 bytes), and keeps
// +0x150 alone with +0x154 and +0x158 as one qword where this pairs +0x150 with +0x154 (the
// DAG's merge of consecutive stores starts at a different first store: plain floats, Float4
// members and colours with an intensity give the same). Next: what makes the stores at +0x108
// and +0x158 32-bit integers at the merge in the base (an int member or a union).
Object016ab4e8::Object016ab4e8(const Name &name)
    : Object01343880(name), unknown50(0), unknown54(0), unknown58(4), unknown5c(-1),
      colore8(0xc3, 0x4c, 0x43, 0xff), unknownec(2.0f), colorf0(0x3f, 0x16, 0x10, 0xff),
      unknownf4(2.0f), unknownf8(60.0f), colorfc(0x50, 0x46, 0x40, 0xff), unknown100(1.0f),
      color104(0x7d, 0x70, 0x51, 0xff), unknown108(1.0f), unknown10c(60.0f), unknown110(5.0f),
      unknown114(2.0f), unknown118(4.0f), unknown11c(1.0f), unknown120(1.0f), unknown124(1.0f),
      unknown128(0.0f), unknown12c(0.0f), unknown130(0.0f), unknown134(0.0f), unknown138(0.0f),
      unknown13c(0.0f), unknown140(1.0f), unknown144(0.04f), unknown148(0.04f),
      color14c(0xc8, 0xc8, 0xc8, 0xff), unknown150(1.0f), unknown154(0.0f), unknown158(-1.0f),
      unknown15c(0.0f), unknown1d0(0), unknown1d4(0), unknown1d8(0)
{
    floatsd0.setSize(21);
    for (unsigned i = 0; i < 21; ++i) {
        words78[i] = 0;
        floatsd0[i] = 90.0f;
    }
}
