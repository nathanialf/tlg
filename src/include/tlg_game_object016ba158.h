/* src/include/tlg_game_object016ba158.h: the class whose vtable is at
 * 0x16ba158 (game region; docs/TARGETS.md), registered "RenderBatch" (type
 * record 0x5948178, 0xe0 bytes: FUN_00e10cd0 at 0xe1d157). derived names
 * throughout. */
#ifndef TLG_GAME_OBJECT016BA158_H
#define TLG_GAME_OBJECT016BA158_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8a10.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the table below: a hash, a name and a value
 * with nothing to release (not traced) */
struct Entry00d1f7d0 {
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    u8 unknown8[0x8];
    Entry00d1f7d0 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16ba158
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_00d1f600, and its destructor FUN_00d1f7d0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. The destructor tears
 * down the counted references at +0x28, +0x30, +0x38 and +0x50 and the
 * table of 8 buckets of named entries at +0x68. */
class Object016ba158 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d1f600: the references and the table
     * empty, then the body: the three registered numbers 0 (0xd1f76e), and
     * the two pointer arrays each cleared whole (0xd1f77d, then 0xd1f790
     * last); +0x24 and +0x64 are not stored */
    Object016ba158(const Name &name) : Object016b9108(name)
    {
        primType = 0;
        start = 0;
        numTris = 0;
        memset(unknownc8, 0, sizeof(unknownc8));
        memset(unknown40, 0, sizeof(unknown40));
    }

    virtual ~Object016ba158();

    u8 unknown24[0x4];
    Ref00503fb0<Object016b8b70> held28; /* +0x28: registered "MaterialDefinition" */
    Ref00503fb0<Object016b8b70> held30; /* +0x30: registered "MaterialDefinition" */
    Ref00503fb0<Object016b8b70> held38; /* +0x38: registered "MaterialDefinition" */
    void *unknown40[2];                 /* +0x40: null from the constructor; not traced */

  public:
    Ref00503fb0<Object016b8a10> held50; /* +0x50: registered "Material" */
    int primType;                       /* +0x58: registered */
    u32 start;                          /* +0x5c: registered */
    u32 numTris;                        /* +0x60: registered */

  private:
    NameTable<Entry00d1f7d0, 8> table68; /* +0x68 */
    void *unknownc8[3];                  /* +0xc8: null from the constructor; not traced */
};

extern Type00503fb0 *D_5948178;

#endif
