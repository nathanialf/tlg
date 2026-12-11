/* src/include/tlg_game_object013e99e0.h: the object that keeps the triangles
 * it takes from a node's mesh (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT013E99E0_H
#define TLG_GAME_OBJECT013E99E0_H

#include "tlg_types.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: what FUN_013e96f0 asks about each triangle before it
 * takes it: the object at +0x20, when there is one, is asked through its
 * slot 2 with the triangle's index (0x13e98ab); 0 passes the triangle
 * over. The other slots and fields are not traced. */
class Tester013e96f0 /* derived name */
{
  public:
    virtual void unknownVirtual0();
    virtual void unknownVirtual1();
    virtual int test(const int *index); /* derived name */
};

struct Filter013e96f0 { /* derived name */
    u8 unknown0[0x20];
    Tester013e96f0 *tester; /* +0x20 */
};

/* the array's members the base keeps out of line (FUN_01005130,
 * FUN_01005270: leaf_01005130.cpp, leaf_01005270.cpp) */
extern template void Array05943280<Entry013e9a00>::clear();
extern template void Array05943280<Entry013e9a00>::push(const Entry013e9a00 &);

/* derived names: a class whose vtable is at 0x16d5120
 * (config/vtables.derived.base.txt): slot 0 its complete destructor, slot 1
 * the deleting one; its member at +0x8 an array of
 * tlg_game_object0139b6b0.h's triangles, which FUN_013e96f0 fills. */
class Object013e99e0 /* derived name */
{
  public:
    virtual ~Object013e99e0();

    /* FUN_013e96f0 */
    bool fill(Object016b85e0 *node, const char *slots, const Filter013e96f0 *filter);

  private:
    Object013e9a00 unknown8; /* +0x8 */
};

#endif
