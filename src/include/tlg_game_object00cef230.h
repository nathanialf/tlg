/* src/include/tlg_game_object00cef230.h: the physics world's body a
 * PhysicsExt holds at +0x48 and the record it is made in (game region;
 * docs/TARGETS.md), moved from tlg_game_object00eb2af0.h and
 * tlg_game_rigidbodyext.h (which includes this header before its classes).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00CEF230_H
#define TLG_GAME_OBJECT00CEF230_H

#include "tlg_hk_reflect.h"
#include "tlg_game_creation.h"
#include "tlg_game_listslot.h"

class PhysicsExt;

/* derived names: the physics record a body holds at +0x28: its world at
 * +0x38 and the lock at +0x70 taken around a change to it */
struct Record00eb2af0 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *world; /* +0x38: the worlds, 0x720 bytes each (slot 6 indexes them) */
    /* +0x40: each world's box, 0x20 bytes: a body outside its world's is taken
     * out of it (0xeb30a4 to 0xeb30e0) */
    hkAabb *bounds;
    u8 unknown48[0x28];
    Lock059458a4 lock; /* +0x70 */
};

/* derived names: the base of every body, whose vtable is at 0x16b97f8
 * (leaf_00cef230.cpp, its destructor defined empty there). Slot 15 of the
 * world's component (FUN_00ea8520) makes each body the same way up to
 * +0x34 (0xea856c to 0xea85cb for a body of type 0): the link's index -1
 * and list 0 at +0x8, the type at +0x18 (0, 1, 2, 4 or 6, or the
 * component's own at +0x50 for the 0x38-byte body of vtable 0x16d35e0,
 * 0xea9f09), the component at +0x20 with its link back (+0x48), the record
 * at +0x28 and 0 at +0x30; then each class's own tail, the first id at
 * +0x34 (0x7fffffff, the invalid id, 0xea85c3; the 0x38-byte body a word
 * of a counter, 0xea9f69). The word at
 * +0x34 is each class's own, in this one's tail padding: a body's id
 * (tlg_game_object00eb2af0.h), a constraint's (tlg_game_object016be878.h). */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    /* the component's link and this object's dropped together (0x13b0486,
     * and the component's destructor 0xced570); defined after PhysicsExt in
     * tlg_game_rigidbodyext.h */
    inline void detach(); /* derived name */

    ListLink<Object00cef230> slot; /* +0x8 */
    int physicsType18;             /* +0x18: the component's type */
    PhysicsExt *ext20; /* +0x20: the component whose body this is (slot 8 at 0xeb3aa0 reads it) */
    Record00eb2af0 *record28; /* +0x28 */
    u32 unknown30;
};

#endif
