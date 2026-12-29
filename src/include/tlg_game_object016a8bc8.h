/* src/include/tlg_game_object016a8bc8.h: the class whose vtable is at 0x16a8bc8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8BC8_H
#define TLG_GAME_OBJECT016A8BC8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots00370c20.h"

/* derived names: the 0x50-byte elements of Object016a8bc8's array at
 * +0xe8 (`lea rsi, [rcx+rcx*4]; shl rsi, 4`): a Name at +0x40, released by
 * the element's destructor; the rest is not traced */
struct Entry016a8bc8_e8 { /* derived name */
    u8 unknown0[0x40];
    Name name40; /* +0x40 */
    u8 unknown44[0xc];
};

class Object016a8430; /* tlg_game_object016a8430.h: the condor ("CondorAi2Ext") */

/* derived names: the class whose vtable is at 0x16a8bc8
 * (config/vtables.derived.base.txt, stored by FUN_0036c400 FUN_0036c7b0), 0x130 bytes
 * (`mov edi, 0x130` before operator new in its creator FUN_0036c2a0),
 * the registered "CondorAi2Controller" (type 0x57cfad8, 0x255ff2), which the condor holds at
 * +0x6b8, derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0036c400 (leaf_0036c7b0.cpp) clears the members, takes the object's
 * name into +0x120 and ends in reset(). Its fields are traced where its destructor
 * FUN_0036c7b0, the key function (leaf_0036c7b0.cpp), tears them down,
 * last first. */
class Object016a8bc8 : public Object016b9108 /* derived name */
{
  public:
    Object016a8bc8(const Name &name); /* FUN_0036c400 */
    virtual ~Object016a8bc8();

    /* FUN_0036c540 (func_003711a0.cpp: it reads that file's own VECTOR_W
     * and VECTOR_Z), called by the constructor and FUN_00301810 */
    void reset(); /* derived name */

    /* derived name: bit 0 of +0x54, with which FUN_003bcdc0 leaves the condor's paths as they are (0x3bcdea, 0x3bce13) */
    int keepsPaths() const
    {
        return unknown54 & 1;
    }

  private:
    Name name24; /* +0x24: not traced */
    /* +0x28: emptied by compare-and-swap (reset()), dropped the plain way
     * by the destructor */
    AtomicRef0045c470<Object016b9108> held28;
    Float4 unknown30; /* +0x30 */
    int unknown40;    /* +0x40 */
    /* +0x44 to +0x4c: three floats, not ints: reset() clears them with
     * three dword stores beside the int at +0x50 that it sets to 3, which
     * four ints of one type would have made one 16-byte store */
    float unknown44; /* +0x44 */
    float unknown48; /* +0x48 */
    float unknown4c; /* +0x4c */
    int unknown50;   /* +0x50: 3 after reset() */
    int unknown54;   /* +0x54 */
    Name name58;     /* +0x58: not traced */
    int unknown5c;   /* +0x5c */
    int unknown60;   /* +0x60 */
    u8 unknown64[0xc];
    Float4A unknown70; /* +0x70 */
    Float4 unknown80;  /* +0x80: (0, 0, 0, 1) after reset() */
    int unknown90;     /* +0x90 */
    int unknown94;     /* +0x94 */
    int unknown98;     /* +0x98 */
    u8 unknown9c[0x4];
    int unknownA0; /* +0xa0 */
    u8 unknownA4[0xc];
    Float4A unknownB0; /* +0xb0 */
    Float4 unknownC0;  /* +0xc0: (0, 0, 1, 0) after reset() */
    Name nameD0;       /* +0xd0: the empty name after reset() */
    u8 unknownD4[0xc];
    int unknownE0; /* +0xe0: 0 from the constructor's body */
    u8 unknownE4[0x4];

  public:
    /* +0xe8 and +0x100: each with its lock word at +0x14 (+0xfc, +0x114),
     * stored by the constructor after the owner's index, the thread's heap
     * read again for the second array (cookbook 13341) */
    Array01343a80<Entry016a8bc8_e8> entriesE8; /* +0xe8 */
    /* +0x100: the numbered names FUN_00370e40 takes from; their base is the
     * object's own name */
    Slots00370c20 slots;

    /* what the space check of a name has come to: whether there is one, and
     * its slot's two ints (object016a8bc8_spacecheckresult.cpp). Held in line
     * by its one caller, the script's "CondorReceiveSpaceCheck"
     * (FUN_003352f0) */
    int spaceCheckResult(const Name &key, int *state, int *result) const; /* derived name */

  private:
    u8 unknown128[0x8];
};

/* derived names: takes a numbered name from the controller's set and makes
 * the thing for the condor from two paths (leaf_00370e40.cpp); the script's
 * "CondorRequestSpaceCheckByVectors" calls it (FUN_00334c40) */
int FUN_00370e40(Object016a8bc8 *self, Object016a8430 *object,
                 const Array05943280<Float4A> *forwardPath,
                 const Array05943280<Float4A> *backwardPath, Name *out, int mode, const Name &kind,
                 int mark);

/* derived names: the same from two paths of the condor's (leaf_00370820.cpp); the
 * script's "CondorRequestSpaceCheck" calls it (FUN_00334620) */
int FUN_00370820(Object016a8bc8 *self, Object016a8430 *object, class Object016ab1d8 *forward,
                 class Object016ab1d8 *backward, Name *out, int mode, const Name &kind, int mark);

#endif
