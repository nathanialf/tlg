/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b1acf0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt) and, in this order, two records of four
 * bytes and a float (0xb14040 copies each as one 8-byte word into the object
 * it builds, at +0x2f8 to +0x308), the empty counted reference that other
 * functions replace by compare-and-swap (0x1db8b0, 0xb12e50, 0xb14040,
 * 0xb15230, 0xb1a810), registered with its destructor (0x1346b00), and a
 * third record (0x13904c0 reads it). */
struct Record05832900 /* derived name */
{
    Record05832900(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3)
    {
        bytes[0] = b0;
        bytes[1] = b1;
        bytes[2] = b2;
        bytes[3] = b3;
        scale = 1.0f;
    }

    unsigned char bytes[4]; /* +0x0 */
    float scale;            /* +0x4: 1.0 */
};

Record05832900 D_5832900(0, 210, 210, 255);
Record05832900 D_5832908(0, 255, 255, 255);
AtomicRef0045c470<Object016b9108> D_5832910;
Record05832900 D_5832918(255, 255, 255, 0);

/* derived names: the object the reference at 0x5832910 holds (0x1db8b0
 * sets it from the object at +0x130 of its own; FUN_00b14040 reads the
 * offsets of an entry's parts from +0x34 on): how far across an entry comes
 * in from (+0x64); the rest is not traced */
struct Settings05832910 : Object016b9108 /* derived name */
{
    u8 unknown24[0x40];
    float enterX64; /* +0x64 */
};

/* derived names: FUN_00b1a810 (the declaration's comment in
 * tlg_game_object016b4ce0.h); here for the reference at 0x5832910, which it
 * reads straight from this file's copy. */
// NONMATCHING: 709 bytes against 695, 3 compiles (round 1532C). The parts'
// moves are the base's (each place copied a coordinate at a time, both sums
// loaded before they are stored). Left: the move's start. The base keeps
// branches at all three starts, each arm storing its own constants (`mov byte
// [rdi+0xa8], 1` / `0`), the equal arms of state 4 and of the snap sharing
// one tail; the coming-in start (state 2 without the snap) has its two arms
// too (0xb1aa35, 0xb1aa85). Here start()'s if/else is one select by the time
// it is inlined (`setne byte [rdi+0xa8]` and a select of the time for the
// coming-in start), and the two other starts are split again only by the
// test of what start() returns, so state 4 sets 6 after a join. Next lead:
// the form of start() that is not one store of a select when inlined (the
// arms' stores not merged at the join: InstCombine's SimplifyStoreAtEndOfBlock).
void FUN_00b1a810(Entry016b4ce0 *entry, const Place016b4ce0 &place)
{
    if (entry->state10 == 2) {
        if (entry->snapD3) {
            entry->placeF4 = place;
            entry->part110.moveTo(place);
            entry->part160.moveTo(place);
            entry->part208.moveTo(place);
            entry->part1B0.moveTo(place);
            entry->part258.moveTo(entry->part208.world);
            entry->moveA8.start(entry->placeF4, place);
        } else {
            const Settings05832910 *settings =
                static_cast<const Settings05832910 *>(D_5832910.get());
            const Place016b4ce0 from = {place.x + settings->enterX64, place.y};
            entry->moveA8.start(from, place);
            entry->state10 = 3;
        }
    } else if (entry->state10 == 4) {
        if (entry->moveA8.start(entry->placeF4, place))
            entry->state10 = 6;
    }
}
