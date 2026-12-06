/* src/include/tlg_game_object016aa320.h: the class whose vtable is at 0x16aa320
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA320_H
#define TLG_GAME_OBJECT016AA320_H

#include "tlg_game_array.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aa0d0.h"

/* derived names: the three names the destructor takes its links out
 * under, defined with the type's other names in func_004bace0.cpp */
extern Name D_57d84f4;
extern Name D_57d84f8;
extern Name D_57d84fc;

/* derived names: an element of the array at +0x5d0 of Object016aa320, 32
 * bytes (`shl rcx, 5`), a Name first; the rest not traced */
struct Entry016aa320 { /* derived name */
    Name name;         /* +0x0 */
    u8 unknown4[0x1c];
};

/* derived names: the class whose vtable is at 0x16aa320
 * (config/vtables.derived.base.txt, stored by FUN_004b7d80 FUN_004b8390), 0x5f0 bytes
 * (`mov edi, 0x5f0` before operator new in its creator FUN_004b7c20),
 * derived from Object016aa0d0 (its constructor stores that class's vtable
 * first); slots 6, 9 and 11 are its own too (0x40b0, 0x4b8c60, 0x4ba5f0), not declared here. Its constructor
 * FUN_004b7d80 is not written. Its complete destructor FUN_004b8390 takes
 * the held object's two links out and empties the reference, then the
 * members' destructors run last first and the base's as a tail call;
 * FUN_004b8b00, slot 1, is the deleting one. The destructor is the class's
 * key function, so its file (leaf_004b8390.cpp) emits the vtable. */
class Object016aa320 : public Object016aa0d0 /* derived name */
{
  public:
    Object016aa320(const Name &name); /* FUN_004b7d80 */
    virtual ~Object016aa320();
    int slot7() const;             /* FUN_004ba620: one point */
    Float4 slot8(int index) const; /* FUN_004ba630: the point at +0xa0 */

  private:
    u8 unknown60[0xa0 - 0x60];
    Float4 unknowna0; /* +0xa0: the point slot 8 hands back */
    u8 unknownb0[0x4e0 - 0xb0];
    AtomicRef0045c470<Object016b9108> reference4e0; /* +0x4e0 */
    Name name4e8;                                   /* +0x4e8 */
    u8 unknown4ec[0x4];
    Array05943280<Name> names4f0; /* +0x4f0 */
    Array05943280<Name> names508; /* +0x508 */
    Array05943280<Name> names520; /* +0x520 */
    Array05943280<Name> names538; /* +0x538 */
    Array05943280<Name> names550; /* +0x550 */
    Name name568;                 /* +0x568 */
    u8 unknown56c[0x5b8 - 0x56c];
    AtomicRef0045c470<Object016b9108> reference5b8; /* +0x5b8 */
    AtomicRef0045c470<Object016b9108> reference5c0; /* +0x5c0 */
    /* +0x5c8: the linked object, its two links taken out by the destructor */
    AtomicRef0045c470<Object016bdb18> linked5c8;
    Array05943280<Entry016aa320> entries5d0; /* +0x5d0 */
    u8 unknown5e8[0x8];
};

#endif
