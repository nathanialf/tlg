/* src/include/tlg_game_object0047dd90.h: the text buffer of the script
 * table printer and its owner (leaf_0047dd90.cpp, FUN_0047dea0). */
#ifndef TLG_GAME_OBJECT0047DD90_H
#define TLG_GAME_OBJECT0047DD90_H

#include "tlg_types.h"

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16a9e30 (stored by FUN_0047a6e0): slot 0 the complete destructor, slot 1
 * the deleting one (operator delete of the object). Slot 2 returns the text at
 * +0x8 (slot 3 appends a character at +0x8 plus the int at +0x2000c and sets
 * the bool at +0x20010 when full, slot 4 appends a string through slot 3, slot
 * 5 returns the bool, FUN_0047de50). */
class Object0047dd90 /* derived name */
{
  public:
    /* in line in FUN_0047a6e0 (0x47a738 to 0x47a749): an empty text */
    Object0047dd90()
    {
        length = 0;
        text[0] = 0;
        overflowed = false;
    }

    virtual ~Object0047dd90();
    virtual const char *FUN_0047ddb0();            /* derived name */
    virtual void FUN_0047ddc0(char character);     /* derived name */
    virtual void FUN_0047de10(const char *string); /* derived name; not traced past the append */
    virtual bool FUN_0047de50();                   /* derived name */

  private:
    char text
        [131076]; /* +0x8: 0x20000 characters, the slot-3 method writes "..." over the last three when full */
    int length;      /* +0x2000c */
    bool overflowed; /* +0x20010, slot 5 returns it */
};

/* derived names: the owner of an Object0047dd90, the vtable at 0x16a9dc8
 * (stored by FUN_0047a6e0, which also stores 0x16a9e30; FUN_0047dd70 and
 * FUN_0047de60, its destructors, call slot 1 of the object at +0x8, its
 * deleting destructor). Slots 2 and 4 (FUN_0047de90, FUN_0047e310) pass on
 * to FUN_0047dea0, which appends a script value to the buffer as text; slots
 * 9 and 10 (FUN_0047dd60, FUN_0047e4d0) call slots 2 and 5 of the buffer as
 * tail calls. Class and methods unknown. */
struct Object0047dea0 { /* derived name */
    u8 unknown0[8];
    Object0047dd90 *buffer; /* +0x8 */
};

/* the same as its maker sees it: FUN_0047a6e0 makes one on its stack, the
 * buffer a new one (0x47a712) and the int zero (0x47a722) */
class Object0047dd70 /* derived name */
{
  public:
    Object0047dd70() : buffer(new Object0047dd90), unknown10(0) {}

    virtual ~Object0047dd70();

    Object0047dd90 *buffer; /* +0x8: owned */
    int unknown10;          /* +0x10 */
};

#endif
