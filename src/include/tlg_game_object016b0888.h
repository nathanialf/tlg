/* src/include/tlg_game_object016b0888.h: the job FUN_008f2900 (slot 14 of
 * Object016b06b0) makes: its task, the vtable at 0x16b0888, and the object
 * the task reads (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016B0888_H
#define TLG_GAME_OBJECT016B0888_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_readlock.h"
#include "tlg_types.h"

/* derived names: the grid of floats the object at +0x108 of
 * Object008f3ab0 holds, read under its reader count at +0x298; not traced
 * past them */
struct Grid008f3ab0 { /* derived name */
    u8 unknown0[0x268];
    float *values; /* +0x268 */
    u8 unknown270[0x28];
    ReadLock01331c10 readers; /* +0x298 */
};

/* derived names: a part at +0xc0 of Object008f3ab0, brought up by
 * FUN_00b1fdb0 when either of its pointers at +0x30 and +0x38 is unset (not
 * written) */
struct Part00b1fdb0 { /* derived name */
    u8 unknown0[0x30];
    void *unknown30; /* +0x30 */
    void *unknown38; /* +0x38 */
};

void FUN_00b1fdb0(Part00b1fdb0 *part); /* derived name */

/* derived names: the object at +0x40 and +0x48 of Object016b06b0 (its
 * counted references held40 and held48): two words at +0x30 and +0x50 and
 * the grid's width and height at +0x54 and +0x58, all tested nonzero before
 * a job is made over it (0x8f292b..0x8f294d), a state at +0x4c, flags at
 * +0x5c, a part at +0xc0, a name at +0x100 and the grid at +0x108 */
class Object008f3ab0 : public Object016b9108 /* derived name */
{
  public:
    /* derived name: shown with the flags under the name: state 3 first when
     * the words at +0x50 and +0x30 are set, the part brought up when flag
     * 0x10 asks for it and it lacks a pointer, then state 1 (FUN_008f2a40,
     * FUN_008f2bc0) */
    void show(unsigned flags, const Name &name)
    {
        if (unknown50 && unknown30)
            state = 3;
        flags5c = flags;
        if (flags & 0x10) {
            if (!partc0.unknown30 || !partc0.unknown38)
                FUN_00b1fdb0(&partc0);
        }
        name100 = name;
        state = 1;
    }

    u8 unknown24[0xc];
    int unknown30; /* +0x30: not traced */
    u8 unknown34[0x18];
    int state;        /* +0x4c: 3, then 1 (show) */
    int unknown50;    /* +0x50: not traced */
    unsigned width;   /* +0x54 */
    unsigned height;  /* +0x58 */
    unsigned flags5c; /* +0x5c */
    /* +0x60, +0x64: the size asked for, used (at least 4, and rounded to a
     * power of two) while the grid has none; +0x68 the size of a cell;
     * +0xa8 to +0xbc what FUN_008efa50 leaves: the size in cells' units,
     * the offsets, two zeros. derived names */
    float askedWidth;  /* +0x60 */
    float askedHeight; /* +0x64 */
    float cell;        /* +0x68 */
    u8 unknown6c[0x3c];
    float extentX;       /* +0xa8 */
    float extentZ;       /* +0xac */
    float offsetX;       /* +0xb0 */
    float offsetZ;       /* +0xb4 */
    float unknownb8;     /* +0xb8 */
    float unknownbc;     /* +0xbc */
    Part00b1fdb0 partc0; /* +0xc0 */
    Name name100;        /* +0x100 */
    u8 unknown104[0x4];
    Grid008f3ab0 *grid; /* +0x108 */
};

/* derived names: the task of the job (the vtable at 0x16b0888, stored at
 * 0x8f29ad; a destructor that does nothing: slot 0 the complete one, slot 1
 * the deleting one): the object, and the float its largest value goes to */
class Object016b0888 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016b0888(Object008f3ab0 *object_, float *result_) : object(object_), result(result_) {}

    virtual ~Object016b0888();

    Object008f3ab0 *object; /* +0x10 */
    float *result;          /* +0x18 */
};

/* the job's function (leaf_008f3ab0.cpp) */
void FUN_008f3ab0(JobTask00d680b0 *task); /* derived name */

#endif
