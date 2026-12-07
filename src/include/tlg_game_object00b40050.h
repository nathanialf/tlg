/* src/include/tlg_game_object00b40050.h: the twin classes whose complete
 * destructors are 0xb40050 and 0xb42e30 (game region; docs/TARGETS.md).
 * derived names throughout. */
#ifndef TLG_GAME_OBJECT00B40050_H
#define TLG_GAME_OBJECT00B40050_H

#include "tlg_game_object016cc6c0.h"

/* derived names: the part of the classes below over Object016cc6c0 with
 * RefHolder013974c0 at +0x28 (Object016c7ae8's pair of bases, the
 * holder's vptr 0x16d7b40 stored and its reference at +0x30 released by
 * the destructor, then 0x137be20), 0x100 bytes; its words from +0x38 not
 * traced (none destroyed) */
class Base00b40050 /* derived name */
    : public Object016cc6c0,
      public RefHolder013974c0
{
  protected:
    u8 unknown38[0xc8];
};

/* derived name: the same pair of bases, 0x98 bytes (0xb42e30's class) */
class Base00b42e30 /* derived name */
    : public Object016cc6c0,
      public RefHolder013974c0
{
  protected:
    u8 unknown38[0x60];
};

/* derived names: a part that is not polymorphic, so the dynamic base takes
 * +0x0 and this one +0x100 (+0x98) although it comes first: its counted reference
 * at +0x108 (+0xa0 after Base00b42e30) is released last, after Object016cc6c0's destructor (0xb40050,
 * 0xb42e30) */
struct Held00b40050 /* derived name */
{
    u8 unknown0[0x8];
    Ref00503fb0<Counted00c14bc0> held; /* +0x8 */
};

/* the class 0x1397490's derives from (leaf_01397490.cpp; vtable 0x16b5ae8
 * for that one) */
class Object00b40050 /* derived name */
    : public Held00b40050,
      public Base00b40050
{
  public:
    virtual ~Object00b40050();
};

/* the same shape over the smaller base: the class 0x139b3a0's derives
 * from (leaf_0139b3a0.cpp) */
class Object00b42e30 /* derived name */
    : public Held00b40050,
      public Base00b42e30
{
  public:
    virtual ~Object00b42e30();
};

#endif
