/* src/include/tlg_game_collection00214e10.h: a member that resets an
 * Object00214e10 when it is destroyed (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_COLLECTION00214E10_H
#define TLG_GAME_COLLECTION00214E10_H

#include "tlg_types.h"
#include "tlg_game_frame.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_result013685a0.h"

/* derived names: the class whose complete destructor is 0x2150c0 (its row
 * named for it, D15); FUN_00214e10 is its reset (leaf_00214e10.cpp), whose
 * stores give the fields below; FUN_00216780 runs it while its int at +0x8 is
 * set (Object016acb20's slot 14, leaf_00766e50.cpp). Not traced further. */
class Object00214e10 /* derived name */
{
  public:
    /* FUN_00214e10's constructor, 0x2148f0 (not written; its row named for
     * it, D15): the two ints stored at +0x64 and +0x68; every direct caller
     * passes zero for both */
    Object00214e10(int unknown64, int unknown68);
    virtual ~Object00214e10();
    int FUN_00216780(); /* derived name: not traced */

    /* derived names: the first record filled from a hit, reset without one
     * (0x2155f0); then the frame placed (0x215b90: +0x10 and +0x20 stored,
     * nothing returned). Neither written */
    int FUN_002155f0(const Result013685a0 &hit);
    void FUN_00215b90(const Float4A &rotation, const Float4A &position);

    /* derived name: two points handed to the held object or the query (2 or
     * 3 at +0x8: 0x21611f), 1 when they were (0x21652a); not traced further */
    int FUN_002160f0(const Float4A &first, const Float4A &second);

    /* the two ints the constructor stores set again (FUN_013dc0d0 gives 1
     * and 2: one qword store at +0x64) */
    void reset(int value64, int value68) /* derived name */
    {
        unknown64 = value64;
        unknown68 = value68;
    }

    int unknown8; /* +0x8 */

    Frame016c1128 frame10;                     /* +0x10 */
    AtomicRef0045c470<Object016b9108> held30;  /* +0x30 */
    Ref00503fb0<Object016b85e0> node38;        /* +0x38 */
    Frame016c1128 frame40;                     /* +0x40 */
    int unknown60;                             /* +0x60 */
    int unknown64;                             /* +0x64: from the constructor */
    int unknown68;                             /* +0x68: from the constructor */
    Member013455b0 member70;                   /* +0x70 */
    AtomicRef0045c470<Object016c70d0> held120; /* +0x120 */
    Result013685a0 records130[3];              /* +0x130 */
    Float4A unknown280;                        /* +0x280 */
    Float4A unknown290;                        /* +0x290 */
    Frame016c1128 frame2a0;                    /* +0x2a0: a copy of +0x10 */
};

void FUN_00214e10(Object00214e10 *self);

static_assert(sizeof(Object00214e10) == 0x2c0, "Object00214e10");

#endif
