/* src/include/tlg_game_object016a86c0.h: a named visitor of the condor's
 * parts and the parameters one kind of it hands them (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A86C0_H
#define TLG_GAME_OBJECT016A86C0_H

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: what FUN_0033a400 is given: three floats (the script's
 * numbers, FUN_003387b0) and three 32-bit values at +0x2a8 to +0x3b0 */
struct Argument0033a400 { /* derived name */
    u8 unknown0[0x2a8];
    u32 unknown2a8;
    u8 unknown2ac[0x94];
    u32 unknown340;
    u32 unknown344;
    u8 unknown348[0x58];
    float unknown3a0;
    u8 unknown3a4[0x8];
    float unknown3ac;
    float unknown3b0;
};

/* derived names: the vtable at 0x16c7528 (its pointer at 0x16c7538, stored
 * by FUN_003387b0 and FUN_0039de50 as their visitors end): one slot, the
 * empty visit (0x1af750, the shared empty body), and a name at +0x8 that
 * the destructor releases after the vptr is stored again */
class Object016c7528 /* derived name */
{
  public:
    explicit Object016c7528(const Name &name) : name(name) {}

    ~Object016c7528() {}

    virtual void visit(Argument0033a400 *argument) {} /* derived name */

    Name name; /* +0x8 */
};

/* derived names: the vtable at 0x16a86c0 (its pointer at 0x16a86d0, stored
 * by FUN_003387b0): six values copied into each visited object
 * (FUN_0033a400) */
class Object016a86c0 : public Object016c7528 /* derived name */
{
  public:
    Object016a86c0(const Name &name, float unknownc, float unknown10, float unknown14,
                   u32 unknown18, u32 unknown1c, u32 unknown20)
        : Object016c7528(name), unknownc(unknownc), unknown10(unknown10), unknown14(unknown14),
          unknown18(unknown18), unknown1c(unknown1c), unknown20(unknown20)
    {
    }

    virtual void visit(Argument0033a400 *argument); /* FUN_0033a400 */

    float unknownc;  /* +0xc */
    float unknown10; /* +0x10 */
    float unknown14; /* +0x14 */
    u32 unknown18;   /* +0x18 */
    u32 unknown1c;   /* +0x1c */
    u32 unknown20;   /* +0x20 */
};

#endif
