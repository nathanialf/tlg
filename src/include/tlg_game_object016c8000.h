/* src/include/tlg_game_object016c8000.h: the class whose vtable is at
 * 0x16c8000 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C8000_H
#define TLG_GAME_OBJECT016C8000_H

#include "tlg_game_array.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_entry0134b7a0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_table0135b360.h"

class Object016ab238; /* tlg_game_object016ab238.h */

/* derived names: the class whose vtable is at 0x16c8000
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00be6da0
 * and its complete destructor 0xbe79b0, its row named for it, D15), derived
 * from the root class Object016b9108 (the constructor first calls the
 * root's, 0xcb6310; the destructor ends in the root's body, the names at
 * +0x10 and +0xc dropped). Its fields run from +0x24 to +0x3aa0 (the
 * constructor's last store, a word at +0x3a9c; Object016ab238's own begin
 * at +0x3aa0). The members below are the ones its complete destructor
 * 0xbe79b0 (leaf_00be79b0.cpp, the class's key function, so that file emits
 * the vtable) tears down, last first, after its body's call of
 * FUN_00be81e0; the rest is not traced. FUN_00be7df0, slot 1, is the
 * deleting one. Its size and the fields at +0x60, +0x68 and +0x88 are those
 * the type "AnimationExt" registers (FUN_00be6470, 0xbe6be4; size 0x3aa0,
 * parent "EntityExt"; tlg_game_characteranimationext.h). Its parent is
 * EntityExt (Object01343880, tlg_game_node.h: the node at +0x28 and the
 * int at +0x30 cleared before the vptr, 0xbe6dcb and 0xbe6dd4) and its
 * second base the link Base016d2068 at +0x38 (one 16-byte store of zero
 * before the vptr, 0xbe6de6, as Object016b7e18's): FUN_00bed710 puts the
 * object in the list at +0x48 of the holder through it, unless linked. */
class Object016c8000 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016c8000(const Name &name); /* FUN_00be6da0 */
    virtual ~Object016c8000();
    /* slot 13 of 0x16c8000 (0x16c8078; Object016ab238 keeps it, 0x16ab2b0),
     * FUN_00be7f00 (leaf_00be7f00.cpp): the component's own heap made once */
    virtual void slot13(); /* derived name */

    friend void FUN_005267a0(Object016ab238 *object);

  private:
    Name name48; /* +0x48 */
    u8 unknown4c[0x4];
    Name name50; /* +0x50 */
    u8 unknown54[0x4];
    /* +0x58: the joints its heap is sized for (FUN_00be7f00) */
    unsigned jointCount; /* derived name */
    u8 unknown5c[0x4];
    /* +0x60: "BhvNode", the graph (FUN_00be7f00 reads its nodes' count) */
    Ref00503fb0<AnimationGraph> graph; /* derived name */
    /* +0x68: "BhvNode" again: the graph whose clips FUN_005267a0 stops, its nodes read at its +0x48
     * (0x526900) */
    Ref00503fb0<AnimationGraph> graph68; /* derived name */
    Object0134f620 references70;         /* +0x70 */
    Name name88;                         /* +0x88 */
    u8 unknown8c[0x8];
    /* +0x94: held by FUN_005267a0 from its first instruction to its last (0x5267cc, 0x526968) */
    Lock059458a4 lock94; /* derived name */
    u8 unknown98[0x8];
    Object016b7e70 objecta0; /* +0xa0 */
    u8 unknownf8[0x88];
    /* +0x180: the component's own heap, put in by compare-and-swap
     * (FUN_00be7f00) */
    Ref00503fb0<Owner05943280> heap; /* derived name */
    u8 unknown188[0x21a0 - 0x188];
    Table0135b360 table21a0;       /* +0x21a0 */
    Table0135b360 table25c4;       /* +0x25c4 */
    Array05943280<Name> names29e8; /* +0x29e8 */
    u8 unknown2a00[0x8];
    NameTable<Entry0134b7a0, 512> table2a08; /* +0x2a08 */
    Array05943280<u32> values3a28;           /* +0x3a28: elements not traced */
    /* +0x3a40: four arrays of references, torn down as an array is, the
     * last first, the first's address formed before the loop (`lea r14,
     * [r15+0x3a40]` before the call for +0x3a88) */
    Object0134f620 references3a40[4];
};

/* the first call of Object016c8000's destructor: it empties the table at
 * +0x2a08 among others (not traced) */
void FUN_00be81e0(Object016c8000 *object);

#endif
