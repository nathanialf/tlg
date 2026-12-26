/* src/game/sndx/func_00d5ce40.cpp: a sound emitter's constructor and this file's names (game region;
 * docs/TARGETS.md). In this directory by INFERENCE: its rows are equal with and without -ffast-math,
 * and Object016ba7f8::angleIn() (soundlistenerframe.cpp) shows a unit built without it. */
#include "tlg_game_object013b9d70.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ba7f8.h"
#include "tlg_game_object016cb5f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00d5ce40 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c199b[9];
extern const char D_15c19b3[9];
extern const char D_15c4a36[14];

Name D_59493d0(D_15c199b, false);
Name D_59493d4(D_15c19b3, false);
Name D_59493d8(D_15c4a36, false);

/* the holder of the emitters' list, as func_00d5f430.cpp reads it */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Object016ba8e0 *sound; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* the type the sound parameters are made of (`mov rsi, [0x59490a8]` before
 * FUN_00cbc5a0 at 0xd5bf6b) */
extern Type00503fb0 *D_59490a8;

/* the emitter's constructor (FUN_00d5bd60): the fields set in order, the
 * object put in the holder's list (FUN_00d62c90), three sound parameters
 * made under the empty name, each given one of this file's names
 * (0xd5c055, 0xd5c178, 0xd5c298), appended in order (the array's push,
 * FUN_00d5d040, emitted here), then
 * bit 0 of the flags set. The array's lock word at +0xb4 is a store of its
 * own (0xd5be1c) before the 32-byte clear of +0xb8 to +0xd7. */
Object016ba7f8::Object016ba7f8(const Name &name)
    : Object01343880(name), unknown48(0), unknown58(0), xfadeIdx(0), unknown68(0), unknown6c(0),
      has_line(0), unknown80(0), unknown84(true), target88(0.0f), level8c(0.0f), unknown90(true),
      target94(100.0f), level98(100.0f), unknownD0(0), flags(0), gain(1.0f), pitch(1.0f),
      maxDistance(10.0f), distanceMultiplier(1.0f), fadeTime(0.0f), loop(0), unknownf0(0),
      staticPoint(0), scale(0.0f), speed(0.0f), ang_speed(0.0f), unknown110(alignedLanes(VECTOR_W)),
      move_factor(0.0f), additional_distance(0.0f), cutoffRadius(-1.0f), unknown12c(0),
      unknown130(0), direction(0.0f, 0.0f, 0.0f, 0.0f), unknown150(0), mute(0),
      darkness_distance(0.0f), category_id(0)
{
    D_5938c40->sound->FUN_00d62c90(AtomicRef0045c470<Object016b9108>(this));
    heldB8.set(static_cast<Counted00d5d040 *>(FUN_00cbc5a0(D_5945a38, D_59490a8, Name(), 0)));
    heldB8.get()->name = D_59493d0;
    heldC0.set(static_cast<Counted00d5d040 *>(FUN_00cbc5a0(D_5945a38, D_59490a8, Name(), 0)));
    heldC0.get()->name = D_59493d4;
    heldC8.set(static_cast<Counted00d5d040 *>(FUN_00cbc5a0(D_5945a38, D_59490a8, Name(), 0)));
    heldC8.get()->name = D_59493d8;
    arrayA0.push(heldB8);
    arrayA0.push(heldC0);
    arrayA0.push(heldC8);
    flags16 |= 1;
}
