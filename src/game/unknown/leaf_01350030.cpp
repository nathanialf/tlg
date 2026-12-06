/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_table0134fb80.h"

/* derived names: the class whose vtable is at 0x16cabc8
 * (config/vtables.derived.base.txt; made by FUN_002212a0): a table at
 * +0x10, its member emptied by FUN_0134fb80 and its chain of blocks at
 * +0x420. Its complete destructor FUN_01350030 tears the table down (the
 * member emptied, then the blocks released first to last, the head stored
 * after each); FUN_013500e0, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
class Object016cabc8 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016cabc8();

  private:
    u8 unknownc[0x4];
    Table0134fb80 table10; /* +0x10 */
};

Object016cabc8::~Object016cabc8() {}
