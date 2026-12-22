/* src/include/tlg_game_object016be610.h: the class whose vtable is at
 * 0x16be610 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE610_H
#define TLG_GAME_OBJECT016BE610_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object00cef230.h"
#include "tlg_lib_unknown.h"

/* derived names: an entry of the table at +0x8 of Object016be610, 0x18
 * bytes (`movabs rax, 0x1800000200` in the creator: 512 buckets of 0x18
 * bytes): the hash, the name, 8 bytes not traced, the next */
struct Entry016be610 /* derived name */
{
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    u8 unknown8[0x8];
    Entry016be610 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16be610
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e992b0, where
 * its constructor is inlined, and by its destructor FUN_00ea4cd0). 0x1058
 * bytes (`mov edi, 0x1058` before operator new in the creator). The
 * destructor is the class's key function (leaf_00ea4cd0.cpp), so that unit
 * emits the vtable and the destructors. */
class Object016be610 /* derived name */
{
  public:
    /* inlined in the creator: the vptr, the table empty (its buckets and
     * lists in one memset of 0x1010 bytes from +0x8), then everything from
     * +0x1028 to +0x1052 zero */
    Object016be610()
        : pages1028(0), materials1030(0), motionProperties1038(0), bodyQualities1040(0),
          bodies1048(0), bodyCount1050(0)
    {
    }

    virtual ~Object016be610();

    /* called by the creator on the new object (a tail call): the buffer and
     * the four library objects made, the qualities set up from a default
     * description; 1, or 0 once one could not be had */
    int FUN_00ea4f80(); /* derived name */

    /* slot 16, FUN_00eaa870 (leaf_00eaa870.cpp): a body handed back: one of
     * type 7 is taken out of the table below, then the body is deleted */
    void FUN_00eaa870(Object00cef230 *body); /* derived name */

  private:
    NameTable<Entry016be610, 512> entries8; /* +0x8 */
    /* +0x1028: four library objects, their constructors' calls in
     * FUN_00ea4f80 (0xea4fdf, 0xea5024, 0xea5066, 0xea509f), each dropped by
     * the destructor when set, the last first */
    PageAllocator *pages1028;
    hknpMaterialLibrary *materials1030;
    hknpMotionPropertiesLibrary *motionProperties1038;
    hknpBodyQualityLibrary *bodyQualities1040;
    /* +0x1048: the bodies of type 7, 0x400 at most (0xea9e16), each holding
     * its index here at +0x34 (0xea9f69); deleted by the destructor */
    Object00cef230 **bodies1048;
    u16 bodyCount1050; /* +0x1050: how many are in the table */
};

#endif
