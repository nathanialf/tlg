/* src/include/tlg_game_object016ce718.h: the reader of the table of 34
 * material names (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CE718_H
#define TLG_GAME_OBJECT016CE718_H

#include "tlg_game_enumeration00e78f90.h"
#include "tlg_game_name.h"

/* derived names: slots 2 to 4 of the vtable at 0x16ce718 (stored by
 * FUN_0069d690 and FUN_0085eb50; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a64740 returns (func_00a06650.cpp, where they
 * are defined). The accessor's return is the constant address of its static
 * (IPSCCP over the module), so the call is kept and the table is reached at
 * 0x5828630 directly. */
class Object016ce718 : public Enumeration00e78f90 /* derived name */
{
  public:
    /* kind 3 of the base (the script tables call it shifted), four bytes a
     * value, the names of the low six bits: {3, 4, 64, 0} one 16-byte store
     * from 0x1534670 / 0x1538b20, made after the 6 at +0x18 (FUN_0069d690
     * 0x6a1404 to 0x6a1415, FUN_0085eb50 0x8643d0 to 0x8643e1). INFERRED from
     * that order: the count is set last, from the bits. No destructor
     * registered (the destructor is empty) */
    Object016ce718() : Enumeration00e78f90(3, sizeof(u32)), shift(0), bits(6)
    {
        count = 1 << bits;
    }

    virtual ~Object016ce718() {}

    virtual const Name *FUN_0138db60(int index) const;
    virtual int FUN_0138db90(int index) const;
    virtual const char *FUN_0138dbc0(int index, const char *fallback) const;

  private:
    int shift; /* +0x14 */
    int bits;  /* +0x18 */
};

/* derived name: the guarded static reader at 0x5828960 (guard 0x5828958)
 * that FUN_0069d690 (0x6a13d4) and FUN_0085eb50 (0x8643a0, once a turn of
 * its loop over the 34 names) both make */
inline Object016ce718 &materialTypes05828960() /* derived name */
{
    static Object016ce718 D_5828960;
    return D_5828960;
}

#endif
