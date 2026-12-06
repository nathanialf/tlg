/* src/include/tlg_game_object016b8b70.h: the class whose vtable is at
 * 0x16b8b70, a base of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016B8B70_H
#define TLG_GAME_OBJECT016B8B70_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16b8b70
 * (config/vtables.derived.base.txt, stored by its constructor 0xc9ac00 and
 * its complete destructor 0xc9b6e0, the row named for it, D15), derived
 * from Object016ba268 (the destructor ends in a call of 0xd30550), 0x1e8
 * bytes (the constructor's last stores at +0x1e0 and +0x1e4). Its objects
 * are entered by number in the table at 0x593b140 (FUN_00c99f90), the
 * number kept at +0x16c, 0xffffffff while out of it. The complete
 * destructor (leaf_00c9b6e0.cpp, the class's key function, so that file
 * emits the vtable) takes the object out of the table under the table's
 * lock, the last entry moved into its place; then the members' destructors
 * run, last first, and the base's. FUN_00c9bef0, slot 1, is the deleting
 * one. The classes derived from it tail-call that destructor from their own
 * (leaf_00cca6c0.cpp). The other slots are not traced. */
class Object016b8b70 : public Object016ba268 /* derived name */
{
  public:
    virtual ~Object016b8b70();

  private:
    /* +0x40 to +0x90: eleven counted references, released last first by
     * the destructor (0xc9b93d to 0xc9bec2) */
    Ref00503fb0<Object016b9108> reference40; /* +0x40 */
    Ref00503fb0<Object016b9108> reference48; /* +0x48 */
    Ref00503fb0<Object016b9108> reference50; /* +0x50 */
    Ref00503fb0<Object016b9108> reference58; /* +0x58 */
    Ref00503fb0<Object016b9108> reference60; /* +0x60 */
    Ref00503fb0<Object016b9108> reference68; /* +0x68 */
    Ref00503fb0<Object016b9108> reference70; /* +0x70 */
    Ref00503fb0<Object016b9108> reference78; /* +0x78 */
    Ref00503fb0<Object016b9108> reference80; /* +0x80 */
    Ref00503fb0<Object016b9108> reference88; /* +0x88 */
    Ref00503fb0<Object016b9108> reference90; /* +0x90 */
    u8 unknown98[0xb8];                      /* not traced */
    float unknown150;                        /* +0x150: 1.0 from the constructor */
    int unknown154;                          /* +0x154: zero from the constructor */
    u8 unknown158[0x14];

  public:
    /* +0x16c: the object's entry in the table at 0x593b140, 0xffffffff
     * while it has none (0xc9b684) */
    u32 number;

  private:
    int unknown170; /* +0x170: 1 from the constructor */
    u8 unknown174[0x4];
    /* +0x178: an array whose elements have no destructor (only its block
     * is given back, 0xc9b8fc); the element type is not traced */
    Array05943280<u32> values178;
    Object0134f620 references190; /* +0x190: torn down by 0x134f620 */
    u8 unknown1a8[0x14];
    Name name1bc;                             /* +0x1bc */
    u8 unknown1c0[0x18];                      /* floats from the constructor; not traced */
    Ref00503fb0<Object016b9108> reference1d8; /* +0x1d8 */
    int unknown1e0;                           /* +0x1e0: zero from the constructor */
    int unknown1e4;                           /* +0x1e4: zero from the constructor */
};

/* derived names: the table of 0x1000 objects by number at 0x593b140, its
 * count at 0x593b13c and its spin lock at 0x593b138; filled by FUN_00c99f90,
 * emptied by the destructor above, read by FUN_00c9aac0 */
extern Lock059458a4 D_593b138;            /* derived name */
extern u32 D_593b13c;                     /* derived name */
extern Object016b8b70 *D_593b140[0x1000]; /* derived name */

#endif
