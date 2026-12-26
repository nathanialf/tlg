/* src/include/tlg_game_object016abe10.h: the camera class whose vtable is at
 * 0x16abe10 and the cameras of the game's record that keep it (game region;
 * docs/TARGETS.md). Every name here is derived. Moved out of
 * leaf_00617af0.cpp and leaf_00613060.cpp, their object code unchanged. */
#ifndef TLG_GAME_OBJECT016ABE10_H
#define TLG_GAME_OBJECT016ABE10_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16abe10
 * (config/vtables.derived.base.txt, stored by its creator FUN_00617960,
 * which allocates 0x38 bytes), the type registered "CameraTargetExt"
 * (FUN_005fb1d0 at 0x6046b0: the size 0x38, the parent "EntityExt",
 * Object01343880, whose slots 5 to 8 its vtable holds: 0x58a0, 0x1343880,
 * 0x1af750 twice; the field "type" at +0x34, here the kind). Its
 * constructor (inlined in the creator) builds the EntityExt (+0x28 and
 * +0x30 cleared before the vtable's store, 0x617a74), reads the record,
 * makes the kind 4 and adds the camera to the game's record's cameras when
 * there are any (FUN_00613060, 0x617aa7); it is defined after the record's
 * class (tlg_game_object016a7650.h). Its complete destructor (0x617af0; the
 * deleting one 0x617c20) takes it out of the cameras when they hold it: the
 * current camera cleared when it is this kind's, the kind's slot cleared,
 * the camera removed from the list; then the root's destructor is inlined
 * (the two names). The destructor is the class's key function, so
 * leaf_00617af0.cpp emits the vtable. The other fields are not traced. */
class Object016abe10 : public Object01343880 /* derived name */
{
  public:
    inline explicit Object016abe10(const Name &name);
    virtual ~Object016abe10();

  private:
    int kind; /* +0x34: "type" */
};

static_assert(sizeof(Object016abe10) == 0x38,
              "Object016abe10: 0x38 bytes (mov edi, 0x38 at 0x617978)");

/* derived names: the cameras, the counted object at +0x40 of the game's
 * record (Object016a7650: its destructor releases it with the other
 * references): every camera (+0x1d0), one slot per kind (+0x1e8) and the
 * current one (+0x210). Nothing else of it is traced. */
class Cameras00617af0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1ac];
    Array05943280<Object016abe10 *> cameras; /* +0x1d0 */
    Object016abe10 *slots[5];                /* +0x1e8 */
    Object016abe10 *current;                 /* +0x210 */
    u8 unknown218[0x8];
    /* +0x220: what the view looks along is turned by: FUN_00719c40 turns the z axis' opposite by it
     * (0x71dc3d to 0x71dc4e). INFERRED from that one call: a rotation, the current camera's */
    Quaternion rotation; /* derived name */
};

static_assert(offsetof(Cameras00617af0, cameras) == 0x1d0 &&
                  offsetof(Cameras00617af0, slots) == 0x1e8 &&
                  offsetof(Cameras00617af0, current) == 0x210 &&
                  offsetof(Cameras00617af0, rotation) == 0x220,
              "Cameras00617af0: the cameras, the slots and the current one");

/* appends a camera to the cameras (leaf_00613060.cpp: tlg_game_array.h's
 * push, the value passed in a register and stored as it came); its only
 * caller is FUN_00617960 */
void FUN_00613060(Cameras00617af0 *cameras, Object016abe10 *camera); /* derived name */

#endif
