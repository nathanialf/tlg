/* src/include/tlg_game_object013cf2c0.h: the base whose slot 5 is 0x13cf2c0,
 * shared by the vtables at 0x16d3800, 0x16d39a8, 0x16d3c70, 0x16d3cb8,
 * 0x16d3d00, 0x16d3d48, 0x16d69c8 and 0x16d6a10 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013CF2C0_H
#define TLG_GAME_OBJECT013CF2C0_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the source at +0x10: slots 1 to 4 give the four rows of
 * the entry an index selects (FUN_013d01e0 and its siblings, slots 1 to 4 of
 * the vtable at 0x16d3798), slot 5 the entry's flags */
class Source013cf2c0 /* derived name */
{
  public:
    virtual void slot0();                   /* derived name; not traced */
    virtual Float4A slot1(int index) const; /* derived name */
    virtual Float4A slot2(int index) const; /* derived name */
    virtual Float4A slot3(int index) const; /* derived name */
    virtual Float4A slot4(int index) const; /* derived name */
    virtual u32 slot5(int index) const;     /* derived name */
};

/* derived name: four rows, as slot 5 writes them */
struct Rows013cf2c0 {
    Float4A row0;
    Float4A row1;
    Float4A row2;
    Float4A row3;
};

/* derived names: a cursor over the source's entries: slot 3 (0x13cf290)
 * tells whether the index at +0x8 has reached the source's count, slot 5
 * (0x13cf2c0) copies the current entry's rows out when its flags share a bit
 * with the mask (any entry for a zero mask) and says whether it did */
class Object013cf2c0 /* derived name */
{
  public:
    virtual void slot0();                            /* derived name; 0x1af750 */
    virtual void slot1();                            /* derived name; 0x21a00 */
    virtual void slot2();                            /* derived name; not traced */
    virtual int slot3() const;                       /* derived name; FUN_013cf290 */
    virtual void slot4();                            /* derived name; not traced */
    virtual int slot5(Rows013cf2c0 *rows, u32 mask); /* derived name */

  private:
    u32 index; /* +0x8 */
    u8 unknownc[0x4];
    Source013cf2c0 *source; /* +0x10 */
};

#endif
