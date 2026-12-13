/* src/include/tlg_game_object016ba630.h: the class whose vtable is at
 * 0x16ba630 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016BA630_H
#define TLG_GAME_OBJECT016BA630_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_rotation.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an entry of the table below: a hash, a name and a value
 * with nothing to release (not traced) */
struct Entry016ba630 {
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    s16 value; /* +0x8: the bone's index in the array (FUN_00d49500) */
    u8 unknownA[0x6];
    Entry016ba630 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16ba630
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d49070
 * and its destructor FUN_00d49260), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down: an array of
 * counted references at +0x238, a heap block at +0x250, a table of 64
 * buckets of named entries at +0x260 and a counted reference at +0x480.
 * Registered as "Skeleton" (regs.txt: 0x490 bytes, parent "Entity",
 * FUN_00e10cd0 0xe48e54: "Bone" +0x238, "charaScale" +0x258,
 * "SkeletonDataBind" +0x480); its creator FUN_00d49070 inlines the
 * constructor after the base's 0xc55320: the array's lock word at +0x24c
 * stored (0xd491c5) makes the array the locked one. */
class Object016ba630 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the array
     * empty, no heap block, the scale 1.0, then +0x25c and the table's
     * buckets and lists cleared by one memset of 0x214 bytes (0xd491ed),
     * the table's sizes and count, and the reference empty */
    Object016ba630(const Name &name)
        : Object016b85e0(name), transforms(0), charaScale(1.0f), unknown25c(0)
    {
    }

    virtual ~Object016ba630();
    void rebuild();     /* derived name */
    void updateWorld(); /* derived name */

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> array238; /* +0x238: "Bone" */
    Transforms00beee10 *transforms;                      /* +0x250: derived name (FUN_00d49500) */
    float charaScale;                                    /* +0x258: "charaScale" */
    int unknown25c;                                      /* +0x25c: 0 from the constructor */
    NameTable<Entry016ba630, 64> table260;               /* +0x260 */
    Ref00503fb0<Object016b9108> held480;                 /* +0x480: "SkeletonDataBind" */
};

extern Type00503fb0 *D_5948ec8; /* derived name: the type of Object016ba630 */

#endif
