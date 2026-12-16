/* src/include/tlg_game_object016b6fe8.h: the class whose vtable is at
 * 0x16b6fe8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6FE8_H
#define TLG_GAME_OBJECT016B6FE8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: an element of the arrays below with nothing to release
 * (not traced) */
struct Element00b84d10 {
    u8 unknown0[0x4];
};

/* derived names: an entry of the table below: a hash, a name and an array
 * of indices (its block released when the entry is destroyed). The array
 * carries an int of its own at +0x1c (FUN_00b85030: `mov dword [r15+0x1c],
 * 0` after the allocator's index at +0x18) and holds 32-bit values
 * (`mov [rax+r15*4], ecx`) */
struct Entry00b84d10 {
    u32 hash;                 /* +0x0 */
    Name name;                /* +0x4 */
    Array002e2940<int> value; /* +0x8 */
    Entry00b84d10 *next;      /* +0x20 */
};

static_assert(sizeof(Entry00b84d10) == 0x28, "Entry00b84d10 size");

/* derived names: the class whose vtable is at 0x16b6fe8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b83d50
 * and its destructor FUN_00b84d10), derived from Object016b9108: its slots
 * 2 to 4 are the base's. Its fields are traced where the destructor tears
 * them down: a name at +0x28, an array of names at +0x30, two arrays at
 * +0x48 and +0x60 and a table of 32 buckets of named entries at +0x78,
 * which FUN_00b85030 fills with the index of each name of the array at
 * +0x30. The type FUN_00b83fb0 registers as "PoseSnapshot" (0x5835f08,
 * 0x198 bytes; regs.txt): mode +0x24, snapshotName +0x28, nodeList +0x30,
 * posList +0x48, rotList +0x60; each list with its lock (the creator stores
 * zero at +0x44, +0x5c and +0x74). */
class Object016b6fe8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b83d50 (0xb83e5d to 0xb83f6f): the mode
     * and the name zero, the three lists empty, then the table */
    Object016b6fe8(const Name &name) : Object016b9108(name), mode(0) {}

    virtual ~Object016b6fe8();

    int mode;                                  /* +0x24: "mode" */
    Name name28;                               /* +0x28: "snapshotName" */
    Array01343a80<Name> names30;               /* +0x30: "nodeList" */
    Array01343a80<Element00b84d10> elements48; /* +0x48: "posList" */
    Array01343a80<Element00b84d10> elements60; /* +0x60: "rotList" */
    NameTable<Entry00b84d10, 32> table78;      /* +0x78 */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835f08]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5835f08;

#endif
