/* src/include/tlg_game_object00d25a10.h: the render frame object of 0x31f00
 * bytes whose constructor is 0xd25a10 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT00D25A10_H
#define TLG_GAME_OBJECT00D25A10_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object00d24b20.h"
#include "tlg_game_object016b8300.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived name: the counted objects the frame's array at +0x31e78 refers to:
 * the frame's destructor holds the array's destructor in line, where an array
 * of Object016b9108 calls 0x134f620 */
class Item00d25a10d : public Object016b9108 /* derived name */
{
};

struct Batch00d2d0e0; /* derived name (func_00d2d0e0.cpp) */

/* derived names: the frame's list of the instance buffers it draws from, each
 * with the last batch made over it: 0x18 bytes of the frame's block
 * (0xd2f13e to 0xd2f189) */
struct InstanceNode00d25a10 { /* derived name */
    InstanceNode00d25a10 *next;
    Object016b9108 *buffer; /* +0x8 */
    Batch00d2d0e0 *batch;   /* +0x10 */
};

/* derived names: the object of 0x31f00 bytes Object016cb648 makes and holds
 * at +0x28, and each of the views the object at 0x5938c40 turns between
 * (FUN_013a68e0; made at 0xc35f8a): its constructor 0xd25a10 builds its members in place;
 * FUN_00d273a0 is handed it with 0x4000 after it is built (0x69c178) and
 * gives it its forced buffer and its block; FUN_00d26810 is handed it by
 * both. Nothing else of it is traced here */
class Object00d25a10 /* derived name */
{
  public:
    /* derived name: `size` bytes of the frame's block, from the next multiple
     * of 16: in line at every place that takes some (0xd2d5a9, 0xd2d7d4 and
     * on, FUN_00d2fa60) */
    u8 *allocate(unsigned size)
    {
        u8 *memory = reinterpret_cast<u8 *>((reinterpret_cast<u64>(cursor) + 15) & ~u64(15));
        cursor = memory + size;
        return memory;
    }

    Object00d25a10(); /* 0xd25a10, its row named after it (D15) */

    /* 0xd25ed0: FUN_00d26810 first, then the block given back and the
     * reference at +0x31e90 emptied by compare-and-swap */
    ~Object00d25a10();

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

    Object00d24b20 blocks[64]; /* +0x5d0 */

    /* +0x29dd0 to +0x31e30: zeroed by the constructor and at the start of
     * each frame (FUN_00d26810), but for the storage at +0x29e20 */
    u32 count29dd0; /* a count FUN_00d27690 raises */
    u32 count29dd4;
    u32 count29dd8;
    u32 count29ddc;
    u32 count29de0; /* the records of FUN_00d2fa60 */
    u32 count29de4; /* the draws of FUN_00d2d0e0 (0xd2d81c) */
    void *pointer29de8;
    void *pointer29df0;
    u32 count29df8;
    void *pointer29e00;
    void *pointer29e08;
    InstanceNode00d25a10 *pointer29e10; /* the first */
    InstanceNode00d25a10 *pointer29e18; /* the last */
    u8 unknown29e20[0x8000];
    Object00d24b20 *pointer31e20; /* +0x31e20: the block being filled (0xd3bb16) */
    void *pointer31e28;

    Object00c20c00 holder31e30; /* +0x31e30: what the frame draws, appended by other threads */
    Array01343a80<Ref00503fb0<Item00d25a10d>> items31e78; /* +0x31e78 */
    /* +0x31e90: its two parts at +0x28 and +0x58 emptied and the five
     * pointers from +0x88 cleared at the start of each frame (0xd2730e) */
    AtomicRef0045c470<Object016b8300> held31e90;
    void *pointer31e98;
    float unknown31ea0;
    u32 count31ea4;
    int flag31ea8;      /* +0x31ea8: 1 from FUN_00b997d0 */
    float unknown31eac; /* +0x31eac: read when the flag is set (0xbabc35) */
    /* +0x31eb0, +0x31ec0: the bounds of what the frame holds, made empty:
     * the lowest (1e9, 1e9, 1e9, 1), the highest (-1e9, -1e9, -1e9, 1) */
    Float4A boundsMin;
    Float4A boundsMax;

    /* +0x31ed0: the buffer object "renderframe_forcebuf_%p" FUN_00d273a0
     * makes for it (kind 1, 0x80 elements of 0x40 bytes) */
    AtomicRef0045c470<Object016b9108> forcedBuffer;

    /* +0x31ed8: pointers the frame does not own (8 bytes each, 0xb99853) */
    Array01343a80<void *> pointers31ed8;
    void *pointer31ef0;

    /* +0x31ef8: stored 3, 2 and 0 by FUN_00b97280, FUN_00b98890 and
     * FUN_00d25a10 (0xb980a5, 0xb9946f, 0xd25eb7); read only in the wait,
     * anew each turn */
    volatile int state;

  private:
    int unknown31efc; /* +0x31efc: read by FUN_00b98890 (0xb99421) */
};

/* the frame made ready to be filled: the block's cursor back at its start,
 * the 64 blocks reset, the arrays of references and the object at +0x31e90
 * emptied (leaf_00d26810.cpp) */
void FUN_00d26810(Object00d25a10 *object); /* derived name */

/* the forced buffer made and a block of `size` bytes taken from the game's
 * first heap; 1 when the block was given, else 0 */
int FUN_00d273a0(Object00d25a10 *object, unsigned size); /* derived name */

#endif
