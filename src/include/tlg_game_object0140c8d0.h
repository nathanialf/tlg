/* src/include/tlg_game_object0140c8d0.h: the members of the two classes
 * whose destructors are 0x10c7430 and 0x12d32a0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0140C8D0_H
#define TLG_GAME_OBJECT0140C8D0_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object0140ccc0.h"
#include "tlg_game_record0140c1c0.h"

/* derived name: a 16-bit count other threads raise while they work on
 * these objects (FUN_010f17f0 raises it around its call); the two
 * destructors wait for it to be zero (`xor ecx, ecx; xor eax, eax; lock
 * cmpxchg word [0x5823544], cx; je` at 0x10c74ed and 0x12d335d, yielding
 * between attempts) */
extern short D_5823544;

/* derived names: the 0x960-byte member whose destructor is FUN_0140c8d0
 * (four of them from +0x1370 of the two holders, destroyed last first:
 * `lea rdi, [r14+0x2f90]; lea rbx, [r14+0x1370]; call 0x140c8d0` at
 * 0x10c781e). Not polymorphic. Three records (tlg_game_record0140c1c0.h),
 * 0x2d0 bytes apart from +0x10: the destructor is theirs in line, last
 * first, each record's five arrays last first (+0x1d0, +0x1b8, +0x1a0,
 * +0xc0, +0x10 of the record: the blocks at +0x780, +0x768, +0x750,
 * +0x670, +0x5c0, then +0x4b0 to +0x2f0, then +0x1e0 to +0x20 of the
 * object), and nothing else. The rest is not traced. */
class Object0140c8d0 /* derived name */
{
  public:
    ~Object0140c8d0();

    void FUN_010ce940(); /* derived name */
    void FUN_012da7b0(); /* derived name */

  private:
    u8 unknown0[0x10];
    Record0140c1c0 record10;  /* +0x10 */
    Record0140c1c0 record2e0; /* +0x2e0 */
    Record0140c1c0 record5b0; /* +0x5b0 */
    u8 unknown880[0xe0];
};

/* derived names: the class whose vtable is at 0x16d5980 (four slots; the
 * row of config/vtables.derived.base.txt names it), the member at +0x230 of
 * the class whose destructor is FUN_010c7430, which holds its destructor
 * inlined: the vtable stored, then `lea rdi, [r14+0x2c0]; call 0x140ccc0`
 * for the part at +0x90. No destructor of its own in the executable.
 * 0x1140 bytes to the member after it. The slots are not traced. */
class Object016d5980 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknown8[0x88];
    Object0140ccc0 part90; /* +0x90 */
};

/* derived names: the class whose vtable is at 0x16d7d60 (four slots; the
 * row of config/vtables.derived.base.txt names it), the member at +0x230 of
 * the class whose destructor is FUN_012d32a0, which holds its destructor
 * inlined: the vtable stored, then `lea rdi, [r14+0x2c0]; call 0x140ccc0`
 * for the part at +0x90. No destructor of its own in the executable.
 * 0x1140 bytes to the member after it. The slots are not traced. */
class Object016d7d60 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    u8 unknown8[0x88];
    Object0140ccc0 part90; /* +0x90 */
};

#endif
