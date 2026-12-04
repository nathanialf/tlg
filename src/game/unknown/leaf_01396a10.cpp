/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016cc6c0.h"

/* derived names: the bases at +0x38, +0x40 and +0x48 of the class at
 * 0x16cf260, one slot each (the thunks 0x1395c30, 0x1395c70 and 0x1395c80
 * in its vtable), and the one at +0x50, two slots (the thunk 0x1395c90, the
 * shared empty body 0x1af750); no destructors of their own, none of them
 * traced. */
class Base016cf260_38 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_40 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_48 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
};

class Base016cf260_50 /* derived name */
{
  public:
    virtual void slot0() = 0; /* derived name; not traced */
    virtual void slot1();     /* derived name; 0x1af750 */
};

/* derived names: the class whose vtable is at 0x16cf260
 * (config/vtables.derived.base.txt; stored by FUN_00b3de50, its
 * constructor), over Object016c7ae8 with the four bases above at +0x38 to
 * +0x50: slots 3 and 4 (0x58a0, 0x1395db0) its own of Object016c7ae8's pure
 * pair, slot 5 (0x1395de0) its overrider of RefHolder013974c0's first, then
 * its own from slot 7 (below). Of its members
 * only the block at +0xd0 is destroyed. */
class Object016cf260 /* derived name */
    : public Object016c7ae8,
      public Base016cf260_38,
      public Base016cf260_40,
      public Base016cf260_48,
      public Base016cf260_50
{
  public:
    virtual ~Object016cf260();
    virtual void slot3(); /* derived name; 0x58a0, not traced */
    virtual void slot4(); /* derived name; 0x1395db0, not traced */
    /* slots 7 to 15 (0x1395df0, 0x1395e40, 0x1395e80, 0x1396060, 0x1396630,
     * 0x1af750, 0x1396750, 0x137c160, 0x137c170): its own, among them the
     * overriders the thunks of the bases' vtables reach; not traced */
    virtual void slot7();  /* derived name */
    virtual void slot8();  /* derived name */
    virtual void slot9();  /* derived name */
    virtual void slot10(); /* derived name */
    virtual void slot11(); /* derived name */
    virtual void slot12(); /* derived name */
    virtual void slot13(); /* derived name */
    virtual void slot14(); /* derived name */
    virtual void slot15(); /* derived name */

  private:
    u8 unknown58[0xd0 - 0x58];
    OwnedBlock05943280 blockd0; /* +0xd0 */
};

/* FUN_01396a10 (slot 0): the seven vptrs stored (the four at +0x38 to
 * +0x50 in one 32-byte store), the block at +0xd0 released, then
 * Object016c7ae8's destructor in line (RefHolder013974c0's part) and
 * Object016cc6c0's 0x137be20 as a tail call; FUN_01396b60, slot 1, the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cf260::~Object016cf260() {}
