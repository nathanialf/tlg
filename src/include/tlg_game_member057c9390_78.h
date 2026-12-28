/* src/include/tlg_game_member057c9390_78.h: the object at +0x78 of the one at
 * 0x57c9390, as far as the functions that put objects in its lists read it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MEMBER057C9390_78_H
#define TLG_GAME_MEMBER057C9390_78_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b1d98.h"
#include "tlg_game_object016b2060.h"
#include "tlg_game_object016b20d0.h"
#include "tlg_game_object016b64f8.h"
#include "tlg_game_object016b6590.h"
#include "tlg_game_soundsourceliner.h"
#include "tlg_game_object016b6a28.h"
#include "tlg_game_object016b6ac8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_recursivelock.h"

/* derived names: its recursive lock at +0xa0 (leaf_00a53160.cpp) and the
 * lists of the SoundSourceLiner at +0xb8 (its lock at +0xec, 0xb5144c), the
 * Object016b6ac8 at +0xf0 (its lock at +0x124, 0xa50b20), the Object016b6a28
 * at +0x128, the Object016b2060 at +0x160 (its lock at +0x194, 0xa52ff5), the
 * Object016b6590 at +0x198 (its lock at +0x1cc, 0xb4c5df) and the
 * Object016b1d98 at +0x1d0; then three arrays of references to
 * Object016b64f8 with their locks: +0x240 (lock +0x254, 0xa487a0), +0x258
 * (lock +0x26c, 0xb4b791) and +0x270, which FUN_00a48710 drains (each
 * element of +0x258 appended to +0x240 by FUN_00a51b00, 0xa48d21) and
 * FUN_00a50ca0 (+0x270, 0xa50dc1) and FUN_00b4b730 (+0x258, 0xb4b890)
 * append to; two arrays of references to Object016b1d98 with their locks
 * at +0x358 and +0x370 (FUN_00a50e80 and FUN_00a51060 append to them,
 * through FUN_00a51a40); the sound volumes (Object016b20d0) at +0x220 with
 * their lock at +0x234. A counted object: the game's record holds it by a counted
 * reference (Object016a7650::held78, released by FUN_001bbc30), and a new
 * SoundTagSet is handed to it when there is one (0xb55481). */
struct Member057c9390_78 : public Object016b9108 { /* derived name */
    u8 unknown24[0x74];
    int unknown98;              /* +0x98: 1 once a sound volume is added to +0x220 (0xa53a8c) */
    int unknown9c;              /* +0x9c: the liners' debug view on (0xb52b5d) */
    RecursiveLock05945a38 lock; /* +0xa0 */
    ObjectList00ce2900<SoundSourceLiner> objectsb8; /* +0xb8 */
    ObjectList00ce2900<Object016b6ac8> objectsf0;   /* +0xf0 */
    ObjectList00ce2900<Object016b6a28> objects128;  /* +0x128: its lock at +0x15c, 0xa512d0 */
    ObjectList00ce2900<Object016b2060> objects160;  /* +0x160 */
    ObjectList00ce2900<Object016b6590> objects198;  /* +0x198 */
    ObjectList00ce2900<Object016b1d98> objects1d0;  /* +0x1d0: its lock at +0x204, 0xa514e0 */
    /* +0x208: walked from the last to the first by FUN_00a48350 under its
     * lock at +0x21c (0xa4838d); its elements' class is not traced: read
     * as FUN_00a48350 reads them, the +0x30 and slot 10 of the lists' */
    Array01343a80<Ref00503fb0<Object016b6590>> objects208;
    /* +0x220: the sound volumes in use, their lock at +0x234 (FUN_00a537e0
     * appends one through FUN_00a51bc0, the array's push, 0xa53a05) */
    Array01343a80<Ref00503fb0<Object016b20d0>> volumes220;
    u8 unknown238[0x8];
    Array01343a80<Ref00503fb0<Object016b64f8>> objects240; /* +0x240 */
    Array01343a80<Ref00503fb0<Object016b64f8>> objects258; /* +0x258 */
    Array01343a80<Ref00503fb0<Object016b64f8>> objects270; /* +0x270 */
    u8 unknown288[0x358 - 0x288];
    Array01343a80<Ref00503fb0<Object016b1d98>> objects358; /* +0x358: lock 0xa50eb1 */
    Array01343a80<Ref00503fb0<Object016b1d98>> objects370; /* +0x370: lock 0xa51091 */

    /* a sound volume put in use under the array's lock and the member
     * marked (0xa538f0 to 0xa53a8c in FUN_00a537e0, its one caller, which
     * holds it in line) */
    void addVolume(Object016b20d0 *volume) /* derived name */
    {
        volumes220.lock.lock();
        volumes220.push(Ref00503fb0<Object016b20d0>(volume));
        volumes220.lock.unlock();
        unknown98 = 1;
    }

    /* a sound volume taken out of use under the array's lock (0xa53c0b to 0xa53e64 in
     * FUN_00a53ac0, its one caller, which holds it in line) */
    void removeVolume(Object016b20d0 *volume) /* derived name */
    {
        volumes220.lock.lock();
        const int index = volumes220.indexOf(Ref00503fb0<Object016b20d0>(volume));
        if (index >= 0)
            volumes220.removeAt(index);
        volumes220.lock.unlock();
    }

    /* an object with a line appended to the array at +0x258 under the
     * array's lock (0xb4b78a to 0xb4b917 in FUN_00b4b730, its one caller,
     * which holds it in line) */
    void addLine(Object016b64f8 *object) /* derived name */
    {
        objects258.lock.lock();
        objects258.push(Ref00503fb0<Object016b64f8>(object));
        objects258.lock.unlock();
    }
};

static_assert(__builtin_offsetof(Member057c9390_78, unknown98) == 0x98, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_78, volumes220) == 0x220, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_78, lock) == 0xa0, "the field's offset");

/* derived name: puts a new SoundTagSet in the list at +0x128 under the lock
 * (leaf_00a50a90.cpp; its constructor's call, 0xb55489) */
void FUN_00a51240(Member057c9390_78 *member, Object016b6a28 *object);

/* derived name: puts a new SoundTag in the list at +0xf0 under the lock
 * (leaf_00a50a90.cpp; its constructor's call, 0xb564c0) */
void FUN_00a50a90(Member057c9390_78 *member, Object016b6ac8 *object);

/* derived name: the same for an Object016b1d98 in the list at +0x1d0
 * (leaf_00a50a90.cpp; its constructor's call, 0xa2f7d3) */
void FUN_00a51450(Member057c9390_78 *member, Object016b1d98 *object);

/* derived name: runs a slot of every object the array at +0x208 and five of
 * the lists hold (leaf_00a48350.cpp) */
void FUN_00a48350(Member057c9390_78 *member);

#endif
