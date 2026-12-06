/* src/include/tlg_game_object016adf60.h: the class whose vtable is at 0x16adf60
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ADF60_H
#define TLG_GAME_OBJECT016ADF60_H

#include "tlg_math.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cb7d0.h"

/* FUN_00c63220, the new object of links the constructor holds at +0xe8
 * (0x80 from 0x7b288d), is declared with the links
 * (tlg_game_links00c63970.h) */

/* derived names: the class whose vtable is at 0x16adf60
 * (config/vtables.derived.base.txt, stored by FUN_007b2850 FUN_007b2a80 FUN_007b2b40), 0x130 bytes
 * (`mov edi, 0x130` before operator new in its creator FUN_007b26f0),
 * derived from Object016cb7d0 (its destructor 0x7b2a80 tail-calls 0x13671a0,
 * which tail-calls 0xced570: the chain Object016cb7d0, Object00ced570,
 * Object01343880, Object016b9108; the constructor 0x7b2850 calls 0xcb6310,
 * the root's constructor, with the bases' constructors inlined). Its fields
 * are typed from the constructor's stores and the destructor's release of
 * +0xe8, and are not traced further. */
class Object016adf60 : public Object016cb7d0 /* derived name */
{
  public:
    Object016adf60(const Name &name); /* 0x7b2850, its row named after it (D15) */
    virtual ~Object016adf60();

    /* the links of the object at +0xe8 taken out and the reference emptied
     * (leaf_007b2c00.cpp), called first by the destructor */
    friend void FUN_007b2c00(Object016adf60 *self);

  private:
    u8 unknown78[0x8];
    int unknown80;    /* +0x80 */
    int unknown84;    /* +0x84 */
    int unknown88;    /* +0x88 */
    Float4 unknown8c; /* +0x8c: the x axis (FLOAT4_X: `mov eax, 0x3f800000; vmovd xmm2, eax`) */
    Float4 unknown9c; /* +0x9c: the x axis */
    u8 unknownac[0x4];
    Float4 rotationb0; /* +0xb0: (0, 0, 0, 1) from the constructor */
    Float4 rotationc0; /* +0xc0: (0, 0, 0, 1) from the constructor */
    float unknownd0;   /* +0xd0: 1 from the constructor */
    int unknownd4;     /* +0xd4 */
    u8 unknownd8[0x4];
    int unknowndc; /* +0xdc */
    int unknowne0; /* +0xe0 */
    u8 unknowne4[0x4];
    /* +0xe8: set by compare-and-swap in the constructor (0x7b2996) */
    AtomicRef0045c470<Object016bdb18> unknowne8;
    int unknownf0; /* +0xf0 */
    u8 unknownf4[0x2c];
    float unknown120; /* +0x120: -1, then 0.1 from the constructor's body */
    int unknown124;   /* +0x124 */
    u8 unknown128[0x8];
};

#endif
