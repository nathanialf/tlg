/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2468.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* FUN_00a7e620, the complete destructor (tlg_game_object016b2468.h): the
 * entries and the block freed and their pointers cleared, the reference
 * arrays at +0x78 and +0x90 emptied (FUN_00a837b0) and the one at +0x138
 * emptied with no room kept; the members' destructors and the base's
 * follow */
// NONMATCHING: the base calls the three empties (0xa837b0 twice, 0x138c8d0 with 0) and the references'
// array destructor five times (0x134f620). With clear(unsigned) declared an extern instantiation (round
// 1326D, 1 compile) 0x138c8d0 is a call as in the base: 1410 bytes against 1118 single-unit (55/332).
// Left: clear() (inline, the hint's 320 under 325) held in line twice and the array destructor in line
// (a local copy) where the base calls 0xa837b0 and 0x134f620; the module inlined all three before
// (docs/NOTES.md, the clear(0) copies of round 236C)
Object016b2468::~Object016b2468()
{
    delete[] entriesa8;
    entriesa8 = 0;
    delete[] blockb0;
    blockb0 = 0;
    references78.clear();
    references90.clear();
    references138.clear(0);
}

/* derived names: the four objects of the array at +0x78 set up again: the
 * flags at +0x17c, +0x3a4 and +0xd0 cleared and the references at +0x108
 * dropped, 1 at +0x28, four times the count at +0x2c (4 at least) at +0x30,
 * the point at +0x50 with its y at +0x38 and +0x3c, the holder's point at
 * +0x60; each object then gets the float at +0x34, that count and two
 * points (D_5828cc0 and D_5828cd0, the last D_5828cc0 twice) with the
 * point, the third the holder's; `reset` clears +0x150 and +0x160 */
// NONMATCHING: single-unit 851 bytes against 848, the walk, the four objects' stores and the loads'
// order the base's (2 compiles). Left: the count's minimum: the base compares with 3 (`cmp ecx, 3;
// cmovle ecx, r8d`, the select `x > 3 ? x : 4` that InstCombine's min/max adjustment
// (InstCombineSelect.cpp:430) leaves only when the compare has another use); std::max gives `cmp ecx,
// 4; cmovl`, and so does `count <= 3 ? 4 : count` (round 1400C, the same IR). Then registers: the
// float at +0x34 in r8d and 4 in r9d where the base has eax and r8d.
void Object016b2468::FUN_00a82c70(Holder00a82c70 *holder, Float4A point, int reset)
{
    unknown17c = 0;
    unknown3a4 = 0;
    unknownd0 = 0;
    references108.removeAll();
    unknown28 = 1;
    unknown30 = std::max(unknown2c * 4, 4);
    unknown50 = point;
    unknown60 = holder->unknown50;
    unknown38 = unknown50.y;
    unknown3c = unknown50.y;
    static_cast<Object016b2430 *>(references78[0].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references78[1].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references78[2].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, holder->unknown50);
    static_cast<Object016b2430 *>(references78[3].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cc0, unknown50);
    if (reset) {
        unknown150 = 0;
        unknown160.set(0, 0, 0, 0);
    }
}

/* derived names: the eight objects of the arrays at +0x78 and +0x90 set up
 * from the start: +0x28 cleared, four times the count at +0x2c (4 at
 * least) at +0x30, the point at +0x50 zero with its y at +0x38 and +0x3c
 * (one 8-byte store of zero), the holder's point at +0x60; each object as
 * FUN_00a82c70 sets the four at +0x78 up, the third of each four given the
 * holder's point (`vmovaps xmm0, [rsi+0x50]`) */
// NONMATCHING: single-unit 1021 bytes for 1003, 67/250 (round 1413C, 1 compile). The stores and the
// walk are the base's; left: FUN_00a82c70's count minimum (`cmp ecx, 3; cmovle` against `cmp ecx, 4;
// cmovl`, its note) and the registers: the base, a leaf with no frame, keeps the float at +0x34 in ebp
// and the points in r9, r10, r14, r15 (r13 unused); this build takes r13 for ebp and r9d for the float,
// and loads the count before the float from the second object on in the base (`mov edx, [rdi+0x30]`
// at 0xa82957), after it here
void Object016b2468::FUN_00a82880(Holder00a82c70 *holder)
{
    unknown28 = 0;
    unknown30 = std::max(unknown2c * 4, 4);
    unknown50.set(0, 0, 0, 0);
    unknown60 = holder->unknown50;
    unknown38 = unknown50.y;
    unknown3c = unknown50.y;
    static_cast<Object016b2430 *>(references78[0].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references78[1].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references78[2].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, holder->unknown50);
    static_cast<Object016b2430 *>(references78[3].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cc0, unknown50);
    static_cast<Object016b2430 *>(references90[0].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references90[1].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, unknown50);
    static_cast<Object016b2430 *>(references90[2].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cd0, holder->unknown50);
    static_cast<Object016b2430 *>(references90[3].get())
        ->setup(unknown34, unknown30, D_5828cc0, D_5828cc0, unknown50);
}
