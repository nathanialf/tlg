/* src/include/tlg_game_object016c71d0.h: the class whose vtable is at 0x16c71d0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C71D0_H
#define TLG_GAME_OBJECT016C71D0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_namelist.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16c7208
 * (config/vtables.derived.base.txt, stored by FUN_0021c020): two words at
 * +0x8 (0 and 4 from the constructor, as Object016cac70's), a list of 64
 * named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. Its
 * destructor is its key function (leaf_01346b90.cpp). */
class Object016c7208 /* derived name */
{
  public:
    Object016c7208() : unknown8(0), unknownC(4) {}

    virtual ~Object016c7208();

  private:
    u32 unknown8;                    /* +0x8 */
    u32 unknownC;                    /* +0xc */
    NamedValueList013883d0<64> list; /* +0x10 */
};

/* derived name: what the array at +0x50 of the class below holds: a counted
 * object of a class no other array of the game holds (the array's
 * destructor is in line in FUN_01346cc0, where the arrays of the root
 * class's references are calls of FUN_0134f620; cookbook 6801). Not
 * traced. */
class Element016c71d0;

/* derived names: the class whose vtable is at 0x16c71d0
 * (config/vtables.derived.base.txt, stored by FUN_0021c020 FUN_01346cc0), 0x280 bytes
 * (`mov edi, 0x280` before operator new in its creator FUN_00218b90),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0021c020 (leaf_01346b90.cpp) makes the members empty in order and
 * clears the two words at +0x44 and +0x48. Its fields are traced where the
 * destructor (FUN_01346cc0, leaf_01346b90.cpp) tears them down, the last
 * first: the list at +0x68, the array of counted references at +0x50, the
 * name at +0x40, the array of names at +0x28. */
class Object016c71d0 : public Object016b9108 /* derived name */
{
  public:
    Object016c71d0(const Name &name); /* FUN_0021c020 */
    virtual ~Object016c71d0();

  private:
    u8 unknown24[0x4];
    Array01343a80<Name> names28;                        /* +0x28: its lock at +0x3c made free */
    Name name40;                                        /* +0x40 */
    u32 unknown44;                                      /* +0x44: zero from the constructor */
    u32 unknown48;                                      /* +0x48: zero from the constructor */
    u32 unknown4c;                                      /* +0x4c: not set by the constructor */
    Array01343a80<Ref00503fb0<Element016c71d0>> held50; /* +0x50: its lock at +0x64 made free */
    Object016c7208 list68;                              /* +0x68 */
};

#endif
