/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_names0135c310.h"
#include "tlg_game_entry0134b7a0.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector.h"

/* derived names: the class whose vtable is at 0x16ab930
 * (config/vtables.derived.base.txt, stored by its factory's constructor
 * FUN_005a6e70, 0x1108 bytes: leaf_005a7120.cpp), a root class
 * (tlg_game_object016b9108.h). FUN_005a79c0 empties its first two arrays.
 * Its complete destructor FUN_005a74c0 is its members' destructors, last
 * first (the body is empty): the table at +0xe8 (emptied when it holds
 * entries, then its blocks freed), the arrays at +0x90, +0x78, +0x60 and
 * +0x40 (elements with no destructor), the records at +0x28 (each destroyed,
 * FUN_0135c310), then the root's destructor (the names dropped).
 * FUN_005a76f0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. The element types of the
 * arrays at +0x60 to +0x90 and the bytes between are not traced. */
class Object016ab930 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ab930();

  private:
    u8 unknown24[0x4];
    Array05943280<Names0135c310> names28; /* +0x28 */
    Array05943280<Vector4> vectors40;     /* +0x40 */
    u8 unknown58[0x8];
    Array05943280<u32> values60; /* +0x60 */
    Array05943280<u32> values78; /* +0x78 */
    Array05943280<u32> values90; /* +0x90 */
    u8 unknowna8[0x40];
    NameTable<Entry0134b7a0, 512> table; /* +0xe8 */
};

Object016ab930::~Object016ab930() {}
