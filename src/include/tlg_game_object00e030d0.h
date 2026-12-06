/* derived names: a class whose vtable is at 0x16bd600 (stored by FUN_00c027c0
 * and FUN_00e030d0): slot 0, FUN_00e030d0, the complete destructor, which clears
 * the two pointers at +0x60 and +0x68 (one 16-byte store), slot 1,
 * FUN_00e030f0, the deleting one (operator delete of the object; the stores
 * are dead before it). The vtable is named by ruling
 * (config/vtables.derived.base.txt, from this destructor's store) and is the
 * game's: the base stores it PC-relative, as the game module compiles a
 * vtable of its own region. */
#ifndef TLG_GAME_OBJECT00E030D0_H
#define TLG_GAME_OBJECT00E030D0_H

#include "tlg_libc.h"

class Object00e030d0 /* derived name */
{
  public:
    /* an int of -1 at +0x8 and the rest clear (0xc027f8: `mov dword [rax +
     * 0x10], 0xffffffff` and 100 bytes of zero from +0x14 of a record that
     * holds one at +0x8) */
    Object00e030d0() : unknown8(-1), unknown60(0), unknown68(0)
    {
        memset(unknownc, 0, sizeof(unknownc));
    }

    virtual ~Object00e030d0();

  private:
    int unknown8; /* +0x8 */
    unsigned char unknownc[0x54];
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
};

/* derived names: a record of 0x78 bytes, made by FUN_00c027c0 in a node's
 * storage and destroyed there by FUN_00c06190: an int, clear when made, and
 * an Object00e030d0 at +0x8. Its fields are not traced. */
struct Record00c027c0 { /* derived name */

    Record00c027c0() : unknown0(0) {}

    int unknown0;
    Object00e030d0 held8; /* +0x8 */
};

#endif
