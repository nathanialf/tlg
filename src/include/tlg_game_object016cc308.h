/* src/include/tlg_game_object016cc308.h: the class whose vtable is at
 * 0x16cc308 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CC308_H
#define TLG_GAME_OBJECT016CC308_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived name: a position (x, y) on the menu's scale, a thousand to the
 * screen's unit */
struct Vec2 {
    float x, y;
};

/* derived names: the class whose vtable is at 0x16cc308
 * (config/vtables.derived.base.txt, stored by its creator FUN_00879380,
 * leaf_00879380.cpp, and its destructor FUN_01373690), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. Its type is the one FUN_0087afb0 registers as "UiPartsInfoParam"
 * (FUN_00cbb0e0 at 0x87cff6, the record D_581e420 its creator leaves for
 * the constructor: the size 0x50), the fields below under the
 * registration's names: a menu item, the one a menu entry (Object016cc378,
 * tlg_game_object01372e50.h) shows, the elements of MenuManagerSetting's
 * array at +0x58. Empty from the constructor (two 8-byte stores), which
 * then calls reset(). The destructor is implicit: the complete one,
 * FUN_01373680, is a jump to the base-object one, FUN_01373690 (the Names
 * released last to first, then the root's destructor in line), and the
 * deleting one, FUN_013737e0, calls it: its cost is over the inline limit.
 * The class has no key function, so the creator's unit emits the vtable
 * with them. One class over the item views of rounds before 1614C
 * (Item0087aab0, Item0087acf0, Item008ab9e0, Item008a4490). */
class Object016cc308 : public Object016b9108 /* derived name */
{
  public:
    Object016cc308(const Name &name) : Object016b9108(name)
    {
        reset();
    }

    /* FUN_01372870, out of line (leaf_01372870.cpp; called by the
     * constructor, FUN_00885840 and FUN_00886300): the Names released in
     * the order +0x24, +0x30, +0x34, +0x28, then the flags at +0x2c and the
     * 24 bytes from +0x38 cleared */
    void reset(); /* derived name */

    Name menuScene;           /* +0x24: "menuScene" */
    Name keyName;             /* +0x28: "keyName", what an entry finds its item by */
    unsigned resFlag;         /* +0x2c: "resFlag" */
    Name sc2LayoutEntityName; /* +0x30: "sc2LayoutEntityName" */
    Name entityName;          /* +0x34: "entityName" */
    Vec2 initPos;             /* +0x38: "initPosX", "initPosY" */
    /* +0x40: "aligment" (sic): how the entry's text sits against its
     * panel (0, 1 or 2; FUN_0087a660, FUN_0087acf0) */
    int aligment;
    Vec2 pivotPos;   /* +0x44: "pivotPosX", "pivotPosY" */
    float initPrioZ; /* +0x4c: "initPrioZ" */
};

#endif
