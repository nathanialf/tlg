/* src/include/tlg_game_object013a3900.h: the objects of the two lists the
 * object at +0xb8 of the one at 0x5938c40 keeps (Object016b7c28; game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013A3900_H
#define TLG_GAME_OBJECT013A3900_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"

/* derived names: an object of the first list (+0x48): its links at +0x38 (FUN_013a3900,
 * 0x13a3a50 to 0x13a3a78); 0x3aa0 bytes (FUN_00bed8c0's distance), the rest not
 * traced. FUN_00bedaa0 calls slot 9 with the frame's time when the int at
 * +0x30 is set, else slot 11 */
class Object013a3900 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    virtual void slot9(float value); /* derived name */
    virtual void slot10();           /* derived name; not traced */
    virtual void slot11();           /* derived name */

    int unknown48;
    /* +0x4c: bit 1 chooses the word its job is given (0x13a49b6), bit 5 the job's flags
     * (0x13a494f) */
    u32 flags;
    int unknown50;
    int order;     /* +0x54: objects of one order in a row share a group (0x13a4908) */
    int unknown58; /* +0x58: the second key of FUN_00bed8c0 */
    u8 unknown5c[0x30];
    int unknown8c;
    int unknown90;
    u8 unknown94[0x3a0c];
};

/* derived names: an object of the second list (+0x80), its links at +0x38
 * too (0x13a42d0); FUN_00bffb10 is called with the frame's time for each
 * whose int at +0x30 is set (0x13a4846) */
class Object00bffb10 : public Object01343880, public Base016d2068 /* derived name */
{
};

void FUN_00bffb10(Object00bffb10 *object, float time); /* derived name */

/* every link of an owner taken out of the name table's entries (leaf_00c1a320.cpp) */
void FUN_00c1a320(const Counted00c14bc0 *owner); /* derived name */

/* the comparator of the first list's objects (leaf_00bed8c0.cpp) */
int FUN_00bed8c0(const void *a, const void *b); /* derived name */

#endif
