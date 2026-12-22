/* src/include/tlg_game_object016be490.h: the class whose vtable is at
 * 0x16be490 (game region; docs/TARGETS.md), moved from leaf_00e98f30.cpp for
 * FUN_00e9a380 and the slots that call it, and the task FUN_00e9a380 hands
 * its jobs (the vtable 0x16d3408). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE490_H
#define TLG_GAME_OBJECT016BE490_H

#include "tlg_hk_reflect.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_object016b93f8.h"
#include "tlg_game_object016b9b20.h"

/* derived names: the class whose vtable is at 0x16be490
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e98bf0
 * and its destructors FUN_00e98f30 and FUN_00e990f0), derived from
 * Object016b93f8: six locked arrays from +0x418 whose elements need no
 * destructor (tlg_game_array01343a80.h: the constructor stores each lock
 * word free after the owner's index, `mov dword [rbx+0x42c], 0` at 0xe98c62,
 * and reads the thread's heap anew for each array, 0xe98c2d to 0xe98d7c:
 * the volatile store is a clobber; cookbook 13341).
 * The one object of the class is the one D_5a8dbc0 points at: its
 * destructor clears that pointer first, then the arrays are released, last
 * first, and the base's destructor (FUN_00cd8720) runs as a tail call. The
 * destructor is the class's key function, so leaf_00e98f30.cpp emits the
 * vtable; FUN_00e990f0, slot 1, is the deleting one. */
class Object016be490 : public Object016b93f8 /* derived name */
{
  public:
    Object016be490(); /* leaf_00e98f30.cpp */
    virtual ~Object016be490();

    void *unknown3e0[7]; /* +0x3e0: null from the constructor; not traced */
    /* +0x418: the ray queries queued for the work (FUN_00ea1330 appends
     * one for each request, 0x60 bytes, the block 16-byte aligned) */
    Array01343a80<hknpRayCastQuery> array418;
    /* +0x430: the shape casts queued (FUN_00ea17a0 appends one for each
     * request, 0x70 bytes, 0xea1c7a) */
    Array01343a80<hknpShapeCastQuery> array430;
    Array01343a80<u32> array448; /* +0x448 */
    /* +0x460: the single ray queries (FUN_00ea2430 appends one, 0xea2462) */
    Array01343a80<hknpRayCastQuery> array460;
    /* +0x478: the single shape casts (FUN_00ea2770 appends one, 0xea2a3d) */
    Array01343a80<hknpShapeCastQuery> array478;
    Array01343a80<u32> array490; /* +0x490 */
};

/* derived names: the task of the jobs FUN_00e9a380 makes (vtable 0x16d3408,
 * its address point 0x16d3418 stored at 0xe9a405; slots the folded empty
 * destructors 0x1af750 and 0x21a00): the object, the six counts as the
 * caller read them, and the count of finished parts, a local of the
 * caller's that starts at -1 (the caller does its own part too) */
class Object016d3408 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016d3408(Object016be490 *owner, int *count418, int *count430, int *count448,
                   int *count490, int *count460, int *count478,
                   // volatile: raised by each part's thread while the caller waits on it (0xe9a588)
                   volatile int *finished)
        : owner(owner), count418(count418), count430(count430), count448(count448),
          count490(count490), count460(count460), count478(count478), finished(finished)
    {
    }

    virtual ~Object016d3408() {}

    Object016be490 *owner;  /* +0x10 */
    int *count418;          /* +0x18 */
    int *count430;          /* +0x20 */
    int *count448;          /* +0x28 */
    int *count490;          /* +0x30 */
    int *count460;          /* +0x38 */
    int *count478;          /* +0x40 */
    volatile int *finished; /* +0x48 */
};

/* derived names: the work over the six arrays, one part of it (0xe9e360,
 * not written) */
void FUN_00e9e360(Object016be490 *self, Object016d3408 *task); /* derived name */

/* derived name: the jobs' function (leaf_00ea2e70.cpp) */
void FUN_00ea2e70(Object016d3408 *task); /* derived name */

/* derived name: the work over the six arrays, split across up to four jobs
 * when parallel is set (leaf_00e9a380.cpp) */
void FUN_00e9a380(Object016be490 *self, int parallel); /* derived name */

/* derived names: a packfile of a resource's buffer: its offset in the
 * buffer and its size */
struct Packfile00e9a860 { /* derived name */
    u32 offset;
    int size;
};

/* derived names: the buffer slots 5 and 6 are given, its table of
 * packfiles from +0x8, one for each of the resource's entries */
struct Buffer00e9a860 { /* derived name */
    u8 unknown0[0x8];
    Packfile00e9a860 packfiles[1];
};

/* derived names: slots 5 and 6 (0x16be4c8, 0x16be4d0): a resource's
 * contents loaded, from its buffer's packfiles in place or as a shape's
 * data for each of its entries (leaf_00e9a5f0.cpp), and let go
 * (leaf_00e9a860.cpp); the object itself is not read */
void FUN_00e9a5f0(Object016be490 *, Object016b9b20 &resource, Buffer00e9a860 *buffer,
                  int loadedInPlace); /* derived name */
void FUN_00e9a860(Object016be490 *, Object016b9b20 *resource, Buffer00e9a860 *buffer,
                  int loadedInPlace); /* derived name */

#endif
