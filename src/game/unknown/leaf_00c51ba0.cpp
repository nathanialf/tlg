/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"

/* derived names: a slot of the two unnamed vtables around 0x16b9d78 and
 * 0x16c8158 (a large class, 0xe84 bytes at least): its two parts at +0x98
 * and +0xa0 handed the rate at +0x19c (FUN_00c66390) and the block at
 * +0x220 (FUN_00c66d90); the masks at +0xe7c and +0xe80 name, bit by bit,
 * the ids 0xbe to 0xcf to switch on and off through slot 11. The parts'
 * classes and the holders at +0xe8 and +0x110 are not traced. */
struct Part00c66390; /* derived name */

struct Block00c66d90 /* derived name: +0x220 to +0xe7c, not traced */
{
    u8 unknown0[0xc5c];
};

void FUN_00c66390(Part00c66390 *part, float rate);           /* derived name */
void FUN_00c66d90(Part00c66390 *part, Block00c66d90 *block); /* derived name */

struct Holder00c51ba0 /* derived name: the holder at +0x110 */
{
    u8 unknown0[0x44];
    int state44; /* +0x44: 3 for an inactive one */
};

struct Owner00c51ba0 /* derived name: the object at +0xe8 */
{
    u8 unknown0[0x6c];
    u8 flags6c; /* +0x6c: bit 3, active */
};

class Object00c51ba0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6();                       /* derived name; not traced */
    virtual void slot7();                       /* derived name; not traced */
    virtual void slot8();                       /* derived name; not traced */
    virtual void slot9();                       /* derived name; not traced */
    virtual void slot10();                      /* derived name; not traced */
    virtual void setSwitch(int id, bool value); /* derived name: slot 11 */

    void update(); /* derived name: FUN_00c51ba0 */

    u8 unknown24[0x74];
    Part00c66390 *part98; /* +0x98 */
    Part00c66390 *partA0; /* +0xa0 */
    u8 unknownA8[0x40];
    Owner00c51ba0 *ownerE8; /* +0xe8 */
    u8 unknownF0[0x20];
    Holder00c51ba0 *holder110; /* +0x110 */
    u8 unknown118[0x84];
    float rate19c; /* +0x19c */
    u8 unknown1a0[0x54];
    int active1f4; /* +0x1f4 */
    u8 unknown1f8[0x28];
    Block00c66d90 block220; /* +0x220 */
    unsigned on;            /* +0xe7c: the ids switched on, bit 0 for 0xbe */
    unsigned off;           /* +0xe80: the ids switched off */
};

/* derived name: active while the holder is in a state other than 3, else
 * as the owner's bit 3 says (no owner: not); the parts updated; then each
 * id 0xbe to 0xcf switched on and off as the masks say */
void Object00c51ba0::update()
{
    Block00c66d90 *block = &block220;
    active1f4 = (holder110 && holder110->state44 != 3) || (ownerE8 && (ownerE8->flags6c & 8));
    FUN_00c66390(part98, rate19c);
    FUN_00c66d90(part98, block);
    FUN_00c66390(partA0, rate19c);
    FUN_00c66d90(partA0, block);
    const unsigned switchOn = on;
    const unsigned switchOff = off;
    for (unsigned id = 0xbe, bit = 1; id < 0xd0; ++id, bit <<= 1) {
        if (switchOn & bit)
            setSwitch(id, true);
        if (switchOff & bit)
            setSwitch(id, false);
    }
}
