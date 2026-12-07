/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0143e060.h"

/* derived names: FUN_011af640 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad6150(D_15cb5dd, false);
Name D_5ad6154(D_15cb5e6, false);

/* FUN_014613c0 */
template void Array05943280<FrameEntry011af640>::resize(unsigned);

/* derived name: this file's frame set (tlg_game_frames013fb310.h) */
struct FrameSet011af640 : FrameSet013fa8d0 { /* derived name */
    FrameSet011af640();
};

/* FUN_01458990 */
FrameSet011af640::FrameSet011af640()
{
    frames.resize(4);
}

/* FUN_0145f630: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6408::Object016d6408(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}

/* derived name: slot 3 of Object016d6468, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d6468 */
void Object016d6468::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d64d8, its key function, as
 * Object016d6468's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d64d8 */
void Object016d64d8::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* slot 6: the current record's second frame turned from the direction to
 * its third frame toward the direction to the target's position (FUN_01401f60,
 * then the rotation multiplied by it), then its third frame the target and
 * its fourth the next; the second frame's position copied once */
// NONMATCHING: equal single-unit (114 instructions, 494 bytes); in a mini with leaf_01401f60.cpp and
// leaf_013cf1d0.cpp the link inlines FUN_01401f60 (662 bytes): the never-inlined callee class of
// round 513D (FUN_01403320's), open. Seven byte-identical copies: 0x1403470, 0x1413df0, 0x141bbb0,
// 0x1434330, 0x1444550, 0x1456bb0, 0x146f820
void Object016d6468::FUN_014622f0(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry011af640 &record = recordsc8.at(unknowne8);
    const Float4 origin = reinterpret_cast<const Float4Data &>(record.frames[1].unknown0);
    Float4 from = direction(origin, record.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4 turn;
    FUN_01401f60(turn, &from, to);
    FUN_013cf1d0(reinterpret_cast<Float4A *>(&recordsc8.at(unknowne8).frames[1].unknown10), turn);
    setFrame(recordsc8.at(unknowne8).frames[2], target);
    setFrame(recordsc8.at(unknowne8).frames[3], next);
}

/* FUN_01458df0: the part's constructor in line, the fields, every frame set
 * made three frames long, three records */
Track016d6468::Track016d6468()
    : unknown128(), unknown140(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))),
      unknown150(unknown140), unknown160(VECTOR_W.v)
{
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 2;
    unknowne0 = 3;
    recordsc8.resize(3);
}

/* FUN_011b06a0: the array made two entries, the frames built from this
 * file's VECTOR_W; the block is reallocated to exactly two when the capacity
 * differs. Its two calls (FUN_01458a70's) pass 2, which the link carries into it. */
template void Array05943280<FrameTriple011b06a0>::resize(unsigned);

/* FUN_01458a70: the part's constructor in line, the fields, every frame set
 * made three frames long, the two entries again (Track016d6468's form). The
 * entries' resize, called here and in the part's constructor, is FUN_011b06a0
 * above: the link carries the count 2 of both calls into it (`cmp dword
 * [rbx+0xc], 2`, 0xe0 bytes) and keeps it out of line. */
Track016d64d8::Track016d64d8() : unknown130(0), unknown140(_mm_setzero_ps())
{
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 1;
    unknowne0 = 2;
    entriesc8.resize(2);
}
