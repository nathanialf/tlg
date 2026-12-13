/* src/include/tlg_game_object016a9ba8.h: the class whose vtable is at 0x16a9ba8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9BA8_H
#define TLG_GAME_OBJECT016A9BA8_H

#include "tlg_game_name.h"
#include "tlg_game_object016b2930.h"

class Object016b85e0; /* tlg_game_object016b85e0.h: the scene node */
class Object016a9ba8;

/* derived names: the class whose vtable is at 0x16a9ba8
 * (config/vtables.derived.base.txt, stored by FUN_00471620 FUN_00471830), 0x530 bytes
 * (`mov edi, 0x530` before operator new in its creator FUN_004714c0),
 * derived from Object016b2930 (its destructor ends `jmp 0xa8c1d0`), with one
 * field of its own at +0x520 (regs.txt: "SoldierAi2Ext", 0x530 bytes,
 * parent "Ai2Ext" of 0x520). */
class Object016a9ba8 : public Object016b2930 /* derived name */
{
  public:
    Object016a9ba8(const Name &name); /* FUN_00471620 */
    virtual ~Object016a9ba8();
    /* slots 5 to 9 are inherited: Object01343880's (0x58a0, 0x1343880)
     * and Object016b2930's (0xa8d620, 0xa8d6f0, 0xa8d960); its overrides
     * are slots 10, 11 and 13; 29 is its own */
    virtual void slot10(float step); /* FUN_00471930 */
    /* slot 11, FUN_00471a40: the controller started or stopped, then the
     * base class's slot 11 */
    virtual void slot11(float step);
    /* slot 13, FUN_00471ae0: slot 29, then the script function
     * "Ai2.CallPhysicsBgTick" with the pointer at +0x28, the object and the
     * step */
    virtual void callPhysicsBgTick(float step);
    /* slot 29, FUN_00471b70: slot 21 between two calls on the record the
     * owner at +0x28 gives */
    virtual void slot29(float step); /* derived name */

    /* +0x520: zeroed by the constructor with an aligned store (0x471800:
     * `vmovaps [r14+0x520], xmm0`) where every store of the base class's
     * constructor is unaligned; not traced */
    Float4A unknown520;
};

#endif
