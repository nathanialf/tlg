/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0042dbe0.h"

/* derived names: a virtual method (its address at 0x16a8218 and 0x16a9a30 in
 * .data.rel.ro) that, when the pointer at +0x28 is set and the one at +0x108
 * is still null, has FUN_002054d0 fill the slot at +0x108 from it (third
 * argument 0) and then clears bit 1 of the byte at +0x100 of the object the
 * slot now holds. FUN_002054d0 takes the slot by address and exchanges the
 * pointer into it. Class and method unknown; the fields' types beyond their
 * widths are not traced. */
void FUN_0042dbe0(Object0042dbe0 *self) /* derived name */
{
    if (self->unknown28 && !self->pool108.get()) {
        self->pool108.make(reinterpret_cast<Object016b9108 *>(self->unknown28), 0);
        if (Object016a76f8 *pool = self->pool108.get())
            pool->flags &= ~2;
    }
}

/* derived names: the method in the same place of another class (its address
 * at 0x16aa780): FUN_0042dbe0's body, then, with the slot at +0x108 filled,
 * a line of debug text "JumpSpeed: %f" with the float at +0x1dc drawn half a
 * unit above the position at +0x50 (FUN_00205720: the position, a colour
 * 0xc080a0ff and a scale of 1, a flag 0, the format and its value) */
// NONMATCHING: single-unit 53/55, 195 bytes as the base, the copy's stores now the base's (the
// position and the style temporaries of the call, cookbook 14980): the inlined FUN_0042dbe0's
// re-test of the slot is threaded here (`jne` past it, the null reload's `je` to the exit) where
// the base re-tests it at 0x4eb01d on both paths. The module build (where FUN_002054d0 is
// defined) not measured this round. Round 847B. Round 1569S (1 compile): in a mini with leaf_002054d0.cpp the same
// 53/55. With FUN_004eafd0 in a unit of its own (FUN_0042dbe0 inlined only by the link) the re-test is the base's on
// every path (no threading), but the slot's address is made in the call's block (`lea r14` before the call, the
// tests `cmp [rbx+0x108]`; the exit block's GEP is a new one the link's GVN does not merge), 203 bytes: taken back.
// The base has both: one address in r14 from the entry and the re-test kept. Round 1960S (2 compiles): the slot
// typed as what FUN_002054d0 exchanges into (PoolRef01343090<Object016a76f8>, the pools' reference; the rowed
// FUN_0042dbe0 and every includer hashed the same) changes nothing here, and in a unit of its own (mini with
// leaf_0042dbe0.cpp and leaf_002054d0.cpp, 203 bytes) the link IR keeps two equal GEPs of the slot: the
// inlined body's in its test block and the re-test's in the exit block. The base's `lea r14` in the entry fits
// one GEP whose value reaches the re-test (GVN's scalar PRE over the split entry edge, then the two leas
// hoisted by branch folding); why the link's GVN leaves the exit's GEP is the lead (debug opt on m.lto's input).
void FUN_004eafd0(Object0042dbe0 *self) /* derived name */
{
    FUN_0042dbe0(self);
    if (self->pool108.get()) {
        const Float4 &at = self->position;
        FUN_00205720(Float4(at.x, at.y + 0.5f, at.z, at.w), TextStyle00205810(0xc080a0ff, 1.0f), 0,
                     "JumpSpeed: %f", self->jumpSpeed);
    }
}
