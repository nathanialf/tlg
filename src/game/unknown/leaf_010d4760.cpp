/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_array.h"
#include "tlg_game_vector.h"

/* derived name: a 16-bit count other threads raise while they work
 * (tlg_game_object0140c8d0.h) */
extern short D_5823544;

/* derived names: the 96-byte and 32-byte elements of the context's two
 * arrays, not traced */
struct Item010d4760 /* derived name */
{
    u8 unknown0[0x60];
};

struct Part010d4760 /* derived name */
{
    u8 unknown0[0x20];
};

/* derived names: the context a job works on, as far as this job touches
 * it: an array of items at +0x8, two words, two vectors and an array of
 * parts at +0x60 */
struct Object0098dc40 /* derived name */
{
    u8 unknown0[8];
    Array05943280<Item010d4760> items; /* +0x8 */
    u8 unknown20[0x18];
    int unknown38;                     /* +0x38 */
    int unknown3c;                     /* +0x3c */
    Vector4 unknown40;                 /* +0x40 */
    Vector4 unknown50;                 /* +0x50 */
    Array05943280<Part010d4760> parts; /* +0x60 */
};

/* derived names: an item and its part, both null when made (one 16-byte
 * zero store) */
struct Pair010d4760 /* derived name */
{
    Pair010d4760() : item(0), part(0) {}

    Item010d4760 *item; /* +0x0 */
    Part010d4760 *part; /* +0x8 */
};

struct Result010d4760 /* derived name */
{
    unsigned count;                    /* +0x0 */
    Array05943280<Pair010d4760> pairs; /* +0x8 */
};

struct Job010d4760 /* derived name */
{
    u8 unknown0[0x10];
    Object0098dc40 *context; /* +0x10 */
    Result010d4760 *result;  /* +0x18 */
    Vector4 unknown20;       /* +0x20 */
    Vector4 unknown30;       /* +0x30 */
};

void FUN_0098dc40(Object0098dc40 *object, void *unknown1); /* derived name */
void FUN_01382430(Object0098dc40 *context);                /* derived name */

/* derived names: a job's function (no direct caller): with the count at
 * 0x5823544 raised around it, the context and the result emptied, the
 * job's two vectors handed to the context, the context worked by
 * FUN_0098dc40 and FUN_01382430, and the result made one pair per item:
 * the item and the part of the same index (from no parts, null plus the
 * offset) */
void FUN_010d4760(Job010d4760 *job) /* derived name */
{
    __sync_fetch_and_add(&D_5823544, 1);
    Object0098dc40 *context = job->context;
    Result010d4760 *result = job->result;
    context->unknown38 = 0;
    context->unknown3c = 0;
    context->parts.removeAll();
    result->count = 0;
    result->pairs.removeAll();
    context->unknown40 = job->unknown20;
    context->unknown50 = job->unknown30;
    context->unknown38 = 1;
    FUN_0098dc40(context, 0);
    FUN_01382430(context);
    const unsigned count = context->items.size();
    result->count = count;
    result->pairs.resize(count);
    Part010d4760 *parts = context->parts.size() ? context->parts.begin() : 0;
    for (unsigned i = 0; i < result->count; ++i) {
        result->pairs.at(i).item = &context->items.at(i);
        result->pairs.at(i).part = parts++;
    }
    __sync_fetch_and_sub(&D_5823544, 1);
}
