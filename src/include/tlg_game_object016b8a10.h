/* src/include/tlg_game_object016b8a10.h: the class whose vtable is at
 * 0x16b8a10 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B8A10_H
#define TLG_GAME_OBJECT016B8A10_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bda38.h"

/* derived name: the objects the array holds (counted, derived from the
 * root class); not traced. The array's destructor over them is
 * leaf_00c92310.cpp's alone, so the link inlines it in the class's
 * destructor there, as the base shows (no call to 0x134f620 for it) */
class Element016b8a10 : public Object016b9108
{
};

/* derived names: the class whose vtable is at 0x16b8a10
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00c92020
 * and its destructor FUN_00c92310), derived from Object016ba268 (the class
 * whose destructor is 0xd30550): the base's slots and fields are not
 * traced, so the bytes below the first member here are the base's or this
 * class's. Its own fields are traced where the destructor tears them down
 * (three counted references from +0x40 and an array of them at +0x58, its
 * owner index at +0x68 from the constructor), and from the constructor
 * FUN_00c92020 (the factory FUN_00c91dc0's 0x80 bytes): an index and its
 * weight at +0x70 and an int at +0x78. The factory is the one the type
 * registered as "Material" names (FUN_00e10cd0 at 0xe40801: 0x80 bytes,
 * "definition" at +0x50, "textures" at +0x58, "color" at +0x70). */
class Object016b8a10 : public Object016ba268 /* derived name */
{
  public:
    /* 0xc92020: the base's constructor inlined, the members in their
     * order, then two of the references set from the record at +0x38 of
     * the global record (read once) and the third emptied */
    Object016b8a10(const Name &name);
    virtual ~Object016b8a10();

    /* the definition, read under a reference of its own (the count raised,
     * then dropped, 0xd2d634 to 0xd2d6c3); defined in the class's file */
    Object016b8b70 *materialDefinition() const; /* derived name */

    /* +0x40, +0x48: an emitter's two textures (FUN_00e86d70) */
    Ref00503fb0<Object016b9108> held40;
    Ref00503fb0<Object016b9108> held48;
    Ref00503fb0<Object016b8b70> definition; /* +0x50: registered, a "MaterialDefinition" */

  private:
    /* +0x58: an array of references, each released, then its block */
    Array002e2940<Ref00503fb0<Element016b8a10>> array58;

  public:
    Weight00c9ac00 weight70; /* +0x70: registered "color", copied whole (0xd2daac) */

    /* +0x78: zero from the constructor; bits 0 to 2 an emitter's blend mode
     * (FUN_00e86d70) */
    unsigned flags78; /* derived name */
};

#endif
