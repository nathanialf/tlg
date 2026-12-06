/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_treasure.h"

extern Name D_581e7a4; /* derived name: a name made at startup (func_008a82f0.cpp) */

/* derived names: the object whose vtable holds FUN_00883240 (its pointer at
 * 0x16af370): only its slot 16 is traced */
class Object00883240 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
    virtual void slot16(); /* derived name; not traced */
};

/* derived names: when the treasure state's names at +0x50 hold the name at
 * 0x581e7a4, that name is handed to FUN_00a1c730 and the object's slot 16
 * runs. Class and method unknown. */
void FUN_00883240(Object00883240 *self) /* derived name */
{
    if (isEquipped(D_581e7a4)) {
        handTreasureName(D_581e7a4);
        self->slot16();
    }
}
