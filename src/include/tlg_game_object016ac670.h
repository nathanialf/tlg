/* src/include/tlg_game_object016ac670.h: the class whose vtable is at 0x16ac670
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AC670_H
#define TLG_GAME_OBJECT016AC670_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016c7810.h"

/* derived names: the members at +0x50 and +0x2be0 of the class below,
 * 0x2920 bytes each, not polymorphic: their complete destructor is
 * 0x1362e30 (its row named for it, D15; called only from the class's
 * destructor, `lea rdi, [r13+0x2be0]; call 0x1362e30` first and `lea rdi,
 * [r13+0x50]` last). Not written; the fields are not traced. */
class Member01362e30 /* derived name */
{
  public:
    ~Member01362e30();

  private:
    u8 unknown0[0x2920];
};

/* derived names: an entry of the two tables of the class below: a Name at
 * +0x4 (released when the table is emptied), the next entry at +0x10; the
 * rest is not traced */
struct Entry016ac670 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name4;        /* +0x4 */
    u8 unknown8[0x8];
    Entry016ac670 *next; /* +0x10 */
};

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016ac670 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16ac670
 * (config/vtables.derived.base.txt, stored by FUN_006d2bf0 FUN_006d5ba0),
 * 0x5500 bytes (`mov edi, 0x5500` before operator new in its creator
 * FUN_0069d530), derived from Object016c78d0 (its destructor ends with a
 * jump to that class's, FUN_007b1d50). Its constructor is not written. The
 * fields are typed from the destructor (FUN_006d5ba0, leaf_006d5ba0.cpp,
 * the class's key function): a pool closed and let go first, then the
 * members from the last: two Member01362e30 at +0x50 and +0x2be0 around a
 * pool reference at +0x2978 and two tables of 32 buckets at +0x29a0 and
 * +0x2ac0. FUN_006d5ee0, slot 1, is the deleting destructor. */
class Object016ac670 : public Object016c78d0 /* derived name */
{
  public:
    Object016ac670(const Name &name); /* 0x6d2bf0, its row named after it (D15) */
    virtual ~Object016ac670();

    virtual void slot9();            /* derived name; 0x6d5f00 */
    virtual void slot10();           /* derived name; 0x6d62b0: not traced */
    virtual void slot11(float rate); /* derived name; 0x6d9db0: not traced */

  private:
    u8 unknown4c[0x4];
    Member01362e30 member50; /* +0x50 */
    u8 unknown2970[0x8];
    PoolRef01343090<Pool016ac670> pool2978; /* +0x2978 */
    u8 unknown2980[0x20];
    NameTable<Entry016ac670, 32> table29a0; /* +0x29a0 */
    NameTable<Entry016ac670, 32> table2ac0; /* +0x2ac0 */
    Member01362e30 member2be0;              /* +0x2be0 */
};

#endif
