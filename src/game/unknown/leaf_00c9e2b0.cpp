/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_mutex00bed400.h"

/* derived names: the base whose vtable is at 0x16c8170 (leaf_00c9cf90.cpp:
 * its destructor frees the block at +0x10) */
#include "stdlib.h"

class Object00c9cf90 /* derived name */
{
  public:
    virtual ~Object00c9cf90();

    static void operator delete(void *p)
    {
        free(p);
    }

  private:
    u8 unknown8[8];
    void *unknown10;
};

/* derived names: the object at +0x38 whose mutex at +0x3a8 the destructor
 * destroys (not traced further) */
struct Owner00c9e2b0 { /* derived name */
    u8 unknown0[0x3a8];
    Mutex00bed400 mutex3a8; /* +0x3a8 */
};

/* derived names: the object at 0x5938c40, whose slot 15 takes back a block
 * it gave (`call [rax+0x78]`); its other slots are not traced */
class Object05938c40 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6();             /* derived name; not traced */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    virtual void slot9();             /* derived name; not traced */
    virtual void slot10();            /* derived name; not traced */
    virtual void slot11();            /* derived name; not traced */
    virtual void slot12();            /* derived name; not traced */
    virtual void slot13();            /* derived name; not traced */
    virtual void slot14();            /* derived name; not traced */
    virtual void slot15(void *block); /* derived name */
};

extern Object05938c40 *D_5938c40;

/* derived names: the class whose vtable is at 0x16b8bb0
 * (config/vtables.derived.base.txt, stored by FUN_001bd010 and others),
 * derived from Object00c9cf90: a block at +0x28, given back to the object
 * at 0x5938c40 when the int at +0x30 is set, else released to its heap, and
 * the owner at +0x38 whose mutex is destroyed with it */
class Object016b8bb0 : public Object00c9cf90 /* derived name */
{
  public:
    virtual ~Object016b8bb0();

  private:
    u8 unknown18[0x10];
    void *block28;          /* +0x28 */
    int fromGame30;         /* +0x30 */
    Owner00c9e2b0 *owner38; /* +0x38 */
};

/* FUN_00c9e2b0 (complete) and FUN_00c9e390 (deleting): with a block held,
 * the owner's mutex destroyed, the block given back and the three fields
 * cleared; then the base's body */
Object016b8bb0::~Object016b8bb0()
{
    if (block28) {
        owner38->mutex3a8.destroy();
        if (fromGame30)
            D_5938c40->slot15(block28);
        else
            FUN_00ebf3f0(block28);
        block28 = 0;
        fromGame30 = 0;
        owner38 = 0;
    }
}
