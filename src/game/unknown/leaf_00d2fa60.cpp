/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d25a10.h"
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"
#include "tlg_game_record013a9af0.h"

/* derived names: a record of 0x50 bytes taken from its owner's arena; only
 * its name is constructed, the rest is filled by its maker */
struct Record00d2fa60 { /* derived name */
    Vec4 first;         /* +0x0 */
    Vec4 second;        /* +0x10 */
    Held00d2fa60 held;  /* +0x20: each holds a reference */
    void *unknown30;    /* +0x30 */
    Name name;          /* +0x38 */
    int unknown3c;      /* +0x3c */
    int unknown40;      /* +0x40 */
    int unknown44;      /* +0x44 */
    u8 unknown48[0x8];
};

/* derived name: a record made in the frame's block, counted and listed, then
 * filled: its +0x44, the name, the two ints, the pointer, the two objects
 * (each given a reference) and the two vectors */
void FUN_00d2fa60(Object00d25a10 *frame, const Name &name, int a, int b, void *pointer,
                  const Held00d2fa60 &held, const Pair00d2fa60 &vectors, int c) /* derived name */
{
    Record00d2fa60 *record = new (frame->allocate(sizeof(Record00d2fa60))) Record00d2fa60;
    ++frame->count29de0;
    frame->pointer31e20->items688.push(record);
    record->unknown44 = c;
    record->name = name;
    record->unknown3c = a;
    record->unknown40 = b;
    record->unknown30 = pointer;
    record->held.first = held.first;
    record->held.second = held.second;
    if (record->held.first)
        addReference(record->held.first);
    if (record->held.second)
        addReference(record->held.second);
    record->first = vectors.first;
    record->second = vectors.second;
}
