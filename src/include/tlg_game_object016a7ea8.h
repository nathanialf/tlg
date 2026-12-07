/* src/include/tlg_game_object016a7ea8.h: the class whose vtable is at
 * 0x16a7ea8 and the class over it at 0x16a7f18 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7EA8_H
#define TLG_GAME_OBJECT016A7EA8_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

class Object016bdb18; /* tlg_game_object016bdb18.h */

/* derived names: the class whose vtable is at 0x16a7ea8
 * (config/vtables.derived.base.txt, stored by FUN_002ae3c0 FUN_002aec50),
 * derived from Object016b85e0 (its constructor 0x2ae3c0 first calls that
 * class's constructor 0xc55320). 0x420 bytes (`mov edi, 0x420` before
 * operator new in its creator FUN_002aa650);
 * its destructor FUN_002aec50 (the row named for it, D15; leaf_002aec50.cpp,
 * the key function's file) has no body of its own: the members' destructors
 * run last first (the shape object's at +0x390 in line) and the base's as a
 * tail call. Its fields are traced where its destructor releases them and
 * where the type's handler empties them (FUN_002ae240). */
class Object016a7ea8 : public Object016b85e0 /* derived name */
{
  public:
    Object016a7ea8(const Name &name); /* 0x2ae3c0, its row named after it (D15) */
    virtual ~Object016a7ea8();

    /* the marker's events "Marker.%s.enter" and "Marker.%s.leave" for the
     * name at +0x29c linked to the reference (FUN_00c633b0), the name kept
     * at +0x2a0 (FUN_002b0170, called by FUN_002c4300 and FUN_002c5b40 with
     * the owner's reference at +0x28) */
    void linkMarker(AtomicRef0045c470<Object016bdb18> &reference); /* derived name */

    /* the same events taken out again for the name kept at +0x2a0
     * (FUN_00c63970), the name emptied (FUN_002b03c0, called by FUN_002c4710
     * and FUN_002c5b40) */
    void unlinkMarker(AtomicRef0045c470<Object016bdb18> &reference); /* derived name */

    /* derived name: an entry of the array at +0x268, 16 bytes aligned to 8
     * (the block reallocated with alignment 8): two Names, released second
     * first (`[r12+rbx+4]` then `[r12+rbx]`), then a field no function
     * here touches */
    struct Entry {
        Name first;     /* +0x0 */
        Name second;    /* +0x4 */
        void *unknown8; /* +0x8: not traced */
    };

  private:
    Name name238; /* +0x238 */
    Name name23c; /* +0x23c */
    Name name240; /* +0x240 */
    Name name244; /* +0x244 */
    u8 unknown248[0x8];

  public:
    Array05943280<Name> names250;    /* +0x250 */
    Array05943280<Entry> entries268; /* +0x268 */
    u8 unknown280[0x8];
    /* +0x288: state bits, cleared with the arrays (FUN_002ae240): 2 and 4
     * ask the owner's slots 8 and 9 for the volume, 8 and 0x10 ask for them
     * on the next pass, 0x200 set by slot 8 under the owner's int at +0x60
     * (FUN_002c5880) */
    unsigned flags288;
    Name name28c; /* +0x28c */

  private:
    u8 unknown290[0x8];
    Name name298; /* +0x298 */

  public:
    /* +0x29c: set, only a volume with flag 0x20 takes a target (FUN_003f18f0); a Name, released by the
     * destructor */
    Name name29c;

  private:
    Name name2a0; /* +0x2a0 */
    Name name2a4; /* +0x2a4 */
    u8 unknown2a8[0x4];
    Name name2ac; /* +0x2ac */
    Name name2b0; /* +0x2b0 */
    u8 unknown2b4[0x3c];
    Array05943280<Name> names2f0; /* +0x2f0 */
    Object0134f620 references308; /* +0x308 */
    Name name320;                 /* +0x320 */
    u8 unknown324[0x4];
    Array05943280<Array05943280<u32>> arrays328; /* +0x328: elements' values not traced */
    u8 unknown340[0x10];
    Object0134f620 references350; /* +0x350 */
    Array05943280<u32> values368; /* +0x368: elements not traced */
    u8 unknown380[0x10];
    Object0134a810 shape390; /* +0x390 (vptr 0x16c7338) */
};

/* derived name: the counted object the array of references of the class
 * below refers to; nothing of it is traced but its base. */
class Node002b5080 : public Object016b9108 /* derived name */
{
};

/* derived name: a path of the record below: its points, 16 bytes each, an
 * array at +0x28 (FUN_002b5750 reads the count at +0x8 and steps by 16) */
struct Path002b5510 /* derived name */
{
    u8 unknown0[0x28];
    Array05943280<Float4> points; /* +0x28 */
};

/* derived name: the counted record at +0x498 of the class below: two arrays
 * of paths, the first used when it is not empty and its first path has
 * points, else the second (FUN_002b5510) */
class Paths002b5510 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Array05943280<Path002b5510 *> first;  /* +0x28 */
    Array05943280<Path002b5510 *> second; /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16a7f18
 * (config/vtables.derived.base.txt, stored by FUN_002b4bf0 FUN_002b5080),
 * derived from Object016a7ea8. Its members are traced only where the
 * destructor releases them: two arrays of Names at +0x420 and +0x438,
 * counted references at +0x450 and +0x498 with an array of them at +0x480
 * between (references to a class of its own: its destructor is inlined), an
 * array of counted references at +0x4a0 (FUN_0134f620) and blocks at +0x538
 * and +0x550. */
class Object016a7f18 : public Object016a7ea8 /* derived name */
{
  public:
    Object016a7f18(const Name &name); /* 0x2b4bf0, its row named after it (D15) */
    virtual ~Object016a7f18();

  private:
    Array05943280<Name> names420; /* +0x420 */
    Array05943280<Name> names438; /* +0x438 */

  public:
    /* +0x450, +0x498, +0x4a0: read by the free function FUN_002b5510 (the
     * nearest point of the paths) */
    AtomicRef0045c470<Object016b85e0> held450; /* +0x450: a scene node (its +0x140 read) */

  private:
    u8 unknown458[0x28];
    Array05943280<AtomicRef0045c470<Node002b5080>> refs480; /* +0x480 */

  public:
    AtomicRef0045c470<Paths002b5510> held498; /* +0x498 */
    Object0134f620 refs4a0; /* +0x4a0: the first a scene node (its position read) */

  private:
    u8 unknown4b8[0x80];
    OwnedBlock05943280 block538; /* +0x538 */
    u8 unknown540[0x10];
    OwnedBlock05943280 block550; /* +0x550 */
    u8 unknown558[0x18];         /* to the 0x570 bytes its creator FUN_002b1070 allocates */
};

#endif
