/* src/include/tlg_game_object016ab6b0.h: the class whose vtable is at 0x16ab6b0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB6B0_H
#define TLG_GAME_OBJECT016AB6B0_H

#include "tlg_game_name.h"
#include "tlg_game_object016cb108.h"
#include "tlg_simd.h"

/* derived names: a class between Object016cb108 and Object016ab6b0: its
 * words at +0x188..+0x194 (0, 0, -1, -1, one 16-byte constant store) are
 * stored before Object016ab6b0's vptr (`vmovups [rbx+0x188], xmm0` ahead of
 * `mov [rbx], rax` at 0x57c2ae), so they are made by a base's constructor;
 * its own vtable store is overwritten and dropped */
class Base016ab6b0 : public Object016cb108 /* derived name */
{
  public:
    Base016ab6b0(const Name &name)
        : Object016cb108(name), unknown188(0), unknown18c(0), unknown190(-1), unknown194(-1)
    {
    }

  private:
    int unknown188; /* +0x188: zero */
    int unknown18c; /* +0x18c: zero */
    int unknown190; /* +0x190: -1 */
    int unknown194; /* +0x194: -1 */
};

/* derived names: the words at +0x1a0 of Object016ab6b0: a point copied in
 * whole (`vmovaps`), a word FUN_0050a300 hands to its owner, and two words
 * at +0x1bc and +0x1c0 of the object that FUN_0050a300 copies */
struct Aim016ab6b0 { /* derived name */
    Vec4 point;      /* +0x0 */
    int complete;    /* +0x10 */
    u8 unknown14[0x8];
    int value1c; /* +0x1c */
};

/* derived names: the class whose vtable is at 0x16ab6b0
 * (config/vtables.derived.base.txt, stored by FUN_0057c270), 0x1d0 bytes
 * (`mov edi, 0x1d0` before operator new in its creator FUN_0057c110),
 * derived from Object016cb108 (FUN_0057c270 calls FUN_013589f0 first) through
 * Base016ab6b0. Its destructor is defined empty out of line (0x57c670, slot
 * 0, `jmp 0x1358d70`; slot 1, 0x57c680, the deleting one): its own members
 * need no release. Fields from the constructor's stores. */
class Object016ab6b0 : public Base016ab6b0 /* derived name */
{
  public:
    Object016ab6b0(const Name &name); /* FUN_0057c270 */
    virtual ~Object016ab6b0();

    /* +0x198: 1 while the light holds a point (FUN_0050a300 sets it with
     * the point at +0x1a0) */
    int hasPoint198;
    u8 unknown19c[0x4];
    /* +0x1a0: zero from the constructor, one 32-byte store */
    Aim016ab6b0 aim1a0;
    int value1c0; /* +0x1c0: zero */
    u8 unknown1c4[0xc];
};

#endif
