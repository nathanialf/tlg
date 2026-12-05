/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"

/* derived names: the complete destructor FUN_0083df00 of the class at
 * 0x16aed28 (tlg_game_object016aed28.h): the int at +0x558 and the
 * contacts cleared, then the members torn down, last first (the array of
 * references by 0x134f620, the four names, the table, the name at +0x2cc,
 * the four references), then the node's destructor as a tail call.
 * FUN_0083e350, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016aed28::~Object016aed28()
{
    unknown558 = 0;
    clearContacts();
}

/* NONMATCHING _ZN14Object016aed28C2ERK4Name (0x83dcb0): 55/57, the zero of +0x530 after the store of +0x558 (base: before). MemCpyOpt
 * (3.7.1 tryMergingIntoMemset) merges the four zero floats into a memset placed where its scan stops, past
 * +0x558's zero, at +0x554's -1; the base's IR had the clear of +0x530 ended before +0x558 at the unit stage
 * (an in-place memset or a scan stopped by a memory read that the link folds). */
/* derived name: the constructor (FUN_0083dcb0, called by the factory
 * FUN_0083da00 and the constructors of the classes over it): the node's
 * constructor and the link's ends, the members from the list (the table's buckets cleared with
 * the name before them in one memset), then the registered values set in
 * the body and the shape marked changed in the root's flags */
Object016aed28::Object016aed28(const Name &name) : LinkEnds016aed28(name), lock(0)
{
    unknown2b8 = 0;
    unknown4f4 = 0;
    unknown4f8 = 0xc4;
    unknown4fc.color = 0xffc0c0c0;
    unknown4fc.scale = 1.0f;
    unknown504 = 180.0f;
    unknown508 = 0.0f;
    unknown50c = 1.0f;
    unknown520 = Float4A(1.5f, 1.5f, 1.5f, 1.5f);
    unknown530 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown558 = 0;
    unknown554 = -1;
    unknown2c0 = -1;
    unknown57c = 0;
    unknown2bc = 0;
    unknown578 = 1.0f;
    unknown510 = 360.0f;
    unknown550 = 0;
    flags |= 0x10;
}
