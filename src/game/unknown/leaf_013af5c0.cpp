/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the class of the vtable at 0x16d1c38
 * (config/vtables.derived.base.txt; stored by FUN_00cd5ca0 and
 * FUN_013af5c0), a handler of arrays as the class at 0x16d0298
 * (leaf_0139ed10.cpp) is, with which it shares slots 2, 5, 8, 9 and 10: the
 * object holds four 12-byte items from +0x14, each led by a name, and their
 * count at +0x10 (slot 8, FUN_0139eee0, hands out the next one). The
 * destructor (D2 FUN_013af5c0, D1 FUN_013af250, D0 FUN_013af6b0) releases
 * the four names, the last first. The other slots are not traced here. */
struct Item016d1c38 { /* derived name */
    Name name;        /* +0x0 */
    u32 unknown4;     /* +0x4: not traced */
    u32 unknown8;     /* +0x8: slot 2 (FUN_0139ece0) returns it */
};

class Object016d1c38 /* derived name */
{
  public:
    virtual ~Object016d1c38();
    virtual void slot2();  /* derived name: 0x139ece0; not traced */
    virtual void slot3();  /* derived name: 0x13af260; not traced */
    virtual void slot4();  /* derived name: 0x13af280; not traced */
    virtual void slot5();  /* derived name: 0x139edd0; not traced */
    virtual void slot6();  /* derived name: 0x13af390; not traced */
    virtual void slot7();  /* derived name: 0x13af450; not traced */
    virtual void slot8();  /* derived name: 0x139eee0; not traced */
    virtual void slot9();  /* derived name: 0x139ef00; not traced */
    virtual void slot10(); /* derived name: 0x139ef00; not traced */

  private:
    u8 unknown8[8];
    u32 count;             /* +0x10: the items in use (FUN_0139eee0) */
    Item016d1c38 items[4]; /* +0x14 */
};

Object016d1c38::~Object016d1c38() {}
