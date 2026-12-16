/* src/include/tlg_game_object016a9ae0.h: the class whose vtable is at
 * 0x16a9ae0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9AE0_H
#define TLG_GAME_OBJECT016A9AE0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a9ae0
 * (config/vtables.derived.base.txt, stored by its factory FUN_00462d40, which
 * allocates 0x1e0 bytes, and by its destructor FUN_00463070), derived from
 * the root class Object016b9108 (the destructor ends in the root's body:
 * its vptr stored, the names at +0x10 and +0xc released). Its fields are
 * traced where the destructor tears them down. The destructor is the
 * class's key function (leaf_00463070.cpp), so that unit emits the vtable
 * and the destructors. */
class Object016a9ae0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00462d40: the root's constructor, the vptr,
     * then every member's own (the names empty, the arrays empty with the
     * calling thread's heap, the reference null; each entry's name empty,
     * its first word not stored: 0x462f92 up to 0x46318c) (SensorInfo, regs
     * FUN_00490100 0x494cdf: 0x1e0 bytes, parent 0x5949950, no fields) */
    Object016a9ae0(const Name &name) : Object016b9108(name) {}

    virtual ~Object016a9ae0();

  private:
    /* an entry of the table at +0x110: its name second (`[r12 + rbx +
     * 0x18c]`, the last entry's name first) */
    struct Entry {    /* derived name */
        u32 unknown0; /* not traced */
        Name name;
    };

    /* called first by the destructor with the object (0x463089); not traced */
    void FUN_004635a0(); /* derived name */

    Name name24;                 /* +0x24 */
    Array01343a80<Name> names28; /* +0x28 */
    Array01343a80<Name> names40; /* +0x40 */
    Array01343a80<Name> names58; /* +0x58 */
    Array01343a80<Name> names70; /* +0x70 */
    Array01343a80<Name> names88; /* +0x88 */
    u8 unknowna0[0x8];
    Name namea8; /* +0xa8 */
    u8 unknownac[0x34];
    Name namee0; /* +0xe0 */
    u8 unknowne4[0x4];
    Ref00503fb0<Object016b9108> helde8; /* +0xe8 */
    u8 unknownf0[0x18];
    void *unknown108;  /* +0x108: cleared by the destructor after FUN_004635a0; not traced */
    Entry entries[16]; /* +0x110 */
    u8 unknown190[0x50];
};

/* derived name: the type of Object016a9ae0 (SensorInfo) */
extern Type00503fb0 *D_57d5610;

#endif
