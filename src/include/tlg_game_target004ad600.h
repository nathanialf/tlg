/* src/include/tlg_game_target004ad600.h: the two arguments of the handlers
 * FUN_004acae0 stores in its table from 0x57d74c0 ("Marker.fire.enter" and
 * on; game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TARGET004AD600_H
#define TLG_GAME_TARGET004AD600_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array.h"
#include "tlg_game_object004ac9b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: a handler's first argument (leaf_004ad600.cpp's self): the
 * name at +0x14 is what FUN_004ab790 looks up in the target */
struct Object004ad600 { /* derived name */
    u8 unknown0[0x14];
    Name unknown14; /* +0x14 */
};

/* derived names: a handler's second argument: four objects at +0xe8 to
 * +0x100, one for each of "Marker.fire1.enter" to "Marker.fire4.enter"
 * (FUN_004ad230, FUN_004ad2f0, FUN_004ad3b0, FUN_004ad470), each tested for
 * the type D_57d76f8 points to; the map FUN_004ab790 searches is at +0x108.
 * "Marker.firerange.enter" (FUN_004ad530) sets the bool at +0x1a8 and reads
 * the two floats after it from self's name ("leave", FUN_004ad5f0, clears it;
 * "Marker.settime.enter", FUN_004ad750, reads them too);
 * "Marker.clearlaunch.enter" (FUN_004ad6b0) empties the two arrays at +0x1b8
 * and +0x1d0, the objects of the first deleted */
struct Target004ad600 { /* derived name */
    u8 unknown0[0x38];
    /* +0x38: a counted reference and its name at +0x40, given up by
     * FUN_004ab640 (leaf_004ab640.cpp) */
    AtomicRef0045c470<Object016b9108> reference;
    Name name; /* +0x40 */
    u8 unknown44[0xa4];
    Object016b9108 *unknowne8;  /* +0xe8 */
    Object016b9108 *unknownf0;  /* +0xf0 */
    Object016b9108 *unknownf8;  /* +0xf8 */
    Object016b9108 *unknown100; /* +0x100 */
    u8 unknown108[0xa0];
    bool unknown1a8;  /* +0x1a8 */
    float unknown1ac; /* +0x1ac */
    float unknown1b0; /* +0x1b0 */
    u8 unknown1b4[4];
    Array05943280<Object004ac9b0 *> unknown1b8; /* +0x1b8 */
    Array05943280<void *> unknown1d0;           /* +0x1d0: pointers not traced */
    /* +0x1e8: set while the manager's count at +0xc4 holds one for the
     * target (FUN_004ac8d0 lowers it and clears the flag) */
    bool unknown1e8;
};

/* derived names: gives up the target's counted reference (leaf_004ab640.cpp) */
void FUN_004ab640(Target004ad600 *self);

/* derived names: the record at +0x88 of the record at +0x900 of the record
 * at +0x38 of the object at 0x57c9390, the first argument of FUN_004ae010;
 * "Marker.fire.enter" (FUN_004ad190) hands it its own object at +0xa8 */
struct Manager004ae010 { /* derived name */
    u8 unknown0[0x78];
    /* +0x78 to +0xa0: five counted references another thread may replace,
     * cleared by FUN_004aebc0 when neither count at +0xc0 and +0xc4 is
     * above zero (leaf_004aebc0.cpp) */
    AtomicRef0045c470<Counted00c14bc0> held78; /* +0x78 */
    AtomicRef0045c470<Counted00c14bc0> held80; /* +0x80 */
    u8 unknown88[0x8];
    AtomicRef0045c470<Counted00c14bc0> held90; /* +0x90 */
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    AtomicRef0045c470<Counted00c14bc0> heldA0; /* +0xa0 */
    Object016b9108 *unknowna8;                 /* +0xa8 */
    u8 unknownb0[0x10];
    int unknownC0; /* +0xc0 */
    int unknownC4; /* +0xc4 */
};

/* derived name: the references cleared when neither count is above zero
 * (leaf_004aebc0.cpp) */
void FUN_004aebc0(Manager004ae010 *object);

struct Record057c9390_38_900 { /* derived name */
    u8 unknown0[0x88];
    Manager004ae010 *unknown88; /* +0x88 */
};

struct Record057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Record057c9390_38_900 *unknown900; /* +0x900 */
};

/* derived name: the record at +0x80 of the object at 0x57c9390: an object of
 * the class at 0x16b0468 that holds its flag at +0x3c is handed to
 * FUN_008e1020 by its destructor (FUN_008edf10) */
struct Manager008e1020; /* derived name */

struct Record057c9390 { /* derived name */
    u8 unknown0[0x38];
    Record057c9390_38 *unknown38; /* +0x38 */
    u8 unknown40[0x40];
    Manager008e1020 *unknown80; /* +0x80 */
};

extern Record057c9390 *D_57c9390;

/* derived name: the type the fire handlers' objects are tested for (the
 * record FUN_004adaf0 leaves for Object016aa098's constructor) */
extern Type00503fb0 *D_57d76f8;

/* the object leaf_01350fa0.cpp copies a value of; FUN_01352bb0 copies its
 * value at +0x120 */
struct Object01350fa0; /* derived name */

/* derived names: the object of the target's map at +0x108 under the name, or
 * null */
Object01350fa0 *FUN_004ab790(Target004ad600 *target, const Name &name); /* derived name */
void FUN_01352bb0(Float4A &value, Object01350fa0 *self);                /* derived name */
void FUN_004ae010(Manager004ae010 *manager, const Float4A &value,
                  Object016b9108 *object); /* derived name */

#endif
