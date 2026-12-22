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

/* derived names: the 0x70-byte record, three of them at +0x130 of
 * Object00214e10; what it holds is not traced past the values reset()
 * gives (0x214fd4 to 0x215014) */
struct Record00214e10 { /* derived name */

    void reset() /* derived name */
    {
        unknown0.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown10.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown20 = 0;
        unknown24 = -1;
        unknown60 = -1;
        unknown64 = 0;
        unknown68 = 0;
    }

    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    int unknown20;     /* +0x20 */
    int unknown24;     /* +0x24 */
    u8 unknown28[0x38];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    int unknown68; /* +0x68 */
};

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
    Record00214e10 records130[3];              /* +0x130 */
    Float4A unknown280;                        /* +0x280 */
    Float4A unknown290;                        /* +0x290 */
    Frame016c1128 frame2a0;                    /* +0x2a0: a copy of +0x10 */
};

void FUN_00214e10(Object00214e10 *self);

static_assert(sizeof(Object00214e10) == 0x2c0, "Object00214e10");

#endif
