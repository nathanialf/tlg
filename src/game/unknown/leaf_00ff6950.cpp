/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016d5140.h"

Object016d5140::~Object016d5140() {}

/* FUN_00ff8880: the owned names deleted and the pointer cleared, then the base's
 * destructor in line (its Name, then its entries' block) */
Object016c0710::~Object016c0710()
{
    if (names78) {
        delete names78;
        names78 = 0;
    }
}

/* derived names: the class whose vtable is at 0x16c0758
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00ffde40),
 * derived from Object016d5140, with three owned blocks: its complete
 * destructor FUN_00ffe050 (the key function) releases them last first, then
 * runs the base's, in line; its deleting destructor FUN_00ffe1c0 calls the
 * complete one, where this build inlines it. The other members are not
 * traced. */
class Object016c0758 : public Object016d5140 /* derived name */
{
  public:
    virtual ~Object016c0758();

  private:
    u8 unknown70[0x18];
    OwnedBlock05943280 block88; /* +0x88 */
    u8 unknown90[0x10];
    OwnedBlock05943280 blocka0; /* +0xa0 */
    u8 unknowna8[0x10];
    OwnedBlock05943280 blockb8; /* +0xb8 */
};

Object016c0758::~Object016c0758() {}
