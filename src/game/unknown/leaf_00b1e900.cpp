/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b4ed0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6860
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b1e630
 * and its complete destructor FUN_00b1e900), derived from Object016aed28:
 * a counted reference to a pool at +0x580, a Name at +0x588, an array of
 * Names at +0x590 and an array at +0x5a8 whose elements need no destructor
 * (its block released, `cmp ecx, 0xa`), each array with its lock made free
 * after the owner's index by the constructor FUN_00b1e630, which then sets
 * the base's tag and filter, three of its flags and its colour, and the name
 * at +0x588 ("GuideVolume", "player", "default"). The destructor gives the pool
 * up (PoolRef01343090::shutdown()); then the members are released, last
 * first, and the base's destructor 0x83df00 runs as a tail call.
 * FUN_00b1ebd0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. The other members are not
 * traced. */
class Object016b4ed0 : public Object016aed28 /* derived name */
{
  public:
    Object016b4ed0(const Name &name);
    virtual ~Object016b4ed0();

  private:
    PoolRef01343090<Pool016b4ed0> pool; /* +0x580 */
    Name name588;                       /* +0x588 */
    u8 unknown58c[0x4];
    Array01343a80<Name> names590; /* +0x590 */
    Array01343a80<u32> array5a8;  /* +0x5a8: the elements not traced */
};

/* FUN_00b1e630 */
Object016b4ed0::Object016b4ed0(const Name &name) : Object016aed28(name)
{
    name54c = Name("GuideVolume", true);
    name540 = Name("player", true);
    unknown4f8 |= 0x1c;
    unknown4fc.color = 0xfffaafbe;
    unknown4fc.scale = 1.0f;
    name588 = Name("default", true);
}

Object016b4ed0::~Object016b4ed0()
{
    pool.shutdown();
}
