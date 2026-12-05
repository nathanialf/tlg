/* src/include/tlg_game_object016aaa40.h: the class whose vtable is at 0x16aaa40
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAA40_H
#define TLG_GAME_OBJECT016AAA40_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 8-byte element of arrays of the classes over
 * Object016aaa40 (+0x208 of those FUN_004bfb50, FUN_004e1d20 and FUN_004ee8f0
 * tear down, +0x1f0 of FUN_004d05c0's: the name of each released, 8 bytes
 * apart); the other field is not traced */
struct Entry016aaa40 /* derived name */
{
    Name name;
    u32 unknown4;
};

/* derived names: the class whose vtable is at 0x16aaa40
 * (config/vtables.derived.base.txt, stored by FUN_00500940 FUN_00500bf0), 0x1a0 bytes
 * (`mov edi, 0x1a0` before operator new in its creator FUN_005007b0),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_00500940 is not written, and its fields are not traced. */
class Object016aaa40 : public Object016b9108 /* derived name */
{
  public:
    Object016aaa40(const Name &name); /* FUN_00500940 */
    virtual ~Object016aaa40();

  protected:
    /* called first with the object by the destructors of the classes over
     * this one (0x4bfb68, 0x4d05d8, 0x4e1d38, 0x4e8088,
     * 0x4ee908); not traced */
    void FUN_00502f90(); /* derived name */

  private:
    u8 unknown24[0x17c];
};

#endif
