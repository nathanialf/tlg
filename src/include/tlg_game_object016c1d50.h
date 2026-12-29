#ifndef TLG_GAME_OBJECT016C1D50_H
#define TLG_GAME_OBJECT016C1D50_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d30f0.h"
#include "tlg_game_predictclip00f37480.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16c1d50
 * (config/vtables.derived.base.txt, stored by FUN_012010e0 and FUN_01478390):
 * thirteen slots. Its fields are traced where the destructor tears them
 * down and the constructor FUN_012010e0 makes them: four names at +0x10 and
 * a fifth at +0x24, three arrays of 16-byte vectors at +0xf0 (the
 * constructor sizes them 5, 2 and 2), and the object of the vtable at
 * 0x16d3750 at +0x260. The rest is not traced. */
class Object016c1d50 /* derived name */
{
  public:
    virtual ~Object016c1d50();
    virtual void slot2();                               /* derived name: 0x1af750; not traced */
    virtual void slot3(const Context00f37480 *context); /* derived name: FUN_01201960 */
    virtual void slot4();                               /* derived name: 0x1af750; not traced */
    virtual void slot5();                               /* derived name: 0x1af750; not traced */
    virtual void slot6();                               /* derived name: 0x1af750; not traced */
    virtual void slot7();                               /* derived name: 0x1202a80; not traced */
    virtual void slot8();                               /* derived name: 0x1203d30; not traced */
    virtual void slot9();                               /* derived name: 0x7fac0; not traced */
    virtual void slot10();                              /* derived name: 0x1477ef0; not traced */
    virtual void slot11();                              /* derived name: 0x42d0; not traced */
    virtual void slot12();                              /* derived name: 0x1477a70; not traced */

  private:
    void *owner8; /* +0x8: the constructor's argument */
    Name name10;  /* +0x10 */
    Name name14;  /* +0x14 */
    Name name18;  /* +0x18 */
    Name name1c;  /* +0x1c */
    int unknown20;
    Name name24; /* +0x24 */
    u8 unknown28[0x28];
    u64 unknown50; /* +0x50: cleared with the next by slot 3 (0xf374bd) */
    u64 unknown58; /* +0x58 */
    u8 unknown60[0x80];
    int unknowne0; /* +0xe0: cleared by slot 3 */
    int unknowne4; /* +0xe4: cleared by slot 3 */
    u8 unknowne8[0x8];
    Array05943280<Vec4> vectorsF0;  /* +0xf0 */
    Array05943280<Vec4> vectors108; /* +0x108 */
    Array05943280<Vec4> vectors120; /* +0x120 */
    u8 unknown138[0x18];
    Frame016c1128 frames150[4]; /* +0x150: the rig's joints in the predicted pose */
    Frame016c1128 frames1d0[4]; /* +0x1d0: the same of the other side */
    u8 unknown250[0x10];
    Object013d30f0 member260; /* +0x260 */
};

#endif
