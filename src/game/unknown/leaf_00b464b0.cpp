/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry00b464b0 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: the record at +0x20 of the record at +0x58 of the object
 * the pointer at 0x57c9390 holds: a locked array of entries at +0x28 (its
 * lock at +0x3c, 0xb7cc9d) */
struct Member057c9390_58_20 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00b464b0> requests; /* +0x28 */
};

struct Member057c9390_58 { /* derived name */
    u8 unknown0[0x20];
    Member057c9390_58_20 *unknown20;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Member057c9390_58 *unknown58;
};

extern Object057c9390 *D_57c9390;

/* derived name: the objects slots 7 and 8 of the vtable at 0x16b6d10
 * (FloatBodyExt, tlg_game_object016b6d10.h) are called on: objects of the
 * root class, the pointer taken as it is */
struct Object00b7cc60 : public Object016b9108 { /* derived name */
};

/* derived names: slots 7 (FUN_00b7cc60) and 8 (FUN_00b7ce40) of the vtable
 * at 0x16b6d10: the object entered in the record's array under its lock,
 * with 1 or 0 beside it, as FUN_00b45870 does with the record it is handed.
 * The append is the array's push over the entry, FUN_00b464b0, emitted here
 * after them and called at the four sites (0xb7cd85, 0xb7cdf1, ...) */
void FUN_00b7cc60(Object00b7cc60 *self)
{
    Member057c9390_58_20 *member = D_57c9390->unknown58->unknown20;
    member->requests.lock.lock();
    member->requests.push(Entry00b464b0{1, Ref00503fb0<Object016b9108>(self)});
    member->requests.lock.unlock();
}

void FUN_00b7ce40(Object00b7cc60 *self)
{
    Member057c9390_58_20 *member = D_57c9390->unknown58->unknown20;
    member->requests.lock.lock();
    member->requests.push(Entry00b464b0{0, Ref00503fb0<Object016b9108>(self)});
    member->requests.lock.unlock();
}
