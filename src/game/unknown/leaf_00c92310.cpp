/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bda38.h"

/* derived name: the objects the array holds (counted, derived from the
 * root class); not traced. The array's destructor over them is this unit's
 * alone, so the link inlines it in the destructor below, as the base shows
 * (no call to 0x134f620 for it) */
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
 * weight at +0x70 and an int at +0x78. */
class Object016b8a10 : public Object016ba268 /* derived name */
{
  public:
    /* 0xc92020: the base's constructor inlined, the members in their
     * order, then two of the references set from the record at +0x38 of
     * the global record (read once) and the third emptied */
    Object016b8a10(const Name &name);
    virtual ~Object016b8a10();

  private:
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    /* +0x58: an array of references, each released, then its block */
    Array002e2940<Ref00503fb0<Element016b8a10>> array58;
    Weight00c9ac00 weight70; /* +0x70 */
    int unknown78;           /* +0x78: zero from the constructor */
};

// NONMATCHING: 44/196, 749/749 bytes in a mini with leaf_0139e0d0.cpp (2 compiles; the TLS reads are the
// module's initial-exec form; rows c92310 and c925b0 equal single-unit and in the mini): every store, the
// three exchanges and their releases are the base's; left: the first exchange's old value, the members'
// zero, is taken by GVN's load PRE into the loop's entry here (`xor ebx, ebx; ...; jmp` into the loop),
// the base reads it at the loop's head (0xc92100), as FUN_00c9ac00's first exchange does
Object016b8a10::Object016b8a10(const Name &name) : Object016ba268(name), unknown78(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    held40.set(defaults->unknown30);
    held48.set(defaults->unknown50);
    held50.clear();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_00d30550 runs
 * as a tail call. FUN_00c925b0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016b8a10::~Object016b8a10() {}
