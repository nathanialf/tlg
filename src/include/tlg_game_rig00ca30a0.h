/* src/include/tlg_game_rig00ca30a0.h: the object FUN_00ca30a0 gives for an
 * object of the type D_59453d8 points to, as FUN_00454f40 and FUN_00455050
 * read it (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RIG00CA30A0_H
#define TLG_GAME_RIG00CA30A0_H

#include "tlg_game_indices00d10a20.h"
#include "tlg_game_object016b85e0.h"

/* derived names: its nodes (+0x240) and the table of their indices by name
 * at +0x4b8 (the layout of Indices00d10a20's first table: 64 buckets by the
 * name's index, the index at +0x8 of the entry, negative for none) */
struct Rig00ca30a0 { /* derived name */
    u8 unknown0[0x240];
    Object016b85e0 **nodes; /* +0x240 */
    unsigned nodeCount;     /* +0x248: searched unsigned (FUN_01225d40) */
    u8 unknown24c[0x26c];
    IndexTable00d10a20 indices; /* +0x4b8 */

    Object016b85e0 *nodeAt(int index) const /* derived name */
    {
        return nodes[index];
    }

    /* the node a name names, null for none */
    Object016b85e0 *node(const Name &name) const
    {
        if (const IndexEntry00d10a20 *entry = indices.find(name.index)) {
            const int index = entry->value;
            if (index >= 0)
                return nodes[index];
        }
        return 0;
    }
};

/* the rig of an object of the type D_59453d8 points to (not traced) */
Rig00ca30a0 *FUN_00ca30a0(Object016b9108 *object); /* derived name */

/* derived names: a triangle of the mesh below, 0x28 bytes: its three
 * corners and the bits of the slots it belongs to (FUN_013e96f0 tests them
 * against the bits of a list of slot names, tlg_game_slots00d0c810.h) */
struct Triangle05945e10 { /* derived name */
    float corners[3][3];  /* +0x0 */
    u32 slots;            /* +0x24 */
};

/* derived names: the triangles a part below holds (FUN_013e96f0) */
struct Mesh05945e10 { /* derived name */
    u8 unknown0[0x28];
    const Triangle05945e10 *triangles; /* +0x28 */
    unsigned triangleCount;            /* +0x30 */
};

/* derived names: the part of the type D_5945e10 points to that the node
 * named by the name at 0x57d5368 has: bit 0 of its flags at +0x20 set when
 * the int at +0x58 is changed, which FUN_00454f40 compares with 1; its
 * mesh at +0x68, which FUN_013e96f0 reads only where the int is not 0 */
class Part05945e10 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x34];
    int state58; /* +0x58 */
    u8 unknown5c[0xc];
    const Mesh05945e10 *mesh; /* +0x68 */
};

extern Type00503fb0 *D_5945e10; /* derived name: the part's type */
extern Type00503fb0 *D_59453d8; /* derived name */
extern const Name D_57d5368;    /* derived name: the node's name */

#endif
