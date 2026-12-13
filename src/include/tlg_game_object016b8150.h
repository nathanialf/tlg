/* src/include/tlg_game_object016b8150.h: the class whose vtable is at 0x016b8150 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8150_H
#define TLG_GAME_OBJECT016B8150_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the table below: a hash, a name and a value
 * with nothing to release (not traced) */
struct Entry00c1bb30 {
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    u8 unknown8[0x8];
    Entry00c1bb30 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16b8150
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00c1b970
 * and its destructor FUN_00c1bb30), derived from Object016b9108: its slots
 * 2 to 4 are the base's. Its fields are traced where the destructor tears
 * them down: an array of counted references at +0x28 and a table of 256
 * buckets of named entries at +0x40. BhvNodeInstanceSet by its
 * registration (0x59381a8: 0x860 bytes, FUN_00e03660 0xe0b24f; +0x28 its
 * BhvNodeInstance references). */
class Object016b8150 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c1b970: the vptr, the array empty with
     * its owner index and its lock, then the table (its memset of 0x810
     * bytes at +0x40, then 0x100 buckets of 0x18-byte entries and the count:
     * 0xc1bacb to 0xc1bae8) */
    Object016b8150(const Name &name) : Object016b9108(name) {}

    virtual ~Object016b8150();

  private:
    u8 unknown24[0x4];
    /* +0x28: emptied to no capacity by the destructor, then torn down
     * (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array28;
    NameTable<Entry00c1bb30, 256> table40; /* +0x40 */
};

extern Type00503fb0 *D_59381a8;

#endif
