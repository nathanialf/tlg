/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: two arrays of counted references at +0x38 and +0x50 (their
 * assignment empties each through FUN_0138c8d0, the shared clear(n)) and
 * seven counted references another thread may replace from +0x68; what is
 * before +0x38 is not traced (FUN_0039de50 calls this) */
struct Record0037ef90 { /* derived name */
    u8 unknown0[0x38];
    Array05943280<Ref00503fb0<Object016b9108>> unknown38; /* +0x38 */
    Array05943280<Ref00503fb0<Object016b9108>> unknown50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> unknown68;          /* +0x68 */
    AtomicRef0045c470<Object016b9108> unknown70;          /* +0x70 */
    AtomicRef0045c470<Object016b9108> unknown78;          /* +0x78 */
    AtomicRef0045c470<Object016b9108> unknown80;          /* +0x80 */
    AtomicRef0045c470<Object016b9108> unknown88;          /* +0x88 */
    AtomicRef0045c470<Object016b9108> unknown90;          /* +0x90 */
    AtomicRef0045c470<Object016b9108> unknown98;          /* +0x98 */
};

/* derived names: the arrays and the references taken from another record,
 * member by member (the two arrays' tests of the same record joined in one,
 * 0x37efa1) */
// NONMATCHING: 396 against 398 instructions; the base tail-duplicates `lea rdx,[r14+0x88]` and
// `add r14,0x98` into both predecessors of the last two assignments.
void FUN_0037ef90(Record0037ef90 *self, const Record0037ef90 *other) /* derived name */
{
    self->unknown38 = other->unknown38;
    self->unknown50 = other->unknown50;
    self->unknown68 = other->unknown68;
    self->unknown70 = other->unknown70;
    self->unknown78 = other->unknown78;
    self->unknown80 = other->unknown80;
    self->unknown88 = other->unknown88;
    self->unknown90 = other->unknown90;
    self->unknown98 = other->unknown98;
}
