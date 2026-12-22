/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"

/* derived names: what the source holds at +0x68: a value at +0x130 (not
 * traced) */
struct Part00bd5710 { /* derived name */
    u8 unknown0[0x130];
    void *unknown130; /* +0x130 */
};

/* derived names: the source: its set at +0x20 and the part at +0x68 */
struct Source00bd5710 { /* derived name */
    u8 unknown0[0x20];
    Object00b8a230 *set; /* +0x20 */
    u8 unknown28[0x40];
    Part00bd5710 *unknown68; /* +0x68 */
};

/* derived names: the state filled (FUN_00bb11a0 and four other callers):
 * the part's value at +0x288 and +0x308, the views of up to 16 slots from
 * +0x6c0 */
struct State00bd5710 { /* derived name */
    u8 unknown0[0x288];
    void *unknown288; /* +0x288 */
    u8 unknown290[0x308 - 0x290];
    void *unknown308; /* +0x308 */
    u8 unknown310[0x6c0 - 0x310];
    JsShaderResourceView *views[16]; /* +0x6c0 */
};

/* derived names: the state takes the source part's value twice, then, for
 * the source's set (its object made the first time), the shader resource
 * view of each of the first 16 slots of the object's set that has an
 * object of its own, the last first; a slot without one leaves its view as
 * it was. */
// NONMATCHING: 316 bytes against 314 (six compiles over three rounds). The
// make's null test is the base's (operator new called as a function in
// objectFor, nobuiltin, so isKnownNonNull does not know the result), source
// in r15, the default slot read before the element and the store through a
// pointer walked down from the last view (LSR's pointer, the SCEV-expanded
// start). Left: (1) the base's existing-object edge jumps to the null test
// and the set is reloaded from the source after it on both paths; this build
// threads that edge past the test (JumpThreading, LazyValueInfo's non-null
// on the edge) and PREs the reload into the make's path; (2) the loop's
// test: the base tests the index (`dec ecx; js` on entry, `test eax, eax;
// jns` at the latch), this build a counter from `count` (`test eax, eax;
// jle`).
// Round 1557D, against the registered StreamBuffer: single-unit 37/88, 316 bytes, unchanged.
void FUN_00bd5710(State00bd5710 *self, Source00bd5710 *source) /* derived name */
{
    void *value = source->unknown68->unknown130;
    self->unknown288 = value;
    self->unknown308 = value;
    Object00b89eb0 *object = objectFor(source->set);
    if (!object)
        return;
    unsigned size = source->set->unknown60.size();
    int count = size < 16 ? size : 16;
    JsShaderResourceView **view = &self->views[count];
    for (int i = count - 1; i >= 0; --i) {
        --view;
        Object00b8a230 *set = object->unknown20;
        if (unsigned(i) < set->unknown60.size()) {
            const Object016baa48 *defaultSlot = D_5938c40->unknown38->streamBuffer.get();
            Object016baa48 *element = set->unknown60.at(i);
            if (element != defaultSlot && element && element->object())
                *view = element->object()->getShaderResourceView();
        }
    }
}
