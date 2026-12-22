/* src/include/tlg_game_object016bde80.h: the class whose vtable is at
 * 0x16bde80 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016BDE80_H
#define TLG_GAME_OBJECT016BDE80_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a block with 16 bytes after it not traced, zeroed by the
 * constructor (no heap index read, as an array's constructor does) and
 * released by its owner's destructor body */
struct Buffer00e640a0 { /* derived name */
    void *block;        /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: the class whose vtable is at 0x16bde80
 * (config/vtables.derived.base.txt), 0x2f0 bytes, made by FUN_00e63ed0
 * (operator new of 0x2f0, the creation lock, then Object016b85e0's
 * constructor; the fields from +0x238 to +0x290 zeroed, the pointer at +0x2a0
 * cleared). Its complete destructor FUN_00e640a0 deletes the array at +0x2a0
 * and releases the three blocks from +0x248 in order, then the members'
 * destructors drop the references at +0x298, +0x290, +0x240 and +0x238, and
 * the base's destructor runs as a tail call. FUN_00e643a0, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00e640a0.cpp
 * emits the vtable. The fields from +0x2a8 are not traced.
 * Registered as "IndirectVolume" (regs.txt: 0x2f0 bytes, parent "Entity",
 * FUN_00e10cd0 0xe313a3: "Light" +0x298, "size" +0x2d0, "flags" +0x2e0);
 * its creator FUN_00e63ed0 inlines the constructor after the base's
 * 0xc55320. */
class Object016bde80 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the references
     * empty (sixteen bytes at +0x238 and at +0x290), an empty box at +0x2b0,
     * the size (8, 8, 8, 1) and the flags zero; then in the body no array,
     * the word at +0x2e4 zero and the three blocks cleared whole, last (0x48
     * bytes from +0x248, 0xe64045 to 0xe64055) */
    Object016bde80(const Name &name)
        : Object016b85e0(name), minimum(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f),
          maximum(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f),
          size(8.0f, 8.0f, 8.0f, 1.0f), flags(0)
    {
        data2a0 = 0;
        unknown2e4 = 0;
        memset(buffers248, 0, sizeof(buffers248));
    }

    virtual ~Object016bde80();

  private:
    Ref00503fb0<Object016b9108> reference238; /* +0x238 */
    Ref00503fb0<Object016b9108> reference240; /* +0x240 */
    Buffer00e640a0 buffers248[3];             /* +0x248 */
    Ref00503fb0<Object016b9108> reference290; /* +0x290 */
    Ref00503fb0<Object016b9108> light;        /* +0x298: "Light" */
    u8 *data2a0;                              /* +0x2a0 */
    u8 unknown2a8[0x8];
    Float4A minimum; /* +0x2b0: (1e9, 1e9, 1e9, 1) from the constructor */
    Float4A maximum; /* +0x2c0: (-1e9, -1e9, -1e9, 1) from the constructor */
    Float4A size;    /* +0x2d0: "size" */
    unsigned flags;  /* +0x2e0: "flags" */
    int unknown2e4;  /* +0x2e4: 0 from the constructor; not traced */
    u8 unknown2e8[0x8];
};

extern Type00503fb0 *D_5a8cdc0; /* derived name: the type of Object016bde80 */

#endif
