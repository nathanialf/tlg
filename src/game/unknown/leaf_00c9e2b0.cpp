/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_mutex00bed400.h"

/* derived names: the object at +0x38 whose mutex at +0x3a8 the destructor
 * destroys (not traced further) */
struct Owner00c9e2b0 { /* derived name (tlg_game_object016b8bb0.h) */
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
