/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. The fields from +0x2a8 are not traced. */
class Object016bde80 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016bde80();

  private:
    Ref00503fb0<Object016b9108> reference238; /* +0x238 */
    Ref00503fb0<Object016b9108> reference240; /* +0x240 */
    Buffer00e640a0 buffers248[3];             /* +0x248 */
    Ref00503fb0<Object016b9108> reference290; /* +0x290 */
    Ref00503fb0<Object016b9108> reference298; /* +0x298 */
    u8 *data2a0;                              /* +0x2a0 */
    u8 unknown2a8[0x48];
};

Object016bde80::~Object016bde80()
{
    delete[] data2a0;
    for (int i = 0; i < 3; ++i)
        FUN_00ebf3f0(buffers248[i].block);
}
