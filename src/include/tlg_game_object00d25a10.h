/* src/include/tlg_game_object00d25a10.h: the render frame object of 0x31f00
 * bytes whose constructor is 0xd25a10 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT00D25A10_H
#define TLG_GAME_OBJECT00D25A10_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: the object of 0x31f00 bytes Object016cb648 makes and holds
 * at +0x28, and each of the views the object at 0x5938c40 turns between
 * (FUN_013a68e0): its constructor 0xd25a10 builds its members in place (a
 * call to 0xd24b20 for each of the blocks from +0x5d0, 0xa60 bytes apart);
 * FUN_00d273a0 is handed it with 0x4000 after it is built (0x69c178) and
 * gives it its forced buffer and its block; FUN_00d26810 is handed it by
 * both. Nothing else of it is traced here */
class Object00d25a10 /* derived name */
{
  public:
    Object00d25a10(); /* 0xd25a10, its row named after it (D15) */

    /* spins while the state is neither 0 nor 3, counting the turns in a
     * volatile local (a delay the optimiser must keep; FUN_013a68e0, as
     * FUN_013a6980 does) */
    void wait()
    {
        volatile int turns = 0; /* volatile: the turns are the delay, kept in memory */
        if (state != 0) {
            while (state != 3)
                ++turns;
        }
    }

  private:
    u8 unknown0[0x5b0];

  public:
    /* +0x5b0: a block of the size FUN_00d273a0 is given (alignment 0x20),
     * null for none; +0x5b8 where its use has reached (the block's start
     * from then); +0x5c0 its end */
    u8 *block;
    u8 *cursor;
    u8 *end;

  private:
    u8 unknown5c8[0x31ed0 - 0x5c8];

  public:
    /* +0x31ed0: the buffer object "renderframe_forcebuf_%p" FUN_00d273a0
     * makes for it (kind 1, 0x80 elements of 0x40 bytes) */
    AtomicRef0045c470<Object016b9108> forcedBuffer;

  private:
    u8 unknown31ed8[0x20];

  public:
    /* +0x31ef8: stored 3, 2 and 0 by FUN_00b97280, FUN_00b98890 and
     * FUN_00d25a10 (0xb980a5, 0xb9946f, 0xd25eb7); read only in the wait,
     * anew each turn */
    volatile int state;

  private:
    u8 unknown31efc[0x4];
};

/* hands the object to what uses its block (not written) */
void FUN_00d26810(Object00d25a10 *object); /* derived name */

/* the forced buffer made and a block of `size` bytes taken from the game's
 * first heap; 1 when the block was given, else 0 */
int FUN_00d273a0(Object00d25a10 *object, unsigned size); /* derived name */

#endif
