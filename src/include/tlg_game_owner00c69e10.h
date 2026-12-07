/* src/include/tlg_game_owner00c69e10.h: the buffer objects' owner with up to
 * 16 slots (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER00C69E10_H
#define TLG_GAME_OWNER00C69E10_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016baa48.h"

/* derived names: what FUN_00d51e60 makes its buffer object from: the count
 * of elements at +0x58; not traced */
struct Source00d51e60 { /* derived name */
    u8 unknown0[0x58];
    unsigned count; /* +0x58 */
};

/* derived names: an object over Object016ba268 (its name at +0xc, the
 * object at +0x38 handed back by FUN_00d51e60) with up to 16 slots of
 * counted references another thread may replace (the array at +0x60) and
 * the mask of the slots that hold something other than the game's default
 * (+0x78); 15 functions call FUN_00c69e10 (FUN_0021c670, FUN_0081b3a0 and
 * on); the class is not traced */
class Owner00c69e10 : public Object016ba268 /* derived name */
{
  public:
    /* FUN_00d51e60 (leaf_00d51e60.cpp) */
    void FUN_00d51e60(const Source00d51e60 *source);

    /* the object in a slot, none for an index past the slots or the game's
     * default (leaf_00c69e10.cpp; in line at 0x81b610 and 0x8f60c0, where
     * the test of the index stays inside a loop bounded by the count) */
    Object016baa48 *slot(int index) const; /* derived name */

    /* the copy made of the owner (leaf_008f5dd0.cpp) */
    Owner00c69e10 *FUN_008f5dd0(Object016baa48 *vertices);

    /* the vertices made again (leaf_00c69af0.cpp) */
    void FUN_00c69af0(int format, int kind, unsigned count, Object016baa48 *source, int unknown7);

    /* the wet copy of the owner (leaf_009053f0.cpp) */
    Owner00c69e10 *FUN_009053f0(const char *name, unsigned count);

    int format40; /* +0x40: the vertex format FUN_00c69af0 is given, copied by FUN_008f5dd0 */
    /* +0x44: bit 0, whether the buffer object at +0x48 keeps its data
     * itself (kind 1 or 2): the whole word stored by FUN_00c69af0
     * (0xc69de6), the bit alone by FUN_0136f790 (0x136f86d) */
    unsigned flags44;
    /* +0x48: the vertices, the buffer object made under "<name>_verts"
     * (FUN_00c69af0), replaced by FUN_0136f790 */
    AtomicRef0045c470<Object016baa48> vertices48;
    /* +0x50: the buffer object the vertices were made from (FUN_00c69af0's
     * argument); the copy FUN_008f5dd0 makes sets bit 2 of its buffer's
     * flags (`or dword ptr [rax + 0x5c], 0x4` at 0x8f5f02) */
    AtomicRef0045c470<Object016baa48> source50;
    AtomicRef0045c470<Object016b9108> unknown58;            /* +0x58: copied by FUN_009053f0 */
    Array05943280<AtomicRef0045c470<Object016b9108>> slots; /* +0x60 */
    unsigned mask78;                                        /* +0x78 */
    u32 padding7c;
    Array05943280<AtomicRef0045c470<Object016b9108>> unknown80; /* +0x80: copied by FUN_008f5dd0 */
};

/* derived name: the type of the owners (`mov rsi, [0x593a510]`,
 * FUN_008f5dd0's and FUN_00cb3d40's) */
extern Type00503fb0 *D_593a510;

/* the vertices at +0x48 replaced, the bit at +0x44 set (leaf_0136f790.cpp) */
void FUN_0136f790(Owner00c69e10 *self, Object016baa48 *vertices); /* derived name */

/* the slot at the index set (leaf_00c69e10.cpp) */
void FUN_00c69e10(Owner00c69e10 *self, int index, Object016baa48 *object); /* derived name */

#endif
