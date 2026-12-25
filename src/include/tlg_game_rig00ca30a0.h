/* src/include/tlg_game_rig00ca30a0.h: FUN_00ca30a0, which gives the ragdoll
 * of an object of the type D_59453d8 points to, and the part FUN_00454f40
 * and FUN_00455050 read of one of its nodes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RIG00CA30A0_H
#define TLG_GAME_RIG00CA30A0_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d2178.h"

/* the object's child of the type D_59473c8 points to, which registers as
 * "Ragdoll": main's class of it is Object016d2178 (leaf_00ca2f80.cpp; null
 * for none). Its nodes and the table of their indices by name are that
 * class's (rdNodes(), node()) */
Object016d2178 *FUN_00ca30a0(Object016b9108 *object); /* derived name */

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
